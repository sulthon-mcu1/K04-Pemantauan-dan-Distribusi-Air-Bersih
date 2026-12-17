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
        out << c.kode << ',' << c.wilayah << ',' << c.skenario << ','
            << formatNumber(c.volume) << ',' << formatNumber(c.kualitas) << ','
            << formatNumber(c.kontinuitas) << ',' << formatNumber(c.kebutuhan) << ','
            << formatNumber(computeDefisit(c.kebutuhan, c.volume)) << ','
            << formatNumber(c.jarak) << ',' << statusToString(c.status)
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
        if (summary.fileOpened && summary.loaded == 0) {
            log << "Muat dibatalkan; tidak ada record yang dimuat.\n";
        }
        return summary;
    }
    swapLists(list, fresh);
    return summary;
}
