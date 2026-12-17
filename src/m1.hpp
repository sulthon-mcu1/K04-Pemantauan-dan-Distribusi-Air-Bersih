#pragma once

#include <map>
#include <string>
#include <vector>

#include "models.hpp"
#include "scoring.hpp"

constexpr double M1_WEIGHT_VOLUME = 0.40;
constexpr double M1_WEIGHT_KUALITAS = 0.35;
constexpr double M1_WEIGHT_KONTINUITAS = 0.25;

struct M1Bounds {
    IndicatorBounds volume;
    IndicatorBounds kualitas;
    IndicatorBounds kontinuitas;
};

using M1BoundsBySkenario = std::map<std::string, M1Bounds>;

double scoreVolume(double value, double min, double max);
double scoreKualitas(double value, double min, double max);
double scoreKontinuitas(double value, double min, double max);
double aggregateM1(double skorVolume, double skorKualitas, double skorKontinuitas);
bool computeM1BoundsBySkenario(const std::vector<Candidate>& records,
                               M1BoundsBySkenario& bounds,
                               std::string& error);
bool calculateM1(std::vector<Candidate>& records, std::string& error);
