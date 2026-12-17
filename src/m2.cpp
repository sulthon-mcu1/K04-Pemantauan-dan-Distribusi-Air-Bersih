#include "m2.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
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

bool hasValidInput(const Candidate& record, double& defisit, std::string& error) {
    if (record.status != RecordStatus::VALID) {
        return false;
    }
    if (isMissingNumber(record.kebutuhan) || isMissingNumber(record.volume) ||
        isMissingNumber(record.jarak)) {
        error = "indikator M2 kosong/tidak diketahui pada record " + record.kode;
        return false;
    }
    if (!std::isfinite(record.kebutuhan) || !std::isfinite(record.volume) ||
        !std::isfinite(record.jarak)) {
        error = "indikator M2 tidak finite pada record " + record.kode;
        return false;
    }
    if (record.kebutuhan < KEBUTUHAN_MIN || record.kebutuhan > KEBUTUHAN_MAX ||
        record.jarak < JARAK_MIN || record.jarak > JARAK_MAX) {
        error = "indikator M2 di luar rentang pada record " + record.kode;
        return false;
    }
    if (!isValidSkenario(record.skenario)) {
        error = "skenario tidak dikenal pada record " + record.kode;
        return false;
    }
    defisit = computeDefisit(record.kebutuhan, record.volume);
    if (!std::isfinite(defisit) || defisit < 0.0) {
        error = "defisit M2 tidak valid pada record " + record.kode;
        return false;
    }
    return true;
}

}

double computeDefisit(double kebutuhan, double volume) {
    if (isMissingNumber(kebutuhan) || isMissingNumber(volume)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return std::max(0.0, kebutuhan - volume);
}

double scoreKebutuhan(double value, double min, double max) {
    return normalizeMinMax(value, min, max, ScoreDirection::URGENCY);
}

double scoreDefisit(double value, double min, double max) {
    return normalizeMinMax(value, min, max, ScoreDirection::URGENCY);
}

double scoreJarak(double value, double min, double max) {
    return normalizeMinMax(value, min, max, ScoreDirection::COST);
}

double aggregateM2(double skorKebutuhan, double skorDefisit, double skorJarak) {
    return M2_WEIGHT_KEBUTUHAN * skorKebutuhan +
           M2_WEIGHT_DEFISIT * skorDefisit +
           M2_WEIGHT_JARAK * skorJarak;
}

double aggregateFinalScore(double m1, double m2) {
    return FINAL_WEIGHT_M1 * m1 + FINAL_WEIGHT_M2 * m2;
}

bool scoreUrgencyLevel(int level, double& score) {
    switch (level) {
        case 0: score = 0.0; return true;
        case 1: score = 25.0; return true;
        case 2: score = 50.0; return true;
        case 3: score = 75.0; return true;
        case 4: score = 100.0; return true;
        default:
            score = std::numeric_limits<double>::quiet_NaN();
            return false;
    }
}

bool scoreCostLevel(int level, double& score) {
    switch (level) {
        case 0: score = 100.0; return true;
        case 1: score = 75.0; return true;
        case 2: score = 50.0; return true;
        case 3: score = 25.0; return true;
        case 4: score = 0.0; return true;
        default:
            score = std::numeric_limits<double>::quiet_NaN();
            return false;
    }
}

bool computeM2BoundsBySkenario(const std::vector<Candidate>& records,
                               M2BoundsBySkenario& bounds,
                               std::string& error) {
    bounds.clear();
    error.clear();

    bool hasValid = false;
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Candidate& record = records[i];
        double defisit = 0.0;
        if (!hasValidInput(record, defisit, error)) {
            if (record.status == RecordStatus::VALID && !error.empty()) {
                return false;
            }
            continue;
        }
        hasValid = true;

        M2BoundsBySkenario::iterator it = bounds.find(record.skenario);
        if (it == bounds.end()) {
            M2Bounds fresh;
            fresh.kebutuhan.min = record.kebutuhan;
            fresh.kebutuhan.max = record.kebutuhan;
            fresh.defisit.min = defisit;
            fresh.defisit.max = defisit;
            fresh.jarak.min = record.jarak;
            fresh.jarak.max = record.jarak;
            bounds.insert(std::make_pair(record.skenario, fresh));
        } else {
            updateBound(it->second.kebutuhan, record.kebutuhan);
            updateBound(it->second.defisit, defisit);
            updateBound(it->second.jarak, record.jarak);
        }
    }

    if (!hasValid) {
        error = "tidak ada record VALID untuk normalisasi M2";
        return false;
    }

    for (M2BoundsBySkenario::iterator it = bounds.begin(); it != bounds.end(); ++it) {
        it->second.kebutuhan.constant =
            std::fabs(it->second.kebutuhan.max - it->second.kebutuhan.min) <= EPS;
        it->second.defisit.constant =
            std::fabs(it->second.defisit.max - it->second.defisit.min) <= EPS;
        it->second.jarak.constant =
            std::fabs(it->second.jarak.max - it->second.jarak.min) <= EPS;
    }
    return true;
}

bool calculateM2(std::vector<Candidate>& records, std::string& error) {
    M2BoundsBySkenario bounds;
    if (!computeM2BoundsBySkenario(records, bounds, error)) {
        return false;
    }

    for (std::size_t i = 0; i < records.size(); ++i) {
        Candidate& record = records[i];
        double defisit = 0.0;
        if (!hasValidInput(record, defisit, error)) {
            continue;
        }
        M2BoundsBySkenario::iterator it = bounds.find(record.skenario);
        if (it == bounds.end()) {
            error = "bounds M2 tidak ditemukan untuk skenario: " + record.skenario;
            return false;
        }
        if (!std::isfinite(record.m1) || record.m1 < 0.0 || record.m1 > 100.0) {
            error = "M1 belum valid pada record " + record.kode;
            return false;
        }
        const M2Bounds& group = it->second;
        record.skorKebutuhan =
            scoreKebutuhan(record.kebutuhan, group.kebutuhan.min, group.kebutuhan.max);
        record.skorDefisit = scoreDefisit(defisit, group.defisit.min, group.defisit.max);
        record.skorJarak = scoreJarak(record.jarak, group.jarak.min, group.jarak.max);
        record.m2 = aggregateM2(record.skorKebutuhan, record.skorDefisit,
                                record.skorJarak);
        record.s = aggregateFinalScore(record.m1, record.m2);
    }
    return true;
}
