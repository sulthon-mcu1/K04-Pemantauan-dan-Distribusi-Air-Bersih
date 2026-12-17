#include "scoring.hpp"

#include <cmath>

namespace {

const double EPS = 1e-12;

}

double normalizeMinMax(double value, double min, double max, ScoreDirection direction) {
    if (std::fabs(max - min) <= EPS) {
        return 50.0;
    }
    if (direction == ScoreDirection::COST) {
        return 100.0 * (max - value) / (max - min);
    }
    return 100.0 * (value - min) / (max - min);
}
