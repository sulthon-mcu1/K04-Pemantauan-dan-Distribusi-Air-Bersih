#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

#include "../src/data_loader.hpp"
#include "../src/linked_list.hpp"
#include "../src/models.hpp"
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

Candidate makeCandidate(const std::string& kode, double volume, double kebutuhan) {
    Candidate c;
    c.kode = kode;
    c.wilayah = "Wilayah Uji";
    c.skenario = "Perkotaan Fiktif";
    c.volume = volume;
    c.kualitas = 70.0;
    c.kontinuitas = 12.0;
    c.kebutuhan = kebutuhan;
    c.jarak = 15.0;
    std::string reason;
    validateCandidate(c, reason);
    return c;
}

void testEmptyList() {
    CandidateList list;
    check(list.empty(), "list kosong terdeteksi");
    check(list.count() == 0, "count list kosong = 0");
    check(list.head == nullptr && list.tail == nullptr, "head dan tail kosong nullptr");
    check(list.find("TIDAK-ADA") == nullptr, "find pada list kosong = nullptr");
    check(!list.removeFront(), "removeFront pada list kosong = false");
    check(!list.removeBack(), "removeBack pada list kosong = false");
    check(!list.removeByKode("TIDAK-ADA"), "removeByKode pada list kosong = false");
    check(!list.update("TIDAK-ADA", makeCandidate("TIDAK-ADA", 1000, 1200)),
          "update pada list kosong = false");
    list.clear();
    check(list.count() == 0, "clear pada list kosong aman");
    std::ostringstream out;
    list.display(out);
    check(out.str().find("List kosong") != std::string::npos, "display list kosong");
}

void testOneNode() {
    CandidateList list;
    Candidate c = makeCandidate("T-001", 1000.0, 1500.0);
    check(c.status == RecordStatus::VALID, "candidate uji valid");
    check(c.defisit == 500.0, "defisit turunan satu node = 500");
    check(list.insertBack(c), "insertBack satu node berhasil");
    check(list.count() == 1, "count satu node = 1");
    check(list.head == list.tail && list.head != nullptr, "head == tail pada satu node");
    check(list.head->next == nullptr, "next node tunggal = nullptr");
    check(list.find("T-001") == list.head, "find satu node menemukan node yang sama");
    check(!list.insertBack(c), "duplikat kode ditolak saat insert");
    check(!list.insertFront(c), "duplikat kode ditolak saat insertFront");
    check(list.count() == 1, "count tetap 1 setelah duplikat ditolak");

    Candidate updated = makeCandidate("T-001", 2000.0, 1500.0);
    check(list.update("T-001", updated), "update record yang ada berhasil");
    check(list.find("T-001")->data.volume == 2000.0, "nilai hasil update tersimpan");
    check(list.find("T-001")->data.defisit == 0.0, "defisit dihitung ulang saat update");
    check(!list.update("TIDAK-ADA", updated), "update kode tidak ditemukan = false");

    check(list.removeBack(), "removeBack satu node berhasil");
    check(list.count() == 0 && list.head == nullptr && list.tail == nullptr,
          "list kembali kosong setelah removeBack");
    check(list.insertBack(c), "insert ulang setelah kosong berhasil");
    check(list.removeFront(), "removeFront satu node berhasil");
    check(list.count() == 0 && list.head == nullptr && list.tail == nullptr,
          "list kembali kosong setelah removeFront");
}

