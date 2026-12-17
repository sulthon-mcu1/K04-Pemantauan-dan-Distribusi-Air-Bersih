#include "ranking_flow.hpp"

#include "m1.hpp"
#include "m2.hpp"

bool calculateM1Traced(TraceLog& trace, std::vector<Candidate>& records, std::string& error) {
    trace.enter("calculateM1()");
    bool ok = calculateM1(records, error);
    trace.leave("calculateM1()");
    return ok;
}

bool calculateM2Traced(TraceLog& trace, std::vector<Candidate>& records, std::string& error) {
    trace.enter("calculateM2()");
    bool ok = calculateM2(records, error);
    trace.leave("calculateM2()");
    return ok;
}

bool calculateScoresInList(TraceLog& trace, CandidateList& list, std::string& error) {
    trace.enter("calculateScores()");
    error.clear();
    std::vector<Candidate> records = collectValidRecordsTraced(trace, list);
    bool ok = !records.empty();
    if (!ok) {
        error = "tidak ada record VALID untuk dihitung";
    }
    if (ok) {
        std::string m1Error;
        ok = calculateM1Traced(trace, records, m1Error);
        if (!ok) {
            error = m1Error.empty() ? "gagal menghitung M1" : m1Error;
        }
    }
    if (ok) {
        std::string m2Error;
        ok = calculateM2Traced(trace, records, m2Error);
        if (!ok) {
            error = m2Error.empty() ? "gagal menghitung M2" : m2Error;
        }
    }
    if (ok) {
        for (std::size_t i = 0; i < records.size(); ++i) {
            Node* current = list.head;
            while (current != nullptr && current->data.kode != records[i].kode) {
                current = current->next;
            }
            if (current != nullptr) {
                current->data.skorVolume = records[i].skorVolume;
                current->data.skorKualitas = records[i].skorKualitas;
                current->data.skorKontinuitas = records[i].skorKontinuitas;
                current->data.skorKebutuhan = records[i].skorKebutuhan;
                current->data.skorDefisit = records[i].skorDefisit;
                current->data.skorJarak = records[i].skorJarak;
                current->data.m1 = records[i].m1;
                current->data.m2 = records[i].m2;
                current->data.s = records[i].s;
            }
        }
    }
    trace.leave("calculateScores()");
    return ok;
}

std::vector<Candidate> collectValidRecordsTraced(TraceLog& trace, const CandidateList& list) {
    trace.enter("collectValidRecords()");
    std::vector<Candidate> records = collectValidRecords(list);
    trace.leave("collectValidRecords()");
    return records;
}

std::vector<Candidate> buildRanking(TraceLog& trace, const CandidateList& list, SortKey key) {
    trace.enter("buildRanking()");
    std::vector<Candidate> records = collectValidRecordsTraced(trace, list);
    std::string m1Error;
    calculateM1Traced(trace, records, m1Error);
    std::string m2Error;
    calculateM2Traced(trace, records, m2Error);
    trace.enter("selectionSort()");
    selectionSort(records, key);
    trace.leave("selectionSort()");
    trace.leave("buildRanking()");
    return records;
}

std::vector<Candidate> showRanking(TraceLog& trace, const CandidateList& list, SortKey key) {
    trace.enter("showRanking()");
    std::vector<Candidate> records = buildRanking(trace, list, key);
    trace.leave("showRanking()");
    return records;
}
