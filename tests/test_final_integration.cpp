#include <cmath>
#include <cstdio>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "../src/action_stack.hpp"
#include "../src/algorithms.hpp"
#include "../src/call_trace.hpp"
#include "../src/console_input.hpp"
#include "../src/data_loader.hpp"
#include "../src/file_handler.hpp"
#include "../src/linked_list.hpp"
#include "../src/m1.hpp"
#include "../src/m2.hpp"
#include "../src/models.hpp"
#include "../src/ranking_flow.hpp"
#include "../src/report.hpp"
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

Candidate makeCandidate(const std::string& kode, const std::string& wilayah,
                        const std::string& skenario, double volume, double kualitas,
                        double kontinuitas, double kebutuhan, double jarak) {
    Candidate c;
    c.kode = kode;
    c.wilayah = wilayah;
    c.skenario = skenario;
    c.volume = volume;
    c.kualitas = kualitas;
    c.kontinuitas = kontinuitas;
    c.kebutuhan = kebutuhan;
    c.jarak = jarak;
    std::string reason;
    validateCandidate(c, reason);
    return c;
}

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

std::string joinedTrace(const TraceLog& trace) {
    std::ostringstream out;
    trace.print(out);
    return out.str();
}

void testScoreAndRankingIntegration() {
    CandidateList list;
    std::ostringstream loadLog;
    LoadSummary summary = loadCsvIntoList("data/dataset_synthetic.csv", list, loadLog);
    check(summary.loaded == 30 && list.count() == 30, "dataset utama memuat 30 record VALID");
    check(list.head != nullptr && std::fabs(list.head->data.s) <= EPS,
          "skor akhir belum tersimpan sebelum menu hitung skor");

    TraceLog trace;
    std::string error;
    check(calculateScoresInList(trace, list, error) && error.empty(),
          "calculateScoresInList menghitung dan menyimpan skor");
    check(std::isfinite(list.head->data.m1) && std::isfinite(list.head->data.m2) &&
          std::isfinite(list.head->data.s) && list.head->data.s > 0.0,
          "skor tersimpan kembali ke node linked list");
    check(contains(joinedTrace(trace), "calculateScores()") &&
          contains(joinedTrace(trace), "calculateM1()") &&
          contains(joinedTrace(trace), "calculateM2()"),
          "jejak Call Stack menyertakan calculateScores/M1/M2");

    std::vector<Candidate> ranked = showRanking(trace, list, SortKey::SKOR_AKHIR);
    check(ranked.size() == 30, "ranking akhir hanya berisi 30 record VALID");
    bool descending = true;
    double maxScore = ranked.front().s;
    for (std::size_t i = 0; i < ranked.size(); ++i) {
        if (ranked[i].s > maxScore) {
            maxScore = ranked[i].s;
        }
        if (i + 1 < ranked.size()) {
            if (ranked[i].s < ranked[i + 1].s - EPS ||
                (std::fabs(ranked[i].s - ranked[i + 1].s) <= EPS &&
                 ranked[i].m1 < ranked[i + 1].m1 - EPS)) {
                descending = false;
            }
        }
    }
    check(descending, "urutan S menurun dengan tie M1 menurun");
    check(std::fabs(ranked.front().s - maxScore) <= EPS,
          "record pertama ranking memiliki S maksimum");

    std::ostringstream report;
    writeRankingReport(report, trace, list, SortKey::SKOR_AKHIR,
                       "Ranking akhir S menurun (Selection Sort manual)");
    std::string text = report.str();
    check(contains(text, "Ranking akhir S menurun") &&
          contains(text, "30 record VALID") &&
          contains(text, "1. " + ranked.front().kode),
          "laporan ranking menampilkan label, jumlah, dan urutan");
    check(contains(text, "Tidak ada record dikeluarkan"),
          "laporan ranking menyatakan semua record VALID");

    CandidateList empty;
    error.clear();
    check(!calculateScoresInList(trace, empty, error) && contains(error, "tidak ada record VALID"),
          "list kosong ditolak tanpa crash");
}

