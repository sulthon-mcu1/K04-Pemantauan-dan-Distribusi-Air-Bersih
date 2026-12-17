#pragma once

#include <string>

#include "models.hpp"

constexpr double VOLUME_MIN = 0.0;
constexpr double VOLUME_MAX = 1000000.0;
constexpr double KUALITAS_MIN = 0.0;
constexpr double KUALITAS_MAX = 100.0;
constexpr double KONTINUITAS_MIN = 0.0;
constexpr double KONTINUITAS_MAX = 24.0;
constexpr double KEBUTUHAN_MIN = 0.0;
constexpr double KEBUTUHAN_MAX = 1000000.0;
constexpr double JARAK_MIN = 0.0;
constexpr double JARAK_MAX = 1000.0;

bool isMissingNumber(double value);
double round2(double value);
bool isValidSkenario(const std::string& skenario);

RecordStatus validateCandidate(Candidate& candidate, std::string& reason);
