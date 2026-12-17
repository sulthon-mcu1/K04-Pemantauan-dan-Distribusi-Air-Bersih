#pragma once

#include <string>
#include <vector>

#include "algorithms.hpp"
#include "call_trace.hpp"
#include "linked_list.hpp"
#include "models.hpp"

std::vector<Candidate> showRanking(TraceLog& trace, const CandidateList& list, SortKey key);
std::vector<Candidate> buildRanking(TraceLog& trace, const CandidateList& list, SortKey key);
std::vector<Candidate> collectValidRecordsTraced(TraceLog& trace, const CandidateList& list);
bool calculateM1Traced(TraceLog& trace, std::vector<Candidate>& records, std::string& error);
bool calculateM2Traced(TraceLog& trace, std::vector<Candidate>& records, std::string& error);
bool calculateScoresInList(TraceLog& trace, CandidateList& list, std::string& error);
