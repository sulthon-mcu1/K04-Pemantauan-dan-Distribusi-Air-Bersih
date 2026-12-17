#include "validation.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

bool isMissingNumber(double value) {
    return std::isnan(value);
}

double round2(double value) {
    return std::round(value * 100.0) / 100.0;
}

bool isValidSkenario(const std::string& skenario) {
    const std::string known[3] = {
        "Perkotaan Fiktif",
        "Pinggiran Fiktif",
        "Perdesaan Fiktif"
    };
    for (int i = 0; i < 3; ++i) {
        if (skenario == known[i]) {
            return true;
        }
    }
    return false;
}

RecordStatus validateCandidate(Candidate& candidate, std::string& reason) {
    reason.clear();

    std::string missing;
    auto appendMissing = [&missing](const std::string& name) {
        if (!missing.empty()) {
            missing += ", ";
        }
        missing += name;
    };

    if (candidate.kode.empty()) appendMissing("kode");
    if (candidate.wilayah.empty()) appendMissing("wilayah");
    if (candidate.skenario.empty()) appendMissing("skenario");
    if (isMissingNumber(candidate.volume)) appendMissing("volume_air_tersedia");
    if (isMissingNumber(candidate.kualitas)) appendMissing("indeks_kualitas_air_simulasi");
    if (isMissingNumber(candidate.kontinuitas)) appendMissing("kontinuitas_pasokan");
    if (isMissingNumber(candidate.kebutuhan)) appendMissing("kebutuhan_air_penerima");
    if (isMissingNumber(candidate.jarak)) appendMissing("jarak_distribusi");

    if (!isMissingNumber(candidate.volume) && !isMissingNumber(candidate.kebutuhan)) {
        candidate.defisit = round2(std::max(0.0, candidate.kebutuhan - candidate.volume));
    } else {
        candidate.defisit = std::numeric_limits<double>::quiet_NaN();
    }

    if (!missing.empty()) {
        candidate.status = RecordStatus::DATA_INCOMPLETE;
        candidate.alasanStatus = "field tidak diketahui/kosong: " + missing;
        reason = candidate.alasanStatus;
        return candidate.status;
    }

    std::string invalid;
    auto appendInvalid = [&invalid](const std::string& message) {
        if (!invalid.empty()) {
            invalid += "; ";
        }
        invalid += message;
    };

    if (!isValidSkenario(candidate.skenario)) {
        appendInvalid("skenario tidak dikenal");
    }

    if (!std::isfinite(candidate.volume) ||
        candidate.volume < VOLUME_MIN || candidate.volume > VOLUME_MAX) {
        appendInvalid("volume di luar rentang valid");
    }
    if (!std::isfinite(candidate.kualitas) ||
        candidate.kualitas < KUALITAS_MIN || candidate.kualitas > KUALITAS_MAX) {
        appendInvalid("indeks kualitas di luar rentang valid");
    }
    if (!std::isfinite(candidate.kontinuitas) ||
        candidate.kontinuitas < KONTINUITAS_MIN || candidate.kontinuitas > KONTINUITAS_MAX) {
        appendInvalid("kontinuitas di luar rentang valid");
    }
    if (!std::isfinite(candidate.kebutuhan) ||
        candidate.kebutuhan < KEBUTUHAN_MIN || candidate.kebutuhan > KEBUTUHAN_MAX) {
        appendInvalid("kebutuhan di luar rentang valid");
    }
    if (!std::isfinite(candidate.jarak) ||
        candidate.jarak < JARAK_MIN || candidate.jarak > JARAK_MAX) {
        appendInvalid("jarak di luar rentang valid");
    }
    if (!std::isfinite(candidate.defisit) || candidate.defisit < 0.0) {
        appendInvalid("defisit tidak valid");
    }

    if (!invalid.empty()) {
        candidate.status = RecordStatus::INVALID;
        candidate.alasanStatus = invalid;
        reason = candidate.alasanStatus;
        return candidate.status;
    }

    candidate.status = RecordStatus::VALID;
    candidate.alasanStatus.clear();
    reason.clear();
    return candidate.status;
}
