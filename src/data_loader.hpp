#pragma once

#include <iosfwd>
#include <string>

#include "linked_list.hpp"

struct LoadSummary {
    bool fileOpened = false;
    bool headerValid = false;
    int dataLinesRead = 0;
    int loaded = 0;
    int errors = 0;
    int validCount = 0;
    int incompleteCount = 0;
    int invalidCount = 0;
};

LoadSummary loadCsvIntoList(const std::string& path, CandidateList& list, std::ostream& log);
