#pragma once

#include <iosfwd>
#include <string>

#include "models.hpp"

class CandidateList {
public:
    Node* head = nullptr;
    Node* tail = nullptr;
    int nodeCount = 0;

    CandidateList() = default;
    ~CandidateList();
    CandidateList(const CandidateList&) = delete;
    CandidateList& operator=(const CandidateList&) = delete;

    bool insertBack(const Candidate& candidate);
    bool insertFront(const Candidate& candidate);
    Node* find(const std::string& kode) const;
    bool contains(const std::string& kode) const;
    bool update(const std::string& kode, const Candidate& updated);
    bool removeFront();
    bool removeBack();
    bool removeByKode(const std::string& kode);
    void clear();

    bool empty() const;
    int count() const;
    void display(std::ostream& out) const;
};
