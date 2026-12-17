#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "algorithms.hpp"
#include "data_loader.hpp"
#include "m1.hpp"
#include "m2.hpp"
#include "validation.hpp"

namespace {

struct ExpectedVector {
    const char* kode;
    double m1;
    double m2;
    double s;
};

constexpr double TOLERANCE = 1e-6;

int check(bool condition) {
    return condition ? 0 : 1;
}

bool near(double actual, double expected) {
    return std::fabs(actual - expected) <= TOLERANCE;
}

}

int main() {
    CandidateList list;
    std::ostringstream log;
    LoadSummary summary = loadCsvIntoList("data/dataset_synthetic.csv", list, log);
    if (!summary.fileOpened || summary.errors != 0 || summary.loaded != 30) {
        std::cout << "LOAD_FAIL opened=" << summary.fileOpened
                  << " errors=" << summary.errors
                  << " loaded=" << summary.loaded << '\n';
        return 1;
    }

    std::vector<Candidate> records = collectValidRecords(list);
    if (records.size() != 30) {
        std::cout << "VALID_COUNT_FAIL=" << records.size() << '\n';
        return 1;
    }

    std::string error;
    if (!calculateM1(records, error) || !calculateM2(records, error)) {
        std::cout << "CALC_FAIL=" << error << '\n';
        return 1;
    }

    const ExpectedVector expected[] = {
        {"K04-001", 41.771648, 44.853634, 43.312641},
        {"K04-015", 14.277963, 86.234259, 50.256111},
        {"K04-022", 91.898827, 34.188341, 63.043584},
        {"K04-029", 61.381456, 37.129390, 49.255423},
        {"K04-030", 61.381456, 37.129390, 49.255423}
    };

    int failures = 0;
    std::cout << std::fixed << std::setprecision(6);
    for (const ExpectedVector& item : expected) {
        const Candidate* found = nullptr;
        for (const Candidate& record : records) {
            if (record.kode == item.kode) {
                found = &record;
                break;
            }
        }
        if (found == nullptr) {
            std::cout << "VEC " << item.kode << " NOT_FOUND\n";
            ++failures;
            continue;
        }
        std::cout << "VEC " << item.kode
                  << " M1=" << found->m1
                  << " M2=" << found->m2
                  << " S=" << found->s << '\n';
        failures += check(near(found->m1, item.m1) && near(found->m2, item.m2) &&
                          near(found->s, item.s));
    }

    std::vector<Candidate> ranked = records;
    selectionSort(ranked, SortKey::SKOR_AKHIR);
    const char* expectedRank[] = {"K04-023", "K04-014", "K04-022", "K04-004", "K04-020"};
    for (std::size_t i = 0; i < 5; ++i) {
        std::cout << "RANK " << (i + 1) << " " << ranked[i].kode
                  << " S=" << ranked[i].s << '\n';
        failures += check(ranked[i].kode == expectedRank[i]);
    }

    Candidate bad;
    bad.kode = "K04-901";
    bad.wilayah = "Wilayah Fiktif 901";
    bad.skenario = "Perkotaan Fiktif";
    bad.volume = 0.0;
    bad.kualitas = 150.0;
    bad.kontinuitas = 0.0;
    bad.kebutuhan = 0.0;
    bad.jarak = 0.0;
    std::string reason;
    RecordStatus badStatus = validateCandidate(bad, reason);
    std::cout << "INVALID_CASE " << statusToString(badStatus) << '\n';
    failures += check(badStatus == RecordStatus::INVALID &&
                      reason.find("kualitas") != std::string::npos);

    Candidate incomplete;
    incomplete.kode = "K04-902";
    incomplete.wilayah = "Wilayah Fiktif 902";
    incomplete.skenario = "Perkotaan Fiktif";
    incomplete.volume = std::numeric_limits<double>::quiet_NaN();
    incomplete.kualitas = 80.0;
    incomplete.kontinuitas = 10.0;
    incomplete.kebutuhan = 100.0;
    incomplete.jarak = 1.0;
    reason.clear();
    RecordStatus incompleteStatus = validateCandidate(incomplete, reason);
    std::cout << "INCOMPLETE_CASE " << statusToString(incompleteStatus) << '\n';
    failures += check(incompleteStatus == RecordStatus::DATA_INCOMPLETE &&
                      reason.find("volume") != std::string::npos);

    std::cout << "OVERALL " << (failures == 0 ? "PASS" : "FAIL") << '\n';
    return failures == 0 ? 0 : 1;
}
