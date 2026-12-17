#include <iostream>
#include <sstream>
#include <string>

#include "action_stack.hpp"
#include "algorithms.hpp"
#include "call_trace.hpp"
#include "console_input.hpp"
#include "data_loader.hpp"
#include "file_handler.hpp"
#include "linked_list.hpp"
#include "models.hpp"
#include "ranking_flow.hpp"
#include "report.hpp"
#include "validation.hpp"

namespace {

void printMenu() {
    std::cout << "\n=== Aplikasi K04 — Integrasi Pemantauan dan Distribusi Air Bersih ===\n"
              << "1. Tampilkan semua record (traversal)\n"
              << "2. Cari record berdasarkan kode (Linear Search)\n"
              << "3. Tambah record\n"
              << "4. Ubah record\n"
              << "5. Hapus record berdasarkan kode\n"
              << "6. Tampilkan jumlah dan ringkasan status\n"
              << "7. Hitung skor M1/M2/S untuk record VALID\n"
              << "8. Ranking akhir S menurun (Selection Sort manual)\n"
              << "9. Urutkan menurut kode (Selection Sort manual)\n"
              << "10. Urutkan menurut volume (Selection Sort manual)\n"
              << "11. Urutkan menurut M1 (Selection Sort manual)\n"
              << "12. Cari record berdasarkan wilayah (Linear Search)\n"
              << "13. Riwayat aksi (Stack LIFO manual)\n"
              << "14. Simpan dataset ke data/air_bersih_k04.csv\n"
              << "15. Muat dataset dari data/air_bersih_k04.csv\n"
              << "16. Tampilkan jejak pemanggilan fungsi\n"
              << "0. Keluar\n"
              << "Pilihan: ";
}

void recordAction(ActionStack& history, const std::string& label, const std::string& detail) {
    if (!history.push(label, detail)) {
        std::cout << "Riwayat penuh (" << ACTION_STACK_CAPACITY
                  << " entri); aksi tetap dijalankan.\n";
    }
}

InputResult readCandidateFields(Candidate& candidate, bool includeKode) {
    InputResult result = InputResult::OK;
    if (includeKode) {
        std::cout << "Kode: ";
        result = readToken(std::cin, candidate.kode);
        if (result != InputResult::OK) return result;
        if (isBlank(candidate.kode)) {
            std::cout << "Kode tidak boleh kosong.\n";
            return InputResult::INVALID;
        }
    }
    std::cout << "Wilayah fiktif: ";
    result = readLineValue(std::cin, candidate.wilayah);
    if (result != InputResult::OK) return result;
    if (isBlank(candidate.wilayah)) {
        std::cout << "Wilayah tidak boleh kosong.\n";
        return InputResult::INVALID;
    }
    std::cout << "Skenario fiktif (Perkotaan Fiktif/Pinggiran Fiktif/Perdesaan Fiktif): ";
    result = readLineValue(std::cin, candidate.skenario);
    if (result != InputResult::OK) return result;
    if (isBlank(candidate.skenario)) {
        std::cout << "Skenario tidak boleh kosong.\n";
        return InputResult::INVALID;
    }
    std::cout << "Volume air tersedia (liter/hari): ";
    result = readDoubleValue(std::cin, candidate.volume);
    if (result != InputResult::OK) return result;
    std::cout << "Indeks kualitas air simulasi (0-100): ";
    result = readDoubleValue(std::cin, candidate.kualitas);
    if (result != InputResult::OK) return result;
    std::cout << "Kontinuitas pasokan (jam/hari): ";
    result = readDoubleValue(std::cin, candidate.kontinuitas);
    if (result != InputResult::OK) return result;
    std::cout << "Kebutuhan air penerima (liter/hari): ";
    result = readDoubleValue(std::cin, candidate.kebutuhan);
    if (result != InputResult::OK) return result;
    std::cout << "Jarak distribusi (km): ";
    return readDoubleValue(std::cin, candidate.jarak);
}

void printCounts(const CandidateList& list) {
    int validCount = 0;
    int incompleteCount = 0;
    int invalidCount = 0;
    Node* current = list.head;
    while (current != nullptr) {
        if (current->data.status == RecordStatus::VALID) {
            ++validCount;
        } else if (current->data.status == RecordStatus::DATA_INCOMPLETE) {
            ++incompleteCount;
        } else {
            ++invalidCount;
        }
        current = current->next;
    }
    std::cout << "Jumlah node: " << list.count()
              << " | VALID=" << validCount
              << " | DATA_INCOMPLETE=" << incompleteCount
              << " | INVALID=" << invalidCount << '\n';
    writeExcludedRecords(std::cout, list);
}

}

