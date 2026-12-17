#pragma once

#include <string>
#include <vector>

#include "linked_list.hpp"
#include "models.hpp"

enum class SortKey {
    KODE,
    VOLUME,
    M1,
    SKOR_AKHIR
};

bool comesBefore(const Candidate& a, const Candidate& b, SortKey key);
void selectionSort(std::vector<Candidate>& items, SortKey key);
Node* linearSearchByKode(const CandidateList& list, const std::string& kode);
Node* linearSearchByWilayah(const CandidateList& list, const std::string& wilayah);
std::vector<Candidate> collectValidRecords(const CandidateList& list);
