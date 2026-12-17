#include "algorithms.hpp"

#include <cmath>
#include <utility>

namespace {

const double EPS = 1e-12;

bool same(double a, double b) {
    return std::fabs(a - b) <= EPS;
}

}

bool comesBefore(const Candidate& a, const Candidate& b, SortKey key) {
    if (key == SortKey::KODE) {
        return a.kode < b.kode;
    }
    if (key == SortKey::VOLUME) {
        if (!same(a.volume, b.volume)) {
            return a.volume > b.volume;
        }
        return a.kode < b.kode;
    }
    if (key == SortKey::M1) {
        if (!same(a.m1, b.m1)) {
            return a.m1 > b.m1;
        }
        return a.kode < b.kode;
    }
    if (!same(a.s, b.s)) {
        return a.s > b.s;
    }
    if (!same(a.m1, b.m1)) {
        return a.m1 > b.m1;
    }
    return a.kode < b.kode;
}

void selectionSort(std::vector<Candidate>& items, SortKey key) {
    const std::size_t n = items.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t best = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (comesBefore(items[j], items[best], key)) {
                best = j;
            }
        }
        if (best != i) {
            std::swap(items[i], items[best]);
        }
    }
}

Node* linearSearchByKode(const CandidateList& list, const std::string& kode) {
    Node* current = list.head;
    while (current != nullptr) {
        if (current->data.kode == kode) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

Node* linearSearchByWilayah(const CandidateList& list, const std::string& wilayah) {
    Node* current = list.head;
    while (current != nullptr) {
        if (current->data.wilayah == wilayah) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

std::vector<Candidate> collectValidRecords(const CandidateList& list) {
    std::vector<Candidate> result;
    Node* current = list.head;
    while (current != nullptr) {
        if (current->data.status == RecordStatus::VALID) {
            result.push_back(current->data);
        }
        current = current->next;
    }
    return result;
}
