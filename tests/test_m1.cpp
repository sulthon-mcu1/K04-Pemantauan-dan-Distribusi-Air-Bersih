#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../src/algorithms.hpp"
#include "../src/data_loader.hpp"
#include "../src/m1.hpp"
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
                        double volume, double kualitas, double kontinuitas) {
    Candidate c;
    c.kode = kode;
    c.wilayah = "Wilayah " + kode;
    c.skenario = skenario;
    c.volume = volume;
    c.kualitas = kualitas;
    c.kontinuitas = kontinuitas;
    c.kebutuhan = volume;
    c.jarak = 0.0;
    std::string reason;
    validateCandidate(c, reason);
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

void testWeightsAndDirections() {
    double total = M1_WEIGHT_VOLUME + M1_WEIGHT_KUALITAS + M1_WEIGHT_KONTINUITAS;
    check(std::fabs(total - 1.0) <= EPS, "total bobot M1 tepat 100%");
    check(M1_WEIGHT_VOLUME == 0.40 && M1_WEIGHT_KUALITAS == 0.35 &&
          M1_WEIGHT_KONTINUITAS == 0.25, "bobot M1 Persis 40/35/25 persen");

    check(scoreVolume(0.0, 0.0, 100.0) == 0.0, "BENEFIT nilai minimum menjadi 0");
    check(scoreVolume(50.0, 0.0, 100.0) == 50.0, "BENEFIT nilai tengah menjadi 50");
    check(scoreVolume(100.0, 0.0, 100.0) == 100.0, "BENEFIT nilai maksimum menjadi 100");
    check(scoreKualitas(25.0, 0.0, 100.0) == 25.0, "skor kualitas memakai BENEFIT langsung");
    check(scoreKontinuitas(18.0, 0.0, 24.0) == 75.0,
          "skor kontinuitas 18 dari 24 jam menjadi 75");

    check(normalizeMinMax(0.0, 0.0, 100.0, ScoreDirection::COST) == 100.0,
          "COST nilai minimum menjadi 100");
    check(normalizeMinMax(50.0, 0.0, 100.0, ScoreDirection::COST) == 50.0,
          "COST nilai tengah menjadi 50");
    check(normalizeMinMax(100.0, 0.0, 100.0, ScoreDirection::COST) == 0.0,
          "COST nilai maksimum menjadi 0");
    check(normalizeMinMax(75.0, 0.0, 100.0, ScoreDirection::URGENCY) == 75.0,
          "URGENCY mengikuti arah BENEFIT");

    check(scoreVolume(42.0, 42.0, 42.0) == 50.0, "max==min pada volume menghasilkan 50");
    check(scoreKualitas(7.0, 7.0, 7.0) == 50.0, "max==min pada kualitas menghasilkan 50");
    check(scoreKontinuitas(3.0, 3.0, 3.0) == 50.0,
          "max==min pada kontinuitas menghasilkan 50");
    check(normalizeMinMax(9.0, 9.0, 9.0, ScoreDirection::COST) == 50.0,
          "max==min COST menghasilkan 50");
    check(normalizeMinMax(9.0, 9.0, 9.0, ScoreDirection::URGENCY) == 50.0,
          "max==min URGENCY menghasilkan 50");

    double manual = aggregateM1(80.0, 60.0, 40.0);
    check(std::fabs(manual - 63.0) <= EPS,
          "contoh hitung manual 0.40*80 + 0.35*60 + 0.25*40 = 63");
}

void testCategoryMapping() {
    check(isValidSkenario("Perkotaan Fiktif"), "kategori Perkotaan Fiktif dikenal");
    check(isValidSkenario("Pinggiran Fiktif"), "kategori Pinggiran Fiktif dikenal");
    check(isValidSkenario("Perdesaan Fiktif"), "kategori Perdesaan Fiktif dikenal");
    check(!isValidSkenario("Perkotaan"), "kategori hampir sama ditolak");
    check(!isValidSkenario("Skenario Lain"), "kategori tak dikenal ditolak");

    Candidate unknown = makeCandidate("U-1", "Skenario Lain", 100.0, 50.0, 12.0);
    check(unknown.status == RecordStatus::INVALID, "kategori tak dikenal menjadi INVALID");
    check(unknown.alasanStatus.find("skenario") != std::string::npos,
          "alasan INVALID menyebut scenario");

    Candidate emptyScenario = makeCandidate("U-2", "", 100.0, 50.0, 12.0);
    check(emptyScenario.status == RecordStatus::DATA_INCOMPLETE,
          "kategori kosong menjadi DATA_INCOMPLETE");
}

void testEmptyAndSingleRecord() {
    std::vector<Candidate> empty;
    std::string error;
    bool ok = calculateM1(empty, error);
    check(!ok && !error.empty(), "data kosong ditolak dengan pesan, bukan skor 0");

    std::vector<Candidate> noValid;
    Candidate invalid = makeCandidate("N-1", "Perkotaan Fiktif", 100.0, 50.0, 12.0);
    invalid.status = RecordStatus::INVALID;
    noValid.push_back(invalid);
    error.clear();
    ok = calculateM1(noValid, error);
    check(!ok && error.find("tidak ada record VALID") != std::string::npos,
          "kumpulan tanpa record VALID ditolak");

    std::vector<Candidate> one;
    one.push_back(makeCandidate("S-1", "Perkotaan Fiktif", 100.0, 50.0, 12.0));
    M1BoundsBySkenario bounds;
    error.clear();
    ok = computeM1BoundsBySkenario(one, bounds, error);
    check(ok && bounds.size() == 1, "satu skenario terdeteksi pada bounds");
    check(bounds["Perkotaan Fiktif"].volume.constant &&
          bounds["Perkotaan Fiktif"].kualitas.constant &&
          bounds["Perkotaan Fiktif"].kontinuitas.constant,
          "satu record membuat semua indikator konstan");
    error.clear();
    ok = calculateM1(one, error);
    check(ok && one[0].skorVolume == 50.0 && one[0].skorKualitas == 50.0 &&
          one[0].skorKontinuitas == 50.0 && one[0].m1 == 50.0,
          "rentang nol: semua skor indikator dan M1 menjadi 50");
}

void testScenarioSeparationAndStatusFilter() {
    std::vector<Candidate> records;
    records.push_back(makeCandidate("P-1", "Perkotaan Fiktif", 0.0, 50.0, 12.0));
    records.push_back(makeCandidate("P-2", "Perkotaan Fiktif", 100.0, 50.0, 12.0));
    records.push_back(makeCandidate("G-1", "Pinggiran Fiktif", 100.0, 50.0, 12.0));
    records.push_back(makeCandidate("G-2", "Pinggiran Fiktif", 200.0, 50.0, 12.0));
    Candidate bad = makeCandidate("B-1", "Perkotaan Fiktif", 1000000.0, 150.0, 24.0);
    bad.status = RecordStatus::INVALID;
    records.push_back(bad);

    std::string error;
    bool ok = calculateM1(records, error);
    check(ok && error.empty(), "normalisasi per skenario berhasil");
    Candidate* p2 = findByKode(records, "P-2");
    Candidate* g1 = findByKode(records, "G-1");
    Candidate* b1 = findByKode(records, "B-1");
    check(p2 != nullptr && g1 != nullptr && b1 != nullptr, "semua fixture ditemukan");
    check(p2->skorVolume == 100.0, "volume 100 pada grup 0-100 mendapat skor 100");
    check(g1->skorVolume == 0.0, "volume 100 pada grup 100-200 mendapat skor 0");
    check(std::fabs(p2->m1 - 70.0) <= EPS, "M1 P-2 = 70 sesuai bobot 40/35/25");
    check(std::fabs(g1->m1 - 30.0) <= EPS, "M1 G-1 = 30 sesuai bobot 40/35/25");
    check(b1->m1 == 0.0 && b1->skorVolume == 0.0,
          "record INVALID tidak diberi skor M1");

    M1BoundsBySkenario bounds;
    error.clear();
    ok = computeM1BoundsBySkenario(records, bounds, error);
    check(ok && bounds.size() == 2, "hanya dua skenario VALID yang dipakai sebagai grup");
    check(bounds["Perkotaan Fiktif"].volume.max == 100.0,
          "record INVALID tidak ikut menentukan max volume");
}

void testCsvIntegration() {
    CandidateList list;
    std::ostringstream log;
    LoadSummary summary = loadCsvIntoList("data/dataset_synthetic.csv", list, log);
    check(summary.loaded == 30 && list.count() == 30, "CSV utama dimuat 30 record");

    std::vector<Candidate> records = collectValidRecords(list);
    std::string error;
    bool ok = calculateM1(records, error);
    check(ok && error.empty(), "M1 dihitung untuk seluruh record VALID CSV");

    M1BoundsBySkenario bounds;
    error.clear();
    computeM1BoundsBySkenario(records, bounds, error);
    check(bounds.size() == 3, "dataset memiliki tiga grup skenario VALID");

    bool inRange = true;
    bool aggregateConsistent = true;
    bool hasPrecision = false;
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Candidate& c = records[i];
        if (c.skorVolume < 0.0 || c.skorVolume > 100.0 ||
            c.skorKualitas < 0.0 || c.skorKualitas > 100.0 ||
            c.skorKontinuitas < 0.0 || c.skorKontinuitas > 100.0 ||
            c.m1 < 0.0 || c.m1 > 100.0) {
            inRange = false;
        }
        if (std::fabs(c.m1 - aggregateM1(c.skorVolume, c.skorKualitas,
                                         c.skorKontinuitas)) > EPS) {
            aggregateConsistent = false;
        }
        if (std::fabs(round2(c.skorVolume) - c.skorVolume) > EPS) {
            hasPrecision = true;
        }
    }
    check(inRange, "semua skor M1 berada pada rentang 0-100");
    check(aggregateConsistent, "M1 setiap record sama dengan jumlah bobot terinternal");
    check(hasPrecision, "skor indikator menyimpan presisi lebih dari dua desimal");

    Candidate* a = findByKode(records, "K04-029");
    Candidate* b = findByKode(records, "K04-030");
    check(a != nullptr && b != nullptr && std::fabs(a->m1 - b->m1) <= EPS,
          "record kembar K04-029/030 menghasilkan M1 identik");
}

} // namespace

int main() {
    testWeightsAndDirections();
    testCategoryMapping();
    testEmptyAndSingleRecord();
    testScenarioSeparationAndStatusFilter();
    testCsvIntegration();

    std::cout << "\nRingkasan test M1: PASS=" << gPassed << " FAIL=" << gFailed << '\n';
    return gFailed == 0 ? 0 : 1;
}
