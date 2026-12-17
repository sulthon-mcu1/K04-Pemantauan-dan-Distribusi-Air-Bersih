#pragma once

#include <iosfwd>
#include <string>

#include "data_loader.hpp"
#include "linked_list.hpp"

struct SaveSummary {
    bool saved = false;
    int written = 0;
};

SaveSummary saveListToCsv(const std::string& path, const CandidateList& list, std::string& error);
LoadSummary loadListReplacing(const std::string& path, CandidateList& list, std::ostream& log);
