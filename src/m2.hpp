#pragma once

#include <map>
#include <string>
#include <vector>

#include "models.hpp"
#include "scoring.hpp"

constexpr double M2_WEIGHT_KEBUTUHAN = 0.45;
constexpr double M2_WEIGHT_DEFISIT = 0.30;
constexpr double M2_WEIGHT_JARAK = 0.25;
constexpr double FINAL_WEIGHT_M1 = 0.50;
constexpr double FINAL_WEIGHT_M2 = 0.50;

struct M2Bounds {
    IndicatorBounds kebutuhan;
    IndicatorBounds defisit;
    IndicatorBounds jarak;
};

using M2BoundsBySkenario = std::map<std::string, M2Bounds>;

double computeDefisit(double kebutuhan, double volume);
double scoreKebutuhan(double value, double min, double max);
double scoreDefisit(double value, double min, double max);
double scoreJarak(double value, double min, double max);
double aggregateM2(double skorKebutuhan, double skorDefisit, double skorJarak);
double aggregateFinalScore(double m1, double m2);
bool scoreUrgencyLevel(int level, double& score);
bool scoreCostLevel(int level, double& score);
bool computeM2BoundsBySkenario(const std::vector<Candidate>& records,
                               M2BoundsBySkenario& bounds,
                               std::string& error);
bool calculateM2(std::vector<Candidate>& records, std::string& error);