void testTieBreakAndExcludedReasons() {
    Candidate d = makeCandidate("D", "Wilayah D", "Perkotaan Fiktif", 100, 50, 12, 200, 10);
    Candidate b = makeCandidate("B", "Wilayah B", "Perkotaan Fiktif", 100, 50, 12, 200, 10);
    Candidate a = makeCandidate("A", "Wilayah A", "Perkotaan Fiktif", 100, 50, 12, 200, 10);
    Candidate c = makeCandidate("C", "Wilayah C", "Perkotaan Fiktif", 100, 50, 12, 200, 10);
    d.s = 90.0; d.m1 = 10.0;
    b.s = 80.0; b.m1 = 90.0;
    a.s = 80.0; a.m1 = 70.0;
    c.s = 80.0; c.m1 = 70.0;
    std::vector<Candidate> items;
    items.push_back(c);
    items.push_back(a);
    items.push_back(b);
    items.push_back(d);
    selectionSort(items, SortKey::SKOR_AKHIR);
    check(items[0].kode == "D" && items[1].kode == "B" &&
          items[2].kode == "A" && items[3].kode == "C",
          "ranking S: S tertinggi, lalu M1, lalu kode menaik");

    CandidateList mixed;
    Candidate valid = makeCandidate("V-1", "Wilayah V-1", "Perkotaan Fiktif",
                                    100, 50, 12, 200, 10);
    valid.s = 70.0;
    valid.m1 = 60.0;
    valid.m2 = 80.0;
    Candidate incomplete = makeCandidate("I-1", "Wilayah I-1", "Perkotaan Fiktif",
                                         std::numeric_limits<double>::quiet_NaN(),
                                         50, 12, 200, 10);
    Candidate invalid = makeCandidate("X-1", "Wilayah X-1", "Perkotaan Fiktif",
                                      100, 150, 12, 200, 10);
    mixed.insertBack(valid);
    mixed.insertBack(incomplete);
    mixed.insertBack(invalid);

    std::ostringstream excluded;
    writeExcludedRecords(excluded, mixed);
    std::string excludedText = excluded.str();
    check(contains(excludedText, "Tidak masuk ranking (2 record)") &&
          contains(excludedText, "I-1") && contains(excludedText, "DATA_INCOMPLETE") &&
          contains(excludedText, "X-1") && contains(excludedText, "INVALID") &&
          contains(excludedText, "alasan:"),
          "record non-valid ditampilkan dengan status dan alasan");

    TraceLog trace;
    std::ostringstream report;
    writeRankingReport(report, trace, mixed, SortKey::SKOR_AKHIR, "Ranking akhir");
    std::string reportText = report.str();
    check(contains(reportText, "1 record VALID") &&
          contains(reportText, "1. V-1") &&
          !contains(reportText, "2. I-1") && !contains(reportText, "3. X-1"),
          "hanya record VALID yang diberi nomor urut ranking");
}

void testActionStack() {
    ActionStack stack;
    Action action;
    check(stack.empty() && stack.count() == 0 && !stack.peek(action) && !stack.pop(action),
          "stack kosong aman untuk peek dan pop");
    check(stack.push("tambah", "V-1") && stack.push("ubah", "V-2") && stack.count() == 2,
          "push manual menyimpan dua aksi");
    check(stack.peek(action) && action.label == "ubah", "peek melihat aksi teratas");
    check(stack.pop(action) && action.label == "ubah" && action.detail == "V-2",
          "pop pertama mengambil aksi terakhir");
    check(stack.pop(action) && action.label == "tambah" && action.detail == "V-1",
          "pop kedua mengambil aksi sebelumnya");
    check(stack.empty() && !stack.pop(action), "stack kembali kosong setelah dua pop");

    for (std::size_t i = 0; i < ACTION_STACK_CAPACITY; ++i) {
        stack.push("aksi", std::to_string(i));
    }
    check(stack.count() == ACTION_STACK_CAPACITY &&
          !stack.push("lebih", "kapasitas penuh"),
          "stack penuh menolak push tanpa overflow");
    std::ostringstream out;
    stack.print(out);
    check(contains(out.str(), "1. aksi — 99") &&
          contains(out.str(), "100. aksi — 0"),
          "tampilan riwayat mengikuti urutan LIFO");
}

