#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "../src/algorithms.hpp"
#include "../src/call_trace.hpp"
#include "../src/data_loader.hpp"
#include "../src/linked_list.hpp"
#include "../src/models.hpp"
#include "../src/ranking_flow.hpp"
#include "../src/validation.hpp"

namespace {

int gPassed = 0;
int gFailed = 0;

void check(bool condition, const std::string& label) {
    if (condition) {
        ++gPassed;
        std::cout << "[PASS] " << label << '\n';
    } else {
        ++gFailed;
        std::cout << "[FAIL] " << label << '\n';
    }
}

Candidate makeCandidate(const std::string& kode, double volume, double s, double m1) {
    Candidate c;
    c.kode = kode;
    c.wilayah = "Area " + kode;
    c.skenario = "Perkotaan Fiktif";
    c.volume = volume;
    c.kualitas = 70.0;
    c.kontinuitas = 12.0;
    c.kebutuhan = volume + 200.0;
    c.jarak = 10.0;
    std::string reason;
    validateCandidate(c, reason);
    c.s = s;
    c.m1 = m1;
    return c;
}

std::string joinedTrace(const TraceLog& trace) {
    std::ostringstream out;
    for (std::size_t i = 0; i < trace.lines.size(); ++i) {
        out << trace.lines[i] << '\n';
    }
    return out.str();
}

void testEmptyAndOneElement() {
    CandidateList empty;
    TraceLog trace;
    std::vector<Candidate> records = showRanking(trace, empty, SortKey::SKOR_AKHIR);
    check(records.empty(), "list kosong: ranking kosong tanpa crash");
    selectionSort(records, SortKey::KODE);
    selectionSort(records, SortKey::VOLUME);
    check(records.empty(), "selectionSort pada vektor kosong aman");
    check(linearSearchByKode(empty, "X-1") == nullptr, "linear search ID pada list kosong = nullptr");
    check(linearSearchByWilayah(empty, "Area X-1") == nullptr,
          "linear search wilayah pada list kosong = nullptr");
    std::string traceText = joinedTrace(trace);
    check(traceText.find("showRanking()") != std::string::npos &&
          traceText.find("buildRanking()") != std::string::npos &&
          traceText.find("collectValidRecords()") != std::string::npos,
          "rangkaian panggilan tercatat walau list kosong");

    CandidateList one;
    one.insertBack(makeCandidate("ONE-1", 1000.0, 60.0, 55.0));
    std::vector<Candidate> oneRecords = collectValidRecords(one);
    check(oneRecords.size() == 1, "satu elemen: collect menghasilkan 1 record");
    selectionSort(oneRecords, SortKey::SKOR_AKHIR);
    check(oneRecords[0].kode == "ONE-1", "satu elemen tetap setelah sorting");
    check(linearSearchByKode(one, "ONE-1") == one.head, "satu elemen: ID ditemukan");
    check(linearSearchByKode(one, "ONE-2") == nullptr, "satu elemen: ID lain tidak ditemukan");
    check(linearSearchByWilayah(one, "Area ONE-1") == one.head,
          "satu elemen: wilayah ditemukan");
}

void testReverseOrderAndWholeRecordSwap() {
    std::vector<Candidate> records;
    for (int i = 6; i >= 1; --i) {
        std::string kode = "S-0" + std::to_string(i);
        records.push_back(makeCandidate(kode, i * 100.0, i * 10.0, i * 5.0));
    }
    check(records.front().kode == "S-06" && records.back().kode == "S-01",
          "input awal berurutan terbalik menurut kode");

    std::vector<Candidate> byKode = records;
    selectionSort(byKode, SortKey::KODE);
    bool kodeAscending = true;
    bool wholeRecordIntact = true;
    for (std::size_t i = 0; i < byKode.size(); ++i) {
        if (byKode[i].kode != "S-0" + std::to_string(i + 1)) kodeAscending = false;
        if (byKode[i].wilayah != "Area " + byKode[i].kode) wholeRecordIntact = false;
        if (byKode[i].s != (i + 1) * 10.0) wholeRecordIntact = false;
    }
    check(kodeAscending, "Selection Sort kode menaik berhasil");
    check(wholeRecordIntact, "tukar seluruh record: wilayah dan skor ikut berpindah");

    std::vector<Candidate> byVolume = records;
    selectionSort(byVolume, SortKey::VOLUME);
    bool volumeDescending = true;
    for (std::size_t i = 0; i < byVolume.size(); ++i) {
        if (byVolume[i].volume != (6 - static_cast<int>(i)) * 100.0) volumeDescending = false;
        if (byVolume[i].wilayah != "Area " + byVolume[i].kode) volumeDescending = false;
    }
    check(volumeDescending, "Selection Sort volume menurun (kriteria domain) berhasil");
}

void testTieBreak() {
    std::vector<Candidate> records;
    records.push_back(makeCandidate("T-3", 1000.0, 50.0, 70.0));
    records.push_back(makeCandidate("T-1", 1100.0, 50.0, 70.0));
    records.push_back(makeCandidate("T-2", 1200.0, 50.0, 90.0));
    records.push_back(makeCandidate("T-4", 1300.0, 80.0, 10.0));
    records.push_back(makeCandidate("T-0", 1400.0, 50.0, 70.0));
    selectionSort(records, SortKey::SKOR_AKHIR);

    const std::string expected[5] = {"T-4", "T-2", "T-0", "T-1", "T-3"};
    bool tieBreakCorrect = true;
    for (std::size_t i = 0; i < records.size(); ++i) {
        if (records[i].kode != expected[i]) tieBreakCorrect = false;
    }
    check(tieBreakCorrect, "tie-break S menurun, lalu M1 menurun, lalu kode menaik");
    check(records[0].s == 80.0 && records[1].m1 == 90.0,
          "prioritas S dan M1 teruji pada data seri");
}

void testOnlyValidRecordsAndSearch() {
    CandidateList list;
    Candidate valid = makeCandidate("V-1", 1000.0, 70.0, 60.0);
    Candidate incomplete = makeCandidate("I-1", 1000.0, 99.0, 99.0);
    incomplete.volume = std::numeric_limits<double>::quiet_NaN();
    std::string reason;
    validateCandidate(incomplete, reason);
    Candidate invalid = makeCandidate("X-1", 1000.0, 99.0, 99.0);
    invalid.kualitas = 150.0;
    validateCandidate(invalid, reason);

    check(incomplete.status == RecordStatus::DATA_INCOMPLETE, "fixture incomplete terdeteksi");
    check(invalid.status == RecordStatus::INVALID, "fixture invalid terdeteksi");
    list.insertBack(valid);
    list.insertBack(incomplete);
    list.insertBack(invalid);

    TraceLog trace;
    std::vector<Candidate> ranked = showRanking(trace, list, SortKey::SKOR_AKHIR);
    check(ranked.size() == 1 && ranked[0].kode == "V-1",
          "hanya record VALID yang masuk ranking");
    check(linearSearchByKode(list, "V-1") == list.head, "cari ID depan ditemukan");
    check(linearSearchByKode(list, "I-1") == list.head->next, "cari ID tengah ditemukan");
    check(linearSearchByKode(list, "X-1") == list.tail, "cari ID belakang ditemukan");
    check(linearSearchByKode(list, "ADA") == nullptr, "cari ID tidak ditemukan");
    check(linearSearchByWilayah(list, "Area V-1") == list.head,
          "cari atribut domain wilayah ditemukan");
    check(linearSearchByWilayah(list, "Area TIDAK") == nullptr,
          "cari wilayah tidak ditemukan");
}

void testCsvAndTraceOrder() {
    CandidateList list;
    std::ostringstream log;
    LoadSummary summary = loadCsvIntoList("data/dataset_synthetic.csv", list, log);
    check(summary.loaded == 30 && list.count() == 30, "CSV utama dimuat 30 record");
    check(linearSearchByKode(list, "K04-001") != nullptr, "cari K04-001 ditemukan");
    check(linearSearchByKode(list, "K04-030") != nullptr, "cari K04-030 ditemukan");
    check(linearSearchByKode(list, "K04-999") == nullptr, "cari K04-999 tidak ditemukan");
    check(linearSearchByWilayah(list, "Wilayah Fiktif 015") != nullptr,
          "cari wilayah fiktif dari CSV ditemukan");

    TraceLog trace;
    trace.enter("mainMenu()");
    std::vector<Candidate> ranked = showRanking(trace, list, SortKey::VOLUME);
    trace.leave("mainMenu()");
    check(ranked.size() == 30, "showRanking CSV menghasilkan 30 record VALID");
    check(ranked.front().volume >= ranked.back().volume,
          " hasil showRanking terurut volume menurun");

    std::string text = joinedTrace(trace);
    std::size_t pMain = text.find("-> mainMenu()");
    std::size_t pShow = text.find("-> showRanking()");
    std::size_t pBuild = text.find("-> buildRanking()");
    std::size_t pCollect = text.find("-> collectValidRecords()");
    std::size_t pSort = text.find("-> selectionSort()");
    std::size_t leaveCollect = text.find("<- collectValidRecords()");
    std::size_t leaveSort = text.find("<- selectionSort()");
    std::size_t leaveBuild = text.find("<- buildRanking()");
    std::size_t leaveShow = text.find("<- showRanking()");
    std::size_t leaveMain = text.find("<- mainMenu()");
    bool ordered = pMain < pShow && pShow < pBuild && pBuild < pCollect &&
                   pCollect < leaveCollect && leaveCollect < pSort && pSort < leaveSort &&
                   leaveSort < leaveBuild && leaveBuild < leaveShow && leaveShow < leaveMain;
    check(ordered, "urutan masuk/keluar fungsi mengikuti Call Stack runtime LIFO");
    check(text.find("mainMenu()") != std::string::npos &&
          text.find("struktur CallStack tiruan") == std::string::npos,
          "jejak berupa log, bukan struktur CallStack tiruan");
}

} // namespace

int main() {
    testEmptyAndOneElement();
    testReverseOrderAndWholeRecordSwap();
    testTieBreak();
    testOnlyValidRecordsAndSearch();
    testCsvAndTraceOrder();

    std::cout << "\nRingkasan test: PASS=" << gPassed << " FAIL=" << gFailed << '\n';
    return gFailed == 0 ? 0 : 1;
}
