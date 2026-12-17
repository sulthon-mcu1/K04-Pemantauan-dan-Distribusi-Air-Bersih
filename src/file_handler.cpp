#include "file_handler.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>

#include "m2.hpp"
#include "validation.hpp"

namespace {

const char* HEADER =
    "kode,wilayah_fiktif,skenario_fiktif,"
    "volume_air_tersedia_liter_per_hari,indeks_kualitas_air_simulasi,"
    "kontinuitas_pasokan_jam_per_hari,kebutuhan_air_penerima_liter_per_hari,"
    "defisit_kebutuhan_liter_per_hari,jarak_distribusi_km,status,data_origin,seed";

std::string formatNumber(double value) {
    if (std::isnan(value) || !std::isfinite(value)) {
        return "NA";
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << round2(value);
    return out.str();
}

std::string escapeCsv(const std::string& value) {
    bool needsQuotes = false;
    for (std::size_t i = 0; i < value.size(); ++i) {
        const char ch = value[i];
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') {
            needsQuotes = true;
            break;
        }
    }
    if (!needsQuotes) {
        return value;
    }
    std::string out;
    out.push_back('"');
    for (std::size_t i = 0; i < value.size(); ++i) {
        const char ch = value[i];
        if (ch == '"') {
            out.push_back('"');
        }
        out.push_back(ch);
    }
    out.push_back('"');
    return out;
}

void swapLists(CandidateList& a, CandidateList& b) {
    Node* head = a.head;
    Node* tail = a.tail;
    int count = a.nodeCount;
    a.head = b.head;
    a.tail = b.tail;
    a.nodeCount = b.nodeCount;
    b.head = head;
    b.tail = tail;
    b.nodeCount = count;
}

}

SaveSummary saveListToCsv(const std::string& path, const CandidateList& list, std::string& error) {
    SaveSummary summary;
    error.clear();
    if (list.empty()) {
        error = "list kosong; tidak ada dataset untuk disimpan";
        return summary;
    }

    std::ofstream out(path.c_str());
    if (!out.is_open()) {
        error = "gagal membuka file untuk ditulis: " + path;
        return summary;
    }

    out << HEADER << '\n';
    Node* current = list.head;
    while (current != nullptr) {
        const Candidate& c = current->data;
        out << escapeCsv(c.kode) << ',' << escapeCsv(c.wilayah) << ',' << escapeCsv(c.skenario) << ','
            << formatNumber(c.volume) << ',' << formatNumber(c.kualitas) << ','
            << formatNumber(c.kontinuitas) << ',' << formatNumber(c.kebutuhan) << ','
            << formatNumber(computeDefisit(c.kebutuhan, c.volume)) << ','
            << formatNumber(c.jarak) << ',' << escapeCsv(statusToString(c.status))
            << ",SYNTHETIC,42\n";
        ++summary.written;
        current = current->next;
    }

    if (!out) {
        error = "gagal menulis seluruh record ke: " + path;
        return summary;
    }
    summary.saved = true;
    return summary;
}

LoadSummary loadListReplacing(const std::string& path, CandidateList& list, std::ostream& log) {
    CandidateList fresh;
    LoadSummary summary = loadCsvIntoList(path, fresh, log);
    if (!summary.fileOpened || !summary.headerValid || summary.loaded == 0) {
        if (summary.fileOpened && summary.headerValid && summary.loaded == 0 && summary.errors == 0) {
            log << "Muat dibatalkan; file tidak memiliki record data.\n";
        } else if (summary.fileOpened && summary.loaded == 0) {
            log << "Muat dibatalkan; tidak ada record yang dimuat.\n";
        }
        log << "Dataset aktif tidak diganti.\n";
        return summary;
    }
    if (summary.errors > 0) {
        log << "Muat dibatalkan; ditemukan " << summary.errors
            << " baris/record bermasalah. Perbaiki file sebelum mengganti dataset aktif.\n";
        log << "Dataset aktif tidak diganti (transaksional: semua record harus valid untuk dimuat).\n";
        return summary;
    }
    swapLists(list, fresh);
    return summary;
}