void testManyNodesAndDeletePositions() {
    CandidateList list;
    const std::string codes[5] = {"N-1", "N-2", "N-3", "N-4", "N-5"};
    for (int i = 0; i < 5; ++i) {
        Candidate c = makeCandidate(codes[i], 1000.0 + i * 100.0, 1500.0 + i * 50.0);
        check(list.insertBack(c), std::string("insert banyak node ") + codes[i]);
    }
    check(list.count() == 5, "count banyak node = 5");
    check(list.head != nullptr && list.head->data.kode == "N-1", "head = N-1");
    check(list.tail != nullptr && list.tail->data.kode == "N-5", "tail = N-5");
    check(list.tail->next == nullptr, "tail->next = nullptr");

    int traversed = 0;
    std::string lastKode;
    for (Node* current = list.head; current != nullptr; current = current->next) {
        ++traversed;
        lastKode = current->data.kode;
    }
    check(traversed == 5, "traversal linked list mengunjungi 5 node");
    check(lastKode == "N-5", "traversal berakhir di N-5");

    check(list.insertFront(makeCandidate("N-0", 900.0, 1200.0)), "insertFront N-0 berhasil");
    check(list.head->data.kode == "N-0" && list.count() == 6, "head baru N-0 count 6");

    // Delete awal.
    check(list.removeFront(), "delete awal (N-0) berhasil");
    check(list.head->data.kode == "N-1" && list.count() == 5, "head kembali N-1");

    // Delete tengah.
    check(list.removeByKode("N-3"), "delete tengah (N-3) berhasil");
    check(list.find("N-3") == nullptr && list.count() == 4, "N-3 terhapus count 4");
    check(list.find("N-2")->next == list.find("N-4"), "relink N-2 menunjuk N-4");

    // Delete akhir.
    check(list.removeBack(), "delete akhir (N-5) berhasil");
    check(list.tail->data.kode == "N-4" && list.tail->next == nullptr && list.count() == 3,
          "tail baru N-4 count 3");

    // Delete head lewat removeByKode dan tail lewat removeByKode.
    check(list.removeByKode("N-1"), "removeByKode head (N-1) berhasil");
    check(list.head->data.kode == "N-2" && list.count() == 2, "head baru N-2");
    check(list.removeByKode("N-4"), "removeByKode tail (N-4) berhasil");
    check(list.tail->data.kode == "N-2" && list.count() == 1, "tail baru N-2 count 1");
    check(!list.removeByKode("TIDAK-ADA"), "delete ID tidak ditemukan = false");
    check(list.removeByKode("N-2"), "hapus node terakhir berhasil");
    check(list.empty() && list.head == nullptr && list.tail == nullptr,
          "list kosong setelah semua node dihapus");

    // Uji update rename bentrok dan sukses rename.
    CandidateList renameList;
    renameList.insertBack(makeCandidate("R-1", 1000.0, 1300.0));
    renameList.insertBack(makeCandidate("R-2", 1100.0, 1400.0));
    check(!renameList.update("R-1", makeCandidate("R-2", 1200.0, 1400.0)),
          "update rename ke kode duplikat ditolak");
    check(renameList.update("R-1", makeCandidate("R-3", 1200.0, 1400.0)),
          "update rename ke kode unik berhasil");
    check(renameList.find("R-1") == nullptr && renameList.find("R-3") != nullptr,
          "kode berubah dari R-1 menjadi R-3");
    renameList.clear();
    check(renameList.count() == 0 && renameList.head == nullptr && renameList.tail == nullptr,
          "clear mengosongkan list");
    renameList.clear();
    check(renameList.count() == 0, "clear kedua kali aman");
}

