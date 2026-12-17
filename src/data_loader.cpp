#include "data_loader.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <vector>

#include "validation.hpp"

namespace {

const char* EXPECTED_HEADER =
    "kode,wilayah_fiktif,skenario_fiktif,"
    "volume_air_tersedia_liter_per_hari,indeks_kualitas_air_simulasi,"
    "kontinuitas_pasokan_jam_per_hari,kebutuhan_air_penerima_liter_per_hari,"
    "defisit_kebutuhan_liter_per_hari,jarak_distribusi_km,status,data_origin,seed";

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() &&
           (text[begin] == ' ' || text[begin] == '\t' || text[begin] == '\r' || text[begin] == '\n')) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin &&
           (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r' || text[end - 1] == '\n')) {
        --end;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current.push_back(ch);
            }
        } else if (ch == ',') {
            fields.push_back(current);
            current.clear();
        } else if (ch == '"') {
            inQuotes = true;
        } else {
            current.push_back(ch);
        }
    }
    fields.push_back(current);
    return fields;
}

bool parseNumberOrMissing(const std::string& raw, double& out) {
    std::string token = trim(raw);
    if (token.empty() || token == "NA" || token == "UNKNOWN") {
        out = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    errno = 0;
    char* end = nullptr;
    double value = std::strtod(token.c_str(), &end);
    if (end == token.c_str() || *end != '\0' || errno == ERANGE || !std::isfinite(value)) {
        return false;
    }
    out = value;
    return true;
}

bool parseIntegerToken(const std::string& raw) {
    std::string token = trim(raw);
    if (token.empty()) {
        return false;
    }
    errno = 0;
    char* end = nullptr;
    long value = std::strtol(token.c_str(), &end, 10);
    if (end == token.c_str() || *end != '\0' || errno == ERANGE) {
        return false;
    }
    (void)value;
    return true;
}

bool isKnownStatusText(const std::string& raw) {
    std::string token = trim(raw);
    return token == "VALID" || token == "DATA_INCOMPLETE" || token == "INVALID";
}

void stripCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

} // namespace

LoadSummary loadCsvIntoList(const std::string& path, CandidateList& list, std::ostream& log) {
    LoadSummary summary;
    list.clear();

    std::ifstream input(path.c_str());
    if (!input.is_open()) {
        log << "Baris 0: gagal membuka file " << path << "\n";
        return summary;
    }
    summary.fileOpened = true;

    std::string line;
    if (!std::getline(input, line)) {
        log << "Baris 1: file kosong; header tidak ditemukan\n";
        summary.errors = 1;
        return summary;
    }
    stripCarriageReturn(line);
    if (line != EXPECTED_HEADER) {
        log << "Baris 1: header tidak sesuai; tidak ada record dimuat\n";
        summary.errors = 1;
        return summary;
    }
    summary.headerValid = true;

    int lineNumber = 1;
    while (std::getline(input, line)) {
        ++lineNumber;
        stripCarriageReturn(line);
        summary.dataLinesRead++;

        if (trim(line).empty()) {
            log << "Baris " << lineNumber << ": baris kosong; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }

        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() != 12) {
            log << "Baris " << lineNumber << ": jumlah kolom " << fields.size()
                << " (harus 12); record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }

        Candidate candidate;
        candidate.kode = trim(fields[0]);
        candidate.wilayah = trim(fields[1]);
        candidate.skenario = trim(fields[2]);
        if (candidate.kode.empty()) {
            log << "Baris " << lineNumber << ": kode kosong; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }

        double volume = 0.0;
        double kualitas = 0.0;
        double kontinuitas = 0.0;
        double kebutuhan = 0.0;
        double defisit = 0.0;
        double jarak = 0.0;
        bool numericOk =
            parseNumberOrMissing(fields[3], volume) &&
            parseNumberOrMissing(fields[4], kualitas) &&
            parseNumberOrMissing(fields[5], kontinuitas) &&
            parseNumberOrMissing(fields[6], kebutuhan) &&
            parseNumberOrMissing(fields[7], defisit) &&
            parseNumberOrMissing(fields[8], jarak);
        if (!numericOk) {
            log << "Baris " << lineNumber
                << ": nilai numerik tidak dapat diparse; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }
        if (!isKnownStatusText(fields[9])) {
            log << "Baris " << lineNumber
                << ": status tidak dikenal; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }
        if (trim(fields[10]) != "SYNTHETIC") {
            log << "Baris " << lineNumber
                << ": data_origin bukan SYNTHETIC; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }
        if (!parseIntegerToken(fields[11])) {
            log << "Baris " << lineNumber << ": seed tidak valid; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }

        candidate.volume = volume;
        candidate.kualitas = kualitas;
        candidate.kontinuitas = kontinuitas;
        candidate.kebutuhan = kebutuhan;
        candidate.defisit = defisit;
        candidate.jarak = jarak;

        if (list.contains(candidate.kode)) {
            log << "Baris " << lineNumber << ": kode duplikat " << candidate.kode
                << "; record tidak dimasukkan\n";
            ++summary.errors;
            continue;
        }

        std::string reason;
        validateCandidate(candidate, reason);
        if (!list.insertBack(candidate)) {
            log << "Baris " << lineNumber << ": gagal menambahkan record\n";
            ++summary.errors;
            continue;
        }

        ++summary.loaded;
        if (candidate.status == RecordStatus::VALID) {
            ++summary.validCount;
        } else if (candidate.status == RecordStatus::DATA_INCOMPLETE) {
            ++summary.incompleteCount;
        } else {
            ++summary.invalidCount;
        }
    }

    return summary;
}