void testInputHelpers() {
    std::istringstream choices("abc\n99\n0\n");
    int value = -1;
    check(readMenuChoice(choices, value) == InputResult::INVALID,
          "pilihan nonangka ditolak");
    check(readMenuChoice(choices, value) == InputResult::OK && value == 99,
          "pilihan numerik dibaca setelah input rusak dibuang");
    check(readMenuChoice(choices, value) == InputResult::OK && value == 0,
          "pilihan 0 terbaca sebagai keluar");

    std::istringstream ended("");
    check(readMenuChoice(ended, value) == InputResult::END,
          "EOF menghasilkan END, bukan loop tak hingga");

    std::istringstream tokens("K04-015\n");
    std::string token;
    check(readToken(tokens, token) == InputResult::OK && token == "K04-015",
          "token kode terbaca lengkap");

    std::istringstream line("\nWilayah Fiktif 015\n");
    std::string text;
    check(readLineValue(line, text) == InputResult::OK && text == "Wilayah Fiktif 015",
          "baris wilayah dengan spasi terbaca setelah newline sisa");

    std::istringstream blank("\n   \n");
    check(readLineValue(blank, text) == InputResult::OK && isBlank(text),
          "baris kosong/ber-spasi terdeteksi sebagai blank");

    std::istringstream number("abc\n12.5\n");
    double numberValue = 0.0;
    check(readDoubleValue(number, numberValue) == InputResult::INVALID,
          "input angka nonnumerik ditolak");
    check(readDoubleValue(number, numberValue) == InputResult::OK &&
          std::fabs(numberValue - 12.5) <= EPS,
          "input angka valid terbaca setelah perbaikan stream");
    check(isBlank("   \t") && !isBlank("K04-015"),
          "isBlank membedakan spasi dan teks");
}

void testSaveLoadRoundTrip() {
    const char* path = "data/test_final_integration_k04.csv";
    CandidateList empty;
    std::string error;
    SaveSummary emptySave = saveListToCsv(path, empty, error);
    check(!emptySave.saved && !error.empty(), "simpan list kosong ditolak");

    CandidateList list;
    std::ostringstream loadLog;
    loadCsvIntoList("data/dataset_synthetic.csv", list, loadLog);
    SaveSummary save = saveListToCsv(path, list, error);
    check(save.saved && save.written == 30 && error.empty(),
          "simpan menulis 30 record ke CSV");

    save = saveListToCsv(path, list, error);
    check(save.saved && save.written == 30, "simpan kedua menimpa file uji dengan 30 record");

    CandidateList restored;
    std::ostringstream roundTripLog;
    LoadSummary loaded = loadListReplacing(path, restored, roundTripLog);
    check(loaded.fileOpened && loaded.headerValid && loaded.loaded == 30 &&
          restored.count() == 30 && loaded.validCount == 30,
          "muat memulihkan 30 record VALID");
    check(restored.head != nullptr && restored.tail != nullptr &&
          restored.head->data.kode == list.head->data.kode &&
          restored.tail->data.kode == list.tail->data.kode,
          "record pertama dan terakhir identik setelah round trip");
    TraceLog trace;
    std::string scoreError;
    check(calculateScoresInList(trace, restored, scoreError) &&
          std::isfinite(restored.head->data.s),
          "skor dapat dihitung ulang pada dataset hasil muat");

    CandidateList preserved;
    loadCsvIntoList("data/dataset_synthetic.csv", preserved, loadLog);
    int before = preserved.count();
    std::ostringstream missingLog;
    LoadSummary missing = loadListReplacing("data/tidak_ada_k04.csv", preserved, missingLog);
    check(!missing.fileOpened && preserved.count() == before,
          "gagal muat tidak merusak dataset lama");

    check(std::remove(path) == 0, "file uji dibersihkan setelah pengujian");
}

}

int main() {
    testScoreAndRankingIntegration();
    testTieBreakAndExcludedReasons();
    testActionStack();
    testInputHelpers();
    testSaveLoadRoundTrip();

    std::cout << "\nRingkasan test integrasi akhir: PASS=" << gPassed
              << " FAIL=" << gFailed << '\n';
    return gFailed == 0 ? 0 : 1;
}