void testCsvLoading() {
    CandidateList list;
    std::ostringstream log;
    LoadSummary summary = loadCsvIntoList("data/dataset_synthetic.csv", list, log);
    check(summary.fileOpened && summary.headerValid, "CSV utama terbuka dan header valid");
    check(summary.loaded == 30, "CSV utama memuat tepat 30 record");
    check(summary.errors == 0, "CSV utama tanpa error baris");
    check(summary.validCount == 30 && summary.incompleteCount == 0 && summary.invalidCount == 0,
          "CSV utama 30 record VALID");
    check(list.count() == 30, "linked list berisi 30 node");
    check(list.find("K04-001") != nullptr && list.find("K04-001")->data.volume == 0.0,
          "K04-001 batas volume 0 termuat");
    check(list.find("K04-030") != nullptr && list.find("K04-030")->data.jarak == 0.0,
          "K04-030 batas jarak 0 termuat");
    Node* twinA = list.find("K04-029");
    Node* twinB = list.find("K04-030");
    check(twinA != nullptr && twinB != nullptr &&
          twinA->data.volume == twinB->data.volume &&
          twinA->data.kualitas == twinB->data.kualitas &&
          twinA->data.kebutuhan == twinB->data.kebutuhan &&
          twinA->data.defisit == twinB->data.defisit,
          "K04-029 dan K04-030 kembar untuk uji tie-break");

    check(list.removeByKode("K04-015"), "hapus node tengah CSV berhasil");
    check(list.removeFront(), "hapus node awal CSV berhasil");
    check(list.removeBack(), "hapus node akhir CSV berhasil");
    check(list.count() == 27, "count CSV setelah 3 penghapusan = 27");
    check(list.find("K04-001") == nullptr && list.find("K04-015") == nullptr &&
          list.find("K04-030") == nullptr, "node yang dihapus tidak ditemukan");
    list.clear();
    check(list.count() == 0, "clear list CSV berhasil");
}

void testCsvBadRows() {
    CandidateList list;
    std::ostringstream log;
    LoadSummary summary = loadCsvIntoList("tests/fixtures/loader_bad_rows.csv", list, log);
    std::string logText = log.str();
    check(summary.fileOpened && summary.headerValid, "fixture CSV terbuka dan header valid");
    check(summary.loaded == 4, "fixture memuat 4 record valid-parse");
    check(summary.errors == 5, "fixture melaporkan 5 baris error");
    check(summary.validCount == 1, "fixture: 1 VALID");
    check(summary.incompleteCount == 2, "fixture: 2 DATA_INCOMPLETE");
    check(summary.invalidCount == 1, "fixture: 1 INVALID");
    check(logText.find("Baris 3") != std::string::npos, "log error menyebut baris 3");
    check(logText.find("Baris 4") != std::string::npos, "log error menyebut baris 4");
    check(logText.find("Baris 5") != std::string::npos, "log error menyebut baris 5");
    check(logText.find("Baris 6") != std::string::npos, "log error menyebut baris 6");
    check(logText.find("Baris 10") != std::string::npos, "log error menyebut baris 10");
    check(list.find("K04-903") == nullptr, "baris parse gagal tidak masuk sebagai record parsial");
    check(list.find("K04-901") != nullptr && list.find("K04-901")->data.kode == "K04-901",
          "K04-901 masuk sekali (duplikat baris 5 ditolak)");
    check(list.find("K04-904") != nullptr &&
          list.find("K04-904")->data.status == RecordStatus::DATA_INCOMPLETE,
          "record dengan volume NA berstatus DATA_INCOMPLETE");
    check(list.find("K04-905") != nullptr &&
          list.find("K04-905")->data.status == RecordStatus::INVALID,
          "record kualitas 150 berstatus INVALID");
    check(list.find("K04-906") != nullptr &&
          list.find("K04-906")->data.status == RecordStatus::DATA_INCOMPLETE,
          "record tanpa wilayah berstatus DATA_INCOMPLETE");

    CandidateList missing;
    std::ostringstream missingLog;
    LoadSummary missingSummary =
        loadCsvIntoList("tests/fixtures/tidak_ada.csv", missing, missingLog);
    check(!missingSummary.fileOpened && missing.count() == 0,
          "file tidak ada: gagal dibuka dan list tetap kosong");
}

} // namespace

int main() {
    testEmptyList();
    testOneNode();
    testManyNodesAndDeletePositions();
    testCsvLoading();
    testCsvBadRows();

    std::cout << "\nRingkasan test: PASS=" << gPassed << " FAIL=" << gFailed << '\n';
    return gFailed == 0 ? 0 : 1;
}
