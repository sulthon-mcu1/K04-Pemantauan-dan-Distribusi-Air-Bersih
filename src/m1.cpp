#include "m1.hpp"

#include <cmath>
#include <string>

#include "validation.hpp"

namespace {

const double EPS = 1e-12;

void updateBound(IndicatorBounds& bound, double value) {
    if (value < bound.min) {
        bound.min = value;
    }
    if (value > bound.max) {
        bound.max = value;
    }
}

}

double scoreVolume(double value, double min, double max) {
    return normalizeMinMax(value, min, max, ScoreDirection::BENEFIT);
}

double scoreKualitas(double value, double min, double max) {
    return normalizeMinMax(value, min, max, ScoreDirection::BENEFIT);
}

double scoreKontinuitas(double value, double min, double max) {
    return normalizeMinMax(value, min, max, ScoreDirection::BENEFIT);
}

double aggregateM1(double skorVolume, double skorKualitas, double skorKontinuitas) {
    return M1_WEIGHT_VOLUME * skorVolume +
           M1_WEIGHT_KUALITAS * skorKualitas +
           M1_WEIGHT_KONTINUITAS * skorKontinuitas;
}

bool computeM1BoundsBySkenario(const std::vector<Candidate>& records,
                               M1BoundsBySkenario& bounds,
                               std::string& error) {
    bounds.clear();
    error.clear();

    bool hasValid = false;
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Candidate& record = records[i];
        if (record.status != RecordStatus::VALID) {
            continue;
        }
        hasValid = true;
        if (!isValidSkenario(record.skenario)) {
            error = "skenario tidak dikenal: " + record.skenario;
            return false;
        }

        M1BoundsBySkenario::iterator it = bounds.find(record.skenario);
        if (it == bounds.end()) {
            M1Bounds fresh;
            fresh.volume.min = record.volume;
            fresh.volume.max = record.volume;
            fresh.kualitas.min = record.kualitas;
            fresh.kualitas.max = record.kualitas;
            fresh.kontinuitas.min = record.kontinuitas;
            fresh.kontinuitas.max = record.kontinuitas;
            bounds.insert(std::make_pair(record.skenario, fresh));
        } else {
            updateBound(it->second.volume, record.volume);
            updateBound(it->second.kualitas, record.kualitas);
            updateBound(it->second.kontinuitas, record.kontinuitas);
        }
    }

    if (!hasValid) {
        error = "tidak ada record VALID untuk normalisasi M1";
        return false;
    }

    for (M1BoundsBySkenario::iterator it = bounds.begin(); it != bounds.end(); ++it) {
        it->second.volume.constant =
            std::fabs(it->second.volume.max - it->second.volume.min) <= EPS;
        it->second.kualitas.constant =
            std::fabs(it->second.kualitas.max - it->second.kualitas.min) <= EPS;
        it->second.kontinuitas.constant =
            std::fabs(it->second.kontinuitas.max - it->second.kontinuitas.min) <= EPS;
    }
    return true;
}

bool calculateM1(std::vector<Candidate>& records, std::string& error) {
    M1BoundsBySkenario bounds;
    if (!computeM1BoundsBySkenario(records, bounds, error)) {
        return false;
    }

    for (std::size_t i = 0; i < records.size(); ++i) {
        Candidate& record = records[i];
        if (record.status != RecordStatus::VALID) {
            continue;
        }
        M1BoundsBySkenario::iterator it = bounds.find(record.skenario);
        if (it == bounds.end()) {
            error = "bounds M1 tidak ditemukan untuk skenario: " + record.skenario;
            return false;
        }
        const M1Bounds& group = it->second;
        record.skorVolume = scoreVolume(record.volume, group.volume.min, group.volume.max);
        record.skorKualitas =
            scoreKualitas(record.kualitas, group.kualitas.min, group.kualitas.max);
        record.skorKontinuitas =
            scoreKontinuitas(record.kontinuitas, group.kontinuitas.min, group.kontinuitas.max);
        record.m1 = aggregateM1(record.skorVolume, record.skorKualitas,
                                record.skorKontinuitas);
    }
    return true;
}
