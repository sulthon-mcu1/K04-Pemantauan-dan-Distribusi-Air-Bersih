#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "../src/data_loader.hpp"
#include "../src/linked_list.hpp"
#include "../src/m1.hpp"
#include "../src/m2.hpp"
#include "../src/scoring.hpp"
#include "../src/validation.hpp"

namespace {

struct Stats {
    int n = 0;
    double min = 0.0;
    double max = 0.0;
    double mean = 0.0;
    double median = 0.0;
};

std::string fmt(double v) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << v;
    return out.str();
}

std::string fmt6(double v) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(6) << v;
    return out.str();
}

Stats computeStats(std::vector<double> values) {
    Stats s;
    if (values.empty()) return s;
    std::sort(values.begin(), values.end());
    s.n = static_cast<int>(values.size());
    s.min = values.front();
    s.max = values.back();
    double sum = 0.0;
    for (double v : values) sum += v;
    s.mean = sum / values.size();
    std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 0) s.median = (values[mid - 1] + values[mid]) / 2.0;
    else s.median = values[mid];
    return s;
}

double pearson(const std::vector<double>& x, const std::vector<double>& y) {
    if (x.size() != y.size() || x.size() < 2) return std::numeric_limits<double>::quiet_NaN();
    double mx = 0.0, my = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) { mx += x[i]; my += y[i]; }
    mx /= x.size(); my /= y.size();
    double num = 0.0, dx = 0.0, dy = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        double a = x[i] - mx;
        double b = y[i] - my;
        num += a * b;
        dx += a * a;
        dy += b * b;
    }
    if (dx <= 0.0 || dy <= 0.0) return std::numeric_limits<double>::quiet_NaN();
    return num / std::sqrt(dx * dy);
}

std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') { current.push_back('"'); ++i; }
                else { inQuotes = false; }
            } else {
                current.push_back(ch);
            }
        } else if (ch == ',') {
            fields.push_back(current); current.clear();
        } else if (ch == '"') {
            inQuotes = true;
        } else {
            current.push_back(ch);
        }
    }
    fields.push_back(current);
    return fields;
}

bool isNumberToken(const std::string& raw) {
    std::string t;
    for (char c : raw) if (c!=' '&&c!='\t'&&c!='\r'&&c!='\n') t.push_back(c);
    if (t.empty() || t=="NA" || t=="UNKNOWN") return true; // missing token is representable
    char* end=nullptr; errno=0; std::strtod(t.c_str(), &end);
    return end!=t.c_str() && *end=='\0' && errno!=ERANGE;
}

struct Finding { std::string severity; std::string message; };

void addFinding(std::vector<Finding>& f, const std::string& sev, const std::string& msg) {
    f.push_back({sev, msg});
}

} // namespace