int main() {
    CandidateList list;
    TraceLog trace;
    ActionStack history;
    trace.enter("mainMenu()");

    std::cout << "Memuat data/dataset_synthetic.csv ...\n";
    LoadSummary initial = loadCsvIntoList("data/dataset_synthetic.csv", list, std::cout);
    if (!initial.fileOpened) {
        std::cout << "Dataset gagal dimuat; program tetap berjalan dengan list kosong.\n";
    } else {
        std::cout << "Dimuat=" << initial.loaded
                  << " | errors=" << initial.errors
                  << " | VALID=" << initial.validCount
                  << " | DATA_INCOMPLETE=" << initial.incompleteCount
                  << " | INVALID=" << initial.invalidCount << '\n';
    }

    const std::string savePath = "data/air_bersih_k04.csv";
    int choice = -1;
    bool stop = false;
    while (!stop) {
        printMenu();
        InputResult choiceResult = readMenuChoice(std::cin, choice);
        if (choiceResult == InputResult::END) {
            stop = true;
            break;
        }
        if (choiceResult == InputResult::INVALID) {
            std::cout << "Pilihan tidak valid.\n";
            continue;
        }
        if (choice == 0) {
            break;
        }

        InputResult inputResult = InputResult::OK;
        if (choice == 1) {
            if (list.empty()) {
                std::cout << "List kosong.\n";
            } else {
                Node* current = list.head;
                while (current != nullptr) {
                    writeCandidate(std::cout, current->data);
                    current = current->next;
                }
            }
            recordAction(history, "tampil", "semua record");
        } else if (choice == 2) {
            std::string kode;
            std::cout << "Kode yang dicari: ";
            inputResult = readToken(std::cin, kode);
            if (inputResult == InputResult::OK) {
                if (isBlank(kode)) {
                    std::cout << "Kode tidak boleh kosong.\n";
                } else {
                    Node* found = linearSearchByKode(list, kode);
                    if (found == nullptr) {
                        std::cout << "Record dengan kode " << kode << " tidak ditemukan.\n";
                    } else {
                        writeCandidate(std::cout, found->data);
                    }
                }
                recordAction(history, "cari-kode", kode);
            }
        } else if (choice == 3) {
            Candidate candidate;
            inputResult = readCandidateFields(candidate, true);
            if (inputResult == InputResult::OK) {
                std::string reason;
                validateCandidate(candidate, reason);
                if (candidate.status != RecordStatus::VALID) {
                    std::cout << "Record ditolak (" << statusToString(candidate.status)
                              << "): " << reason << '\n';
                } else if (!list.insertBack(candidate)) {
                    std::cout << "Gagal menambah record (kode kosong/duplikat).\n";
                } else {
                    std::cout << "Record ditambahkan. Jumlah node: " << list.count() << '\n';
                    recordAction(history, "tambah", candidate.kode);
                }
            }
        } else if (choice == 4) {
            std::string kode;
            std::cout << "Kode yang diubah: ";
            inputResult = readToken(std::cin, kode);
            if (inputResult == InputResult::OK) {
                Node* target = list.find(kode);
                if (target == nullptr) {
                    std::cout << "Record dengan kode " << kode << " tidak ditemukan.\n";
                } else {
                    Candidate updated;
                    updated.kode = kode;
                    inputResult = readCandidateFields(updated, false);
                    if (inputResult == InputResult::OK) {
                        std::string reason;
                        validateCandidate(updated, reason);
                        if (updated.status != RecordStatus::VALID) {
                            std::cout << "Perubahan ditolak ("
                                      << statusToString(updated.status)
                                      << "): " << reason << '\n';
                        } else if (list.update(kode, updated)) {
                            std::cout << "Record diperbarui.\n";
                            recordAction(history, "ubah", kode);
                        } else {
                            std::cout << "Update gagal.\n";
                        }
                    }
                }
            }
        } else if (choice == 5) {
            std::string kode;
            std::cout << "Kode yang dihapus: ";
            inputResult = readToken(std::cin, kode);
            if (inputResult == InputResult::OK) {
                if (list.removeByKode(kode)) {
                    std::cout << "Record dihapus. Jumlah node: " << list.count() << '\n';
                    recordAction(history, "hapus", kode);
                } else {
                    std::cout << "Record tidak ditemukan.\n";
                }
            }
        } else if (choice == 6) {
            printCounts(list);
            recordAction(history, "ringkasan", "status record");
        } else if (choice == 7) {
            std::string error;
            if (calculateScoresInList(trace, list, error)) {
                std::cout << "Skor M1/M2/S berhasil dihitung dan disimpan.\n";
                writeScoreSummary(std::cout, list);
                recordAction(history, "hitung-skor", "M1/M2/S");
            } else {
                std::cout << "Skor tidak dihitung: " << error << '\n';
            }
        } else if (choice == 8) {
            writeRankingReport(std::cout, trace, list, SortKey::SKOR_AKHIR,
                               "Ranking akhir S menurun (Selection Sort manual)");
            recordAction(history, "ranking-S", "selection sort manual");
        } else if (choice == 9) {
            writeRankingReport(std::cout, trace, list, SortKey::KODE,
                               "Urutan kode menaik (Selection Sort manual)");
            recordAction(history, "urut", "kode menaik");
        } else if (choice == 10) {
            writeRankingReport(std::cout, trace, list, SortKey::VOLUME,
                               "Urutan volume menurun (Selection Sort manual)");
            recordAction(history, "urut", "volume menurun");
        } else if (choice == 11) {
            writeRankingReport(std::cout, trace, list, SortKey::M1,
                               "Urutan M1 menurun (Selection Sort manual)");
            recordAction(history, "urut", "M1 menurun");
        } else if (choice == 12) {
            std::string wilayah;
            std::cout << "Wilayah yang dicari: ";
            inputResult = readLineValue(std::cin, wilayah);
            if (inputResult == InputResult::OK) {
                if (isBlank(wilayah)) {
                    std::cout << "Wilayah tidak boleh kosong.\n";
                } else {
                    Node* found = linearSearchByWilayah(list, wilayah);
                    if (found == nullptr) {
                        std::cout << "Record dengan wilayah " << wilayah
                                  << " tidak ditemukan.\n";
                    } else {
                        writeCandidate(std::cout, found->data);
                    }
                }
                recordAction(history, "cari-wilayah", wilayah);
            }
        } else if (choice == 13) {
            history.print(std::cout);
        } else if (choice == 14) {
            std::string error;
            SaveSummary summary = saveListToCsv(savePath, list, error);
            if (summary.saved) {
                std::cout << "Simpan BERHASIL: " << savePath
                          << " | record=" << summary.written << '\n';
                recordAction(history, "simpan", savePath);
            } else {
                std::cout << "Simpan GAGAL: " << error << '\n';
            }
        } else if (choice == 15) {
            std::ostringstream log;
            LoadSummary summary = loadListReplacing(savePath, list, log);
            std::cout << log.str();
            if (summary.fileOpened && summary.headerValid && summary.loaded > 0 && summary.errors == 0) {
                std::cout << "Muat BERHASIL: " << savePath
                          << " | dimuat=" << summary.loaded
                          << " | VALID=" << summary.validCount
                          << " | errors=" << summary.errors << '\n';
                recordAction(history, "muat", savePath);
            } else {
                std::cout << "Muat GAGAL; dataset lama tetap dipertahankan.\n";
            }
        } else if (choice == 16) {
            trace.print(std::cout);
        } else {
            std::cout << "Pilihan di luar menu (1-16). Coba lagi.\n";
        }

        if (inputResult == InputResult::END) {
            stop = true;
        } else if (inputResult == InputResult::INVALID) {
            std::cout << "Input tidak valid; aksi dibatalkan.\n";
        }
    }

    trace.leave("mainMenu()");
    std::cout << "Keluar. Memori linked list dibersihkan oleh destructor.\n";
    return 0;
}
