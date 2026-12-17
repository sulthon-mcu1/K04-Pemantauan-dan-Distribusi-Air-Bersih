#include "report.hpp"

#include <cmath>
#include <iomanip>
#include <vector>

#include "models.hpp"
#include "ranking_flow.hpp"
#include "validation.hpp"

void writeCandidate(std::ostream& out, const Candidate& c) {
    out << std::fixed << std::setprecision(2)
        << c.kode << " | " << c.wilayah << " | " << c.skenario
        << " | status=" << statusToString(c.status)
        << " | volume=" << c.volume << " | kualitas=" << c.kualitas
        << " | kontinuitas=" << c.kontinuitas
        << " | kebutuhan=" << c.kebutuhan << " | defisit=" << c.defisit
        << " | jarak=" << c.jarak << '\n';
    if (c.status == RecordStatus::VALID) {
        out << "  skorVolume=" << c.skorVolume
            << " | skorKualitas=" << c.skorKualitas
            << " | skorKontinuitas=" << c.skorKontinuitas
            << " | M1=" << c.m1 << '\n'
            << "  skorKebutuhan=" << c.skorKebutuhan
            << " | skorDefisit=" << c.skorDefisit
            << " | skorJarak=" << c.skorJarak
            << " | M2=" << c.m2 << " | S=" << c.s << '\n';
        return;
    }
    out << "  skor M1/M2/S tidak dihitung (status " << statusToString(c.status) << ")\n";
    if (!c.alasanStatus.empty()) {
        out << "  alasan: " << c.alasanStatus << '\n';
    }
}

void writeExcludedRecords(std::ostream& out, const CandidateList& list) {
    int excluded = 0;
    Node* current = list.head;
    while (current != nullptr) {
        if (current->data.status != RecordStatus::VALID) {
            ++excluded;
        }
        current = current->next;
    }
    if (excluded == 0) {
        out << "Tidak ada record dikeluarkan; seluruh record berstatus VALID.\n";
        return;
    }
    out << "Tidak masuk ranking (" << excluded << " record):\n";
    current = list.head;
    while (current != nullptr) {
        const Candidate& c = current->data;
        if (c.status != RecordStatus::VALID) {
            out << "- " << c.kode << " | " << statusToString(c.status);
            if (!c.alasanStatus.empty()) {
                out << " | alasan: " << c.alasanStatus;
            } else {
                out << " | alasan: tidak tersedia";
            }
            out << '\n';
        }
        current = current->next;
    }
}

void writeScoreSummary(std::ostream& out, const CandidateList& list) {
    out << std::fixed << std::setprecision(2);
    int valid = 0;
    int scored = 0;
    Node* current = list.head;
    while (current != nullptr) {
        const Candidate& c = current->data;
        if (c.status == RecordStatus::VALID) {
            ++valid;
            if (std::isfinite(c.m1) && std::isfinite(c.m2) && std::isfinite(c.s)) {
                ++scored;
            }
        }
        current = current->next;
    }
    out << "Skor tersimpan: " << scored << " dari " << valid
        << " record VALID memiliki M1/M2/S.\n";
    if (scored == 0) {
        writeExcludedRecords(out, list);
        return;
    }
    out << "Contoh skor akhir (maksimal 5 record VALID):\n";
    current = list.head;
    int shown = 0;
    while (current != nullptr && shown < 5) {
        const Candidate& c = current->data;
        if (c.status == RecordStatus::VALID) {
            out << ++shown << ". " << c.kode << " | M1=" << c.m1
                << " | M2=" << c.m2 << " | S=" << c.s << '\n';
        }
        current = current->next;
    }
    writeExcludedRecords(out, list);
}

void writeRankingReport(std::ostream& out, TraceLog& trace, const CandidateList& list,
                        SortKey key, const std::string& label) {
    std::vector<Candidate> records = showRanking(trace, list, key);
    out << label << " — " << records.size() << " record VALID\n";
    if (records.empty()) {
        out << "Tidak ada record VALID.\n";
    } else {
        for (std::size_t i = 0; i < records.size(); ++i) {
            out << (i + 1) << ". ";
            writeCandidate(out, records[i]);
        }
    }
    writeExcludedRecords(out, list);
}
