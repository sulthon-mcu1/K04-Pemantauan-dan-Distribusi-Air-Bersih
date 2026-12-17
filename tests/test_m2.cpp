#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "../src/algorithms.hpp"
#include "../src/data_loader.hpp"
#include "../src/m1.hpp"
#include "../src/m2.hpp"
#include "../src/models.hpp"
#include "../src/scoring.hpp"
#include "../src/validation.hpp"

namespace {

int gPassed = 0;
int gFailed = 0;
const double EPS = 1e-9;

void check(bool condition, const std::string& label) {
    if (condition) {
        ++gPassed;
        std::cout << "[PASS] " << label << '\n';
    } else {
        ++gFailed;
        std::cout << "[FAIL] " << label << '\n';
    }
}

Candidate makeCandidate(const std::string& kode, const std::string& skenario,
                        double volume, double kebutuhan, double jarak) {
    Candidate c;
    c.kode = kode;
    c.wilayah = "Wilayah " + kode;
    c.skenario = skenario;
    c.volume = volume;
    c.kualitas = 50.0;
    c.kontinuitas = 12.0;
    c.kebutuhan = kebutuhan;
    c.jarak = jarak;
    std::string reason;
    validateCandidate(c, reason);
    c.m1 = 60.0;
    return c;
}

Candidate* findByKode(std::vector<Candidate>& records, const std::string& kode) {
    for (std::size_t i = 0; i < records.size(); ++i) {
        if (records[i].kode == kode) {
            return &records[i];
        }
    }
    return nullptr;
}

void testWeightsAndDerivedValue() {
    double total = M2_WEIGHT_KEBUTUHAN + M2_WEIGHT_DEFISIT + M2_WEIGHT_JARAK;
    check(std::fabs(total - 1.0) <= EPS, "total bobot M2 tepat 100%");
    check(M2_WEIGHT_KEBUTUHAN == 0.45 && M2_WEIGHT_DEFISIT == 0.30 &&
          M2_WEIGHT_JARAK == 0.25, "bobot M2 persis 45/30/25 persen");
    check(FINAL_WEIGHT_M1 == 0.50 && FINAL_WEIGHT_M2 == 0.50,
          "bobot akhir 0.50 M1 + 0.50 M2");

    check(computeDefisit(300.75, 100.25) == 200.5,
          "defisit turunan = kebutuhan - volume tanpa pembulatan");
    check(computeDefisit(100.0, 300.0) == 0.0,
          "defisit dibatasi minimum 0 saat kebutuhan lebih kecil");
    check(computeDefisit(250.0, 250.0) == 0.0, "defisit nol saat kebutuhan sama volume");
    double nan = std::numeric_limits<double>::quiet_NaN();
    check(std::isnan(computeDefisit(nan, 100.0)), "kebutuhan kosong menghasilkan NaN, bukan 0");
    check(std::isnan(computeDefisit(100.0, nan)), "volume kosong menghasilkan NaN, bukan 0");

    check(scoreKebutuhan(0.0, 0.0, 100.0) == 0.0, "URGENCY kebutuhan minimum menjadi 0");
    check(scoreKebutuhan(50.0, 0.0, 100.0) == 50.0, "URGENCY kebutuhan tengah menjadi 50");
    check(scoreKebutuhan(100.0, 0.0, 100.0) == 100.0, "URGENCY kebutuhan maksimum menjadi 100");
    check(scoreDefisit(25.0, 0.0, 100.0) == 25.0, "skor defisit memakai URGENCY");
    check(scoreJarak(0.0, 0.0, 1000.0) == 100.0, "COST jarak minimum menjadi 100");
    check(scoreJarak(500.0, 0.0, 1000.0) == 50.0, "COST jarak tengah menjadi 50");
    check(scoreJarak(1000.0, 0.0, 1000.0) == 0.0, "COST jarak maksimum menjadi 0");

    check(scoreKebutuhan(7.0, 7.0, 7.0) == 50.0, "max==min kebutuhan menjadi 50");
    check(scoreDefisit(0.0, 0.0, 0.0) == 50.0, "max==min defisit menjadi 50");
    check(scoreJarak(10.0, 10.0, 10.0) == 50.0, "max==min jarak menjadi 50");

    check(std::fabs(aggregateM2(80.0, 60.0, 40.0) - 64.0) <= EPS,
          "contoh manual 0.45*80 + 0.30*60 + 0.25*40 = 64");
    check(std::fabs(aggregateFinalScore(70.0, 64.0) - 67.0) <= EPS,
          "contoh manual S = 0.50*70 + 0.50*64 = 67");
}

void testOrdinalMapping() {
    const int urgencyLevels[5] = {0, 1, 2, 3, 4};
    const double urgencyScores[5] = {0.0, 25.0, 50.0, 75.0, 100.0};
    const double costScores[5] = {100.0, 75.0, 50.0, 25.0, 0.0};
    bool urgencyOk = true;
    bool costOk = true;
    for (int i = 0; i < 5; ++i) {
        double score = -1.0;
        if (!scoreUrgencyLevel(urgencyLevels[i], score) || score != urgencyScores[i]) {
            urgencyOk = false;
        }
        if (!scoreCostLevel(urgencyLevels[i], score) || score != costScores[i]) {
            costOk = false;
        }
    }
    check(urgencyOk, "mapping ordinal urgency 0-4 persis 0/25/50/75/100");
    check(costOk, "mapping ordinal cost 0-4 persis 100/75/50/25/0");

    double score = 123.0;
    check(!scoreUrgencyLevel(5, score) && std::isnan(score),
          "level urgency tak dikenal menjadi NaN, bukan angka default");
    score = 123.0;
    check(!scoreCostLevel(-1, score) && std::isnan(score),
          "level cost tak dikenal menjadi NaN, bukan angka default");
}

void testInvalidInputsAndEmptyData() {
    std::vector<Candidate> empty;
    std::string error;
    check(!calculateM2(empty, error) && !error.empty(),
          "data kosong ditolak dengan pesan");

    std::vector<Candidate> noValid;
    Candidate invalid = makeCandidate("N-1", "Perkotaan Fiktif", 100.0, 200.0, 10.0);
    invalid.status = RecordStatus::INVALID;
    noValid.push_back(invalid);
    error.clear();
    check(!calculateM2(noValid, error) &&
          error.find("tidak ada record VALID") != std::string::npos,
          "kumpulan tanpa VALID ditolak");

    double nan = std::numeric_limits<double>::quiet_NaN();
    Candidate missingKebutuhan = makeCandidate("M-1", "Perkotaan Fiktif", 100.0, 200.0, 10.0);
    missingKebutuhan.status = RecordStatus::VALID;
    missingKebutuhan.kebutuhan = nan;
    std::vector<Candidate> a;
    a.push_back(missingKebutuhan);
    error.clear();
    check(!calculateM2(a, error) && error.find("kosong") != std::string::npos,
          "indikator wajib kosong tidak dihitung");

    Candidate missingVolume = makeCandidate("M-2", "Perkotaan Fiktif", 100.0, 200.0, 10.0);
    missingVolume.status = RecordStatus::VALID;
    missingVolume.volume = nan;
    std::vector<Candidate> b;
    b.push_back(missingVolume);
    error.clear();
    check(!calculateM2(b, error) && error.find("kosong") != std::string::npos,
          "volume sumber defisit kosong tidak dihitung");

    Candidate outOfRange = makeCandidate("M-3", "Perkotaan Fiktif", 100.0, 200.0, 1500.0);
    outOfRange.status = RecordStatus::VALID;
    std::vector<Candidate> c;
    c.push_back(outOfRange);
    error.clear();
    check(!calculateM2(c, error) && error.find("di luar rentang") != std::string::npos,
          "jarak di luar rentang ditolak");

    Candidate badScenario = makeCandidate("M-4", "Perkotaan Fiktif", 100.0, 200.0, 10.0);
    badScenario.status = RecordStatus::VALID;
    badScenario.skenario = "Skenario Lain";
    std::vector<Candidate> d;
    d.push_back(badScenario);
    error.clear();
    check(!calculateM2(d, error) && error.find("skenario") != std::string::npos,
          "skenario tak dikenal ditolak sebelum skor dihitung");

    Candidate badM1 = makeCandidate("M-5", "Perkotaan Fiktif", 100.0, 200.0, 10.0);
    badM1.m1 = nan;
    std::vector<Candidate> e;
    e.push_back(badM1);
    error.clear();
    check(!calculateM2(e, error) && error.find("M1") != std::string::npos,
          "S tidak dihitung bila M1 belum valid");
}

void testSingleAndSeparatedScenarios() {
    std::vector<Candidate> one;
    one.push_back(makeCandidate("S-1", "Perkotaan Fiktif", 100.0, 200.0, 10.0));
    M2BoundsBySkenario bounds;
    std::string error;
    check(computeM2BoundsBySkenario(one, bounds, error) && bounds.size() == 1,
          "satu skenario terdeteksi pada bounds M2");
    check(bounds["Perkotaan Fiktif"].kebutuhan.constant &&
          bounds["Perkotaan Fiktif"].defisit.constant &&
          bounds["Perkotaan Fiktif"].jarak.constant,
          "satu record membuat semua indikator M2 konstan");
    error.clear();
    check(calculateM2(one, error), "M2 satu record berhasil");
    check(one[0].skorKebutuhan == 50.0 && one[0].skorDefisit == 50.0 &&
          one[0].skorJarak == 50.0 && one[0].m2 == 50.0,
          "rentang nol: semua indikator M2 dan M2 menjadi 50");
    check(std::fabs(one[0].s - 55.0) <= EPS, "S satu record = 0.50*60 + 0.50*50 = 55");

    std::vector<Candidate> records;
    records.push_back(makeCandidate("P-1", "Perkotaan Fiktif", 0.0, 0.0, 10.0));
    records.push_back(makeCandidate("P-2", "Perkotaan Fiktif", 0.0, 100.0, 10.0));
    records.push_back(makeCandidate("G-1", "Pinggiran Fiktif", 100.0, 100.0, 10.0));
    records.push_back(makeCandidate("G-2", "Pinggiran Fiktif", 100.0, 200.0, 10.0));
    Candidate bad = makeCandidate("B-1", "Perkotaan Fiktif", 0.0, 1000000.0, 1000.0);
    bad.status = RecordStatus::INVALID;
    records.push_back(bad);

    error.clear();
    check(calculateM2(records, error) && error.empty(), "normalisasi M2 per skenario berhasil");
    Candidate* p2 = findByKode(records, "P-2");
    Candidate* g1 = findByKode(records, "G-1");
    Candidate* b1 = findByKode(records, "B-1");
    check(p2 != nullptr && g1 != nullptr && b1 != nullptr, "semua fixture M2 ditemukan");
    check(p2->skorKebutuhan == 100.0 && p2->skorDefisit == 100.0,
          "grup 0-100 memberi skor 100 untuk kebutuhan dan defisit maksimum");
    check(g1->skorKebutuhan == 0.0 && g1->skorDefisit == 0.0,
          "grup 100-200 memberi skor 0 untuk nilai minimum");
    check(p2->skorJarak == 50.0 && g1->skorJarak == 50.0,
          "jarak konstan dalam grup menghasilkan skor 50");
    check(std::fabs(p2->m2 - 87.5) <= EPS, "M2 P-2 = 87,5 sesuai bobot 45/30/25");
    check(std::fabs(g1->m2 - 12.5) <= EPS, "M2 G-1 = 12,5 sesuai bobot 45/30/25");
    check(std::fabs(p2->s - 73.75) <= EPS && std::fabs(g1->s - 36.25) <= EPS,
          "S mengikuti 0.50M1 + 0.50M2 pada tiap skenario");
    check(b1->m2 == 0.0 && b1->s == 0.0, "record INVALID tidak diberi skor M2/S");

    bounds.clear();
    error.clear();
    computeM2BoundsBySkenario(records, bounds, error);
    check(bounds.size() == 2 && bounds["Perkotaan Fiktif"].kebutuhan.max == 100.0 &&
          bounds["Perkotaan Fiktif"].jarak.max == 10.0,
          "record INVALID tidak ikut menentukan batas M2");
}

void testCsvIntegration() {
    CandidateList list;
    std::ostringstream log;
    LoadSummary summary = loadCsvIntoList("data/dataset_synthetic.csv", list, log);
    check(summary.loaded == 30 && list.count() == 30, "CSV utama dimuat 30 record");

    std::vector<Candidate> records = collectValidRecords(list);
    std::string error;
    check(calculateM1(records, error) && error.empty(), "M1 dihitung sebelum M2");
    error.clear();
    check(calculateM2(records, error) && error.empty(), "M2 dihitung untuk 30 record VALID");

    M2BoundsBySkenario bounds;
    error.clear();
    computeM2BoundsBySkenario(records, bounds, error);
    check(bounds.size() == 3, "dataset memiliki tiga grup skenario M2");

    bool inRange = true;
    bool aggregateConsistent = true;
    bool hasPrecision = false;
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Candidate& c = records[i];
        if (c.skorKebutuhan < 0.0 || c.skorKebutuhan > 100.0 ||
            c.skorDefisit < 0.0 || c.skorDefisit > 100.0 ||
            c.skorJarak < 0.0 || c.skorJarak > 100.0 ||
            c.m2 < 0.0 || c.m2 > 100.0 || c.s < 0.0 || c.s > 100.0) {
            inRange = false;
        }
        if (std::fabs(c.m2 - aggregateM2(c.skorKebutuhan, c.skorDefisit,
                                         c.skorJarak)) > EPS ||
            std::fabs(c.s - aggregateFinalScore(c.m1, c.m2)) > EPS) {
            aggregateConsistent = false;
        }
        if (std::fabs(round2(c.skorJarak) - c.skorJarak) > EPS) {
            hasPrecision = true;
        }
    }
    check(inRange, "semua skor M2 dan S berada pada rentang 0-100");
    check(aggregateConsistent, "M2 dan S konsisten dengan agregasi presisi penuh");
    check(hasPrecision, "skor indikator M2 menyimpan presisi lebih dari dua desimal");

    Candidate* a = findByKode(records, "K04-029");
    Candidate* b = findByKode(records, "K04-030");
    check(a != nullptr && b != nullptr && std::fabs(a->m2 - b->m2) <= EPS &&
          std::fabs(a->s - b->s) <= EPS,
          "record kembar K04-029/030 menghasilkan M2 dan S identik");
}

}

int main() {
    testWeightsAndDerivedValue();
    testOrdinalMapping();
    testInvalidInputsAndEmptyData();
    testSingleAndSeparatedScenarios();
    testCsvIntegration();

    std::cout << "\nRingkasan test M2: PASS=" << gPassed << " FAIL=" << gFailed << '\n';
    return gFailed == 0 ? 0 : 1;
}
