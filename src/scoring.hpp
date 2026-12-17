#pragma once

enum class ScoreDirection {
    BENEFIT,
    COST,
    URGENCY
};

struct IndicatorBounds {
    double min = 0.0;
    double max = 0.0;
    bool constant = false;
};

double normalizeMinMax(double value, double min, double max, ScoreDirection direction);
