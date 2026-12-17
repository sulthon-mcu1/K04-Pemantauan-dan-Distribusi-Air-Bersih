#pragma once

#include <iosfwd>
#include <string>

#include "algorithms.hpp"
#include "call_trace.hpp"
#include "linked_list.hpp"

void writeCandidate(std::ostream& out, const Candidate& candidate);
void writeExcludedRecords(std::ostream& out, const CandidateList& list);
void writeScoreSummary(std::ostream& out, const CandidateList& list);
void writeRankingReport(std::ostream& out, TraceLog& trace, const CandidateList& list,
                        SortKey key, const std::string& label);