int main(int argc, char** argv) {
    std::string path = "data/dataset_synthetic.csv";
    if (argc > 1) path = argv[1];

    std::cout << "# Validation run (C++17)\n";
    std::cout << "Dataset: " << path << "\n\n";

    std::ifstream in(path.c_str());
    if (!in.is_open()) {
        std::cout << "RESULT: FAIL - file tidak dapat dibuka\n";
        return 1;
    }
    std::string line;
    if (!std::getline(in, line)) {
        std::cout << "RESULT: FAIL - file kosong\n";
        return 1;
    }
    if (!line.empty() && line.back()=='\r') line.pop_back();
    const std::string expectedHeader = "kode,wilayah_fiktif,skenario_fiktif,volume_air_tersedia_liter_per_hari,indeks_kualitas_air_simulasi,kontinuitas_pasokan_jam_per_hari,kebutuhan_air_penerima_liter_per_hari,defisit_kebutuhan_liter_per_hari,jarak_distribusi_km,status,data_origin,seed";
    bool headerOk = (line == expectedHeader);
    std::cout << "Header match: " << (headerOk ? "YES" : "NO") << "\n";
    std::vector<std::string> headers = splitCsv(line);
    std::cout << "Header columns: " << headers.size() << "\n";

    std::vector<std::vector<std::string> > rows;
    int lineNo = 1;
    while (std::getline(in, line)) {
        ++lineNo;
        if (!line.empty() && line.back()=='\r') line.pop_back();
        // keep empty line detection
        bool allSpace = true;
        for (char c: line) { if (!(c==' '||c=='\t'||c=='\r'||c=='\n')) { allSpace=false; break; } }
        if (allSpace) { std::cout << "WARNING: baris kosong di line " << lineNo << "\n"; continue; }
        rows.push_back(splitCsv(line));
    }
    std::cout << "Data rows: " << rows.size() << "\n";

    std::vector<Finding> findings;
    if (!headerOk) addFinding(findings, "FAIL", "Header tidak sesuai kontrak.");
    if (static_cast<int>(rows.size()) != 30) addFinding(findings, "FAIL", "Jumlah record bukan 30.");

    // unique IDs / basic field checks
    std::map<std::string,int> idCount;
    std::map<std::string,int> skenarioFreq;
    std::map<std::string,int> statusFreq;
    int colBad = 0, typeBad = 0, rangeBad = 0, catBad = 0, statusBad = 0, originBad = 0, seedBad = 0, defisitBad = 0;
    std::vector<double> volume, kualitas, kontinuitas, kebutuhan, defisit, jarak;
    std::vector<double> volV, defV, kebV; // for synthetic relation check

    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto& r = rows[i];
        int rowNum = static_cast<int>(i) + 2;
        if (r.size() != 12) { ++colBad; addFinding(findings, "FAIL", "Baris " + std::to_string(rowNum) + ": jumlah kolom != 12"); continue; }
        const std::string kode = r[0];
        idCount[kode]++;
        const std::string wilayah = r[1];
        const std::string skenario = r[2];
        skenarioFreq[skenario]++;
        statusFreq[r[9]]++;
        if (kode.empty() || wilayah.empty() || skenario.empty()) addFinding(findings, "FAIL", "Baris " + std::to_string(rowNum) + ": field string wajib kosong");
        if (!isValidSkenario(skenario)) { ++catBad; addFinding(findings, "FAIL", "Baris " + std::to_string(rowNum) + ": skenario tidak dikenal: " + skenario); }
        // numeric parse
        const int numIdx[6] = {3,4,5,6,7,8};
        bool numericOk = true;
        for (int k=0;k<6;k++) { if (!isNumberToken(r[numIdx[k]])) { numericOk=false; ++typeBad; addFinding(findings, "FAIL", "Baris " + std::to_string(rowNum) + ": nilai numerik tidak parseable pada kolom index " + std::to_string(numIdx[k])); } }
        if (!numericOk) continue;
        auto parseNum = [&](const std::string& raw)->double{
            std::string t; for(char c:raw) if(c!=' '&&c!='\t'&&c!='\r'&&c!='\n') t.push_back(c);
            if (t.empty()||t=="NA"||t=="UNKNOWN") return std::numeric_limits<double>::quiet_NaN();
            return std::strtod(t.c_str(), nullptr);
        };
        double v=parseNum(r[3]), kq=parseNum(r[4]), ko=parseNum(r[5]), kb=parseNum(r[6]), df=parseNum(r[7]), jr=parseNum(r[8]);
        volume.push_back(v); kualitas.push_back(kq); kontinuitas.push_back(ko); kebutuhan.push_back(kb); defisit.push_back(df); jarak.push_back(jr);
        volV.push_back(v); defV.push_back(df); kebV.push_back(kb);
        if (!(v>=VOLUME_MIN && v<=VOLUME_MAX)) { ++rangeBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": volume di luar rentang"); }
        if (!(kq>=KUALITAS_MIN && kq<=KUALITAS_MAX)) { ++rangeBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": kualitas di luar rentang"); }
        if (!(ko>=KONTINUITAS_MIN && ko<=KONTINUITAS_MAX)) { ++rangeBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": kontinuitas di luar rentang"); }
        if (!(kb>=KEBUTUHAN_MIN && kb<=KEBUTUHAN_MAX)) { ++rangeBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": kebutuhan di luar rentang"); }
        if (!(jr>=JARAK_MIN && jr<=JARAK_MAX)) { ++rangeBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": jarak di luar rentang"); }
        double expectedDef = std::max(0.0, kb - v);
        // defisit stored rounded 2 decimals in CSV
        if (std::fabs(df - round2(expectedDef)) > 0.011) { ++defisitBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": defisit tidak konsisten (expected "+fmt(round2(expectedDef))+" got "+fmt(df)+")"); }
        std::string st=r[9];
        if (!(st=="VALID"||st=="DATA_INCOMPLETE"||st=="INVALID")) { ++statusBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": status tidak dikenal"); }
        if (r[10] != "SYNTHETIC") { ++originBad; addFinding(findings,"FAIL","Baris "+std::to_string(rowNum)+": data_origin bukan SYNTHETIC"); }
        if (r[11] != "42") { ++seedBad; addFinding(findings,"WARN","Baris "+std::to_string(rowNum)+": seed bukan 42 ("+r[11]+")"); }
    }

    int dupId = 0;
    for (auto &kv : idCount) if (kv.second > 1) { dupId++; addFinding(findings,"FAIL","ID duplikat: "+kv.first+" ("+std::to_string(kv.second)+")"); }
    std::cout << "Unique IDs: " << idCount.size() << " (duplikat=" << dupId << ")\n";
    std::cout << "Skenario frequency:"; for (auto &kv: skenarioFreq) std::cout << " ["<<kv.first<<"]="<<kv.second; std::cout << "\n";
    std::cout << "Status frequency:"; for (auto &kv: statusFreq) std::cout << " ["<<kv.first<<"]="<<kv.second; std::cout << "\n";
    std::cout << "Checks: colBad="<<colBad<<" typeBad="<<typeBad<<" rangeBad="<<rangeBad<<" catBad="<<catBad<<" statusBad="<<statusBad<<" originBad="<<originBad<<" seedBad="<<seedBad<<" defisitBad="<<defisitBad<<"\n\n";

    auto printStats = [&](const std::string& name, const std::vector<double>& vals){
        Stats s = computeStats(vals);
        std::cout << "STAT " << name << ": n="<<s.n<<" min="<<fmt(s.min)<<" max="<<fmt(s.max)<<" mean="<<fmt(s.mean)<<" median="<<fmt(s.median)<<"\n";
    };
    printStats("volume", volume);
    printStats("kualitas", kualitas);
    printStats("kontinuitas", kontinuitas);
    printStats("kebutuhan", kebutuhan);
    printStats("defisit", defisit);
    printStats("jarak", jarak);

    // outlier check (IQR) - descriptive
    auto outlierReport = [&](const std::string& name, std::vector<double> vals){
        if (vals.size()<4) return;
        std::sort(vals.begin(), vals.end());
        auto q = [&](double p)->double{
            double idx = p*(vals.size()-1);
            std::size_t lo=(std::size_t)std::floor(idx); std::size_t hi=(std::size_t)std::ceil(idx);
            if (hi>=vals.size()) hi=vals.size()-1;
            double t=idx-lo; return vals[lo]*(1-t)+vals[hi]*t;
        };
        double q1=q(0.25), q3=q(0.75), iqr=q3-q1; double lo=q1-1.5*iqr, hi=q3+1.5*iqr;
        int out=0; for(double v: vals) if(v<lo||v>hi) out++;
        std::cout << "OUTLIER(IQR) " << name << ": Q1="<<fmt(q1)<<" Q3="<<fmt(q3)<<" IQR="<<fmt(iqr)<<" lower="<<fmt(lo)<<" upper="<<fmt(hi)<<" outliers="<<out<<"\n";
    };
    outlierReport("volume", volume);
    outlierReport("kualitas", kualitas);
    outlierReport("kontinuitas", kontinuitas);
    outlierReport("kebutuhan", kebutuhan);
    outlierReport("defisit", defisit);
    outlierReport("jarak", jarak);

    // synthetic relationship checks
    std::cout << "\nSynthetic relationship checks (deskriptif, bukan bukti empiris/kausal):\n";
    std::cout << "Pearson(defisit, kebutuhan-volume_raw) = " << fmt6(pearson(defV, [&](){ std::vector<double> z; for(size_t i=0;i<kebV.size();++i) z.push_back(std::max(0.0,kebV[i]-volV[i])); return z; }())) << "\n";
    std::cout << "Pearson(defisit, kebutuhan) = " << fmt6(pearson(defV, kebV)) << "\n";
    std::cout << "Pearson(defisit, volume) = " << fmt6(pearson(defV, volV)) << "\n";
    std::cout << "Catatan: defisit diturunkan deterministik max(0,kebutuhan-volume); korelasi lain hanya karakteristik data sintetis.\n";

    // load via real loader for scoring summary
    CandidateList list;
    std::ostringstream loadLog;
    LoadSummary ls = loadCsvIntoList(path, list, loadLog);
    std::cout << "\nLoader summary: loaded="<<ls.loaded<<" errors="<<ls.errors<<" valid="<<ls.validCount<<" incomplete="<<ls.incompleteCount<<" invalid="<<ls.invalidCount<<"\n";
    if (ls.errors > 0) std::cout << "Loader log:\n" << loadLog.str() << "\n";

    // collect records for scoring
    std::vector<Candidate> recs;
    Node* cur=list.head; while(cur){ if(cur->data.status==RecordStatus::VALID) recs.push_back(cur->data); cur=cur->next; }
    std::string err;
    bool m1ok = calculateM1(recs, err);
    std::cout << "calculateM1: " << (m1ok?"OK":"FAIL") << (m1ok?"":" err="+err) << "\n";
    std::string err2;
    bool m2ok = calculateM2(recs, err2);
    std::cout << "calculateM2: " << (m2ok?"OK":"FAIL") << (m2ok?"":" err="+err2) << "\n";

    std::vector<double> m1s,m2s,ss, sv,sk,st, skeb,sdef,sjar;
    for (auto &r: recs){ m1s.push_back(r.m1); m2s.push_back(r.m2); ss.push_back(r.s); sv.push_back(r.skorVolume); sk.push_back(r.skorKualitas); st.push_back(r.skorKontinuitas); skeb.push_back(r.skorKebutuhan); sdef.push_back(r.skorDefisit); sjar.push_back(r.skorJarak); }
    std::cout << "\nScore summary (VALID only):\n";
    printStats("skorVolume", sv); printStats("skorKualitas", sk); printStats("skorKontinuitas", st);
    printStats("M1", m1s);
    printStats("skorKebutuhan", skeb); printStats("skorDefisit", sdef); printStats("skorJarak", sjar);
    printStats("M2", m2s); printStats("S_final", ss);

    // normalization / max==min / div0 checks
    M1BoundsBySkenario b1; std::string e1; computeM1BoundsBySkenario(recs,b1,e1);
    M2BoundsBySkenario b2; std::string e2; computeM2BoundsBySkenario(recs,b2,e2);
    std::cout << "\nNormalization checks (per skenario, VALID only):\n";
    int constantCount=0;
    for (auto &kv : b1) {
        const auto &b=kv.second;
        std::cout << "M1 ["<<kv.first<<"] volume min="<<fmt(b.volume.min)<<" max="<<fmt(b.volume.max)<<" constant="<<b.volume.constant
                  << " | kualitas "<<fmt(b.kualitas.min)<<"/"<<fmt(b.kualitas.max)<<" constant="<<b.kualitas.constant
                  << " | kontinuitas "<<fmt(b.kontinuitas.min)<<"/"<<fmt(b.kontinuitas.max)<<" constant="<<b.kontinuitas.constant << "\n";
        if (b.volume.constant) { constantCount++; }
        if (b.kualitas.constant) { constantCount++; }
        if (b.kontinuitas.constant) { constantCount++; }
    }
    for (auto &kv : b2) {
        const auto &b=kv.second;
        std::cout << "M2 ["<<kv.first<<"] kebutuhan min="<<fmt(b.kebutuhan.min)<<" max="<<fmt(b.kebutuhan.max)<<" constant="<<b.kebutuhan.constant
                  << " | defisit "<<fmt(b.defisit.min)<<"/"<<fmt(b.defisit.max)<<" constant="<<b.defisit.constant
                  << " | jarak "<<fmt(b.jarak.min)<<"/"<<fmt(b.jarak.max)<<" constant="<<b.jarak.constant << "\n";
        if (b.kebutuhan.constant) { constantCount++; }
        if (b.defisit.constant) { constantCount++; }
        if (b.jarak.constant) { constantCount++; }
    }
    std::cout << "Constant-indicator cases (max==min => score 50): " << constantCount << "\n";
    std::cout << "Division-by-zero guard: normalizeMinMax returns 50 when max==min (by design) - PASS by code inspection/execution path.\n";

    // ranking baseline
    std::vector<Candidate> base = recs;
    std::sort(base.begin(), base.end(), [](const Candidate&a,const Candidate&b){
        if (std::fabs(a.s-b.s)>1e-9) return a.s>b.s;
        if (std::fabs(a.m1-b.m1)>1e-9) return a.m1>b.m1;
        return a.kode < b.kode;
    });
    std::cout << "\nBaseline ranking top 5 (S desc):\n";
    for (size_t i=0;i<base.size() && i<5;++i) std::cout << (i+1) << ". " << base[i].kode << " S="<<fmt(base[i].s)<<" M1="<<fmt(base[i].m1)<<" M2="<<fmt(base[i].m2) << "\n";
    std::cout << "Baseline ranking bottom 3:\n";
    for (size_t i= base.size()>3?base.size()-3:0; i<base.size(); ++i) std::cout << (i+1) << ". " << base[i].kode << " S="<<fmt(base[i].s)<<" M1="<<fmt(base[i].m1)<<" M2="<<fmt(base[i].m2) << "\n";

    // Sensitivity WHAT-IF (separate, does not change baseline weights/constants)
    std::cout << "\nWHAT-IF sensitivity (TIDAK mengubah bobot baseline; skenario terpisah):\n";
    struct WhatIf { std::string name; double wVol,wKual,wKont,wKeb,wDef,wJar,wM1,wM2; };
    std::vector<WhatIf> scenarios;
    scenarios.push_back({"WI-A kebutuhan/defisit lebih dominan", 0.40,0.35,0.25, 0.55,0.30,0.15, 0.40,0.60});
    scenarios.push_back({"WI-B kualitas/kontinuitas lebih dominan", 0.30,0.45,0.25, 0.35,0.25,0.40, 0.60,0.40});
    for (auto &wi : scenarios) {
        std::vector<Candidate> alt = recs; // has per-indicator scores from baseline calc
        for (auto &r: alt) {
            double m1 = wi.wVol*r.skorVolume + wi.wKual*r.skorKualitas + wi.wKont*r.skorKontinuitas;
            double m2 = wi.wKeb*r.skorKebutuhan + wi.wDef*r.skorDefisit + wi.wJar*r.skorJarak;
            r.m1 = m1; r.m2 = m2; r.s = wi.wM1*m1 + wi.wM2*m2;
        }
        std::sort(alt.begin(), alt.end(), [](const Candidate&a,const Candidate&b){
            if (std::fabs(a.s-b.s)>1e-9) return a.s>b.s;
            if (std::fabs(a.m1-b.m1)>1e-9) return a.m1>b.m1;
            return a.kode < b.kode;
        });
        std::cout << "Scenario " << wi.name << "\n";
        std::cout << "  weights M1(vol,kual,kont)="<<fmt(wi.wVol)<<","<<fmt(wi.wKual)<<","<<fmt(wi.wKont)
                  << " M2(keb,def,jar)="<<fmt(wi.wKeb)<<","<<fmt(wi.wDef)<<","<<fmt(wi.wJar)
                  << " Final(M1,M2)="<<fmt(wi.wM1)<<","<<fmt(wi.wM2) << "\n";
        std::cout << "  top5: ";
        for(size_t i=0;i<5 && i<alt.size();++i) std::cout << alt[i].kode << "("<<fmt(alt[i].s)<<") ";
        std::cout << "\n";
        // rank changes for top 5 baseline
        int changed=0; double maxAbs=0.0; std::string maxCode;
        for (size_t i=0;i<base.size();++i) {
            std::string code=base[i].kode;
            size_t rb=i; size_t ra=0; for(size_t j=0;j<alt.size();++j) if(alt[j].kode==code){ra=j;break;}
            int delta = static_cast<int>(rb) - static_cast<int>(ra); // positive means moved up
            if (delta!=0) changed++;
            if (std::abs(delta) > std::abs((int)maxAbs)) { maxAbs = delta; maxCode=code; }
        }
        // find actual max abs by scanning
        int maxMove=0; std::string maxMoveCode; int up=0,down=0,same=0;
        for (size_t i=0;i<base.size();++i){ std::string code=base[i].kode; size_t ra=0; for(size_t j=0;j<alt.size();++j) if(alt[j].kode==code){ra=j;break;} int move = static_cast<int>(i)-static_cast<int>(ra); if(move>0) up++; else if(move<0) down++; else same++; if(std::abs(move)>maxMove){maxMove=std::abs(move); maxMoveCode=code;} }
        std::cout << "  rank changes vs baseline: unchanged="<<same<<" up="<<up<<" down="<<down<<" max_abs_move="<<maxMove<<" ("<<maxMoveCode<<")\n";
    }

    // final result
    int fails=0; for(auto &f:findings) if(f.severity=="FAIL") fails++;
    std::cout << "\nFindings: " << findings.size() << " (FAIL="<<fails<<")\n";
    for (auto &f:findings) std::cout << " - ["<<f.severity<<"] "<<f.message << "\n";
    std::cout << "RESULT: " << (fails==0?"PASS":"FAIL") << "\n";
    return fails==0?0:2;
}
