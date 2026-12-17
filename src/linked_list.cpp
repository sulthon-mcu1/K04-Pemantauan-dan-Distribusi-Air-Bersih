#include "linked_list.hpp"

#include <iomanip>
#include <iostream>
#include <new>

CandidateList::~CandidateList() {
    clear();
}

bool CandidateList::insertBack(const Candidate& candidate) {
    if (candidate.kode.empty() || contains(candidate.kode)) {
        return false;
    }
    Node* node = new (std::nothrow) Node(candidate);
    if (node == nullptr) {
        return false;
    }
    if (tail == nullptr) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++nodeCount;
    return true;
}

bool CandidateList::insertFront(const Candidate& candidate) {
    if (candidate.kode.empty() || contains(candidate.kode)) {
        return false;
    }
    Node* node = new (std::nothrow) Node(candidate);
    if (node == nullptr) {
        return false;
    }
    node->next = head;
    head = node;
    if (tail == nullptr) {
        tail = node;
    }
    ++nodeCount;
    return true;
}

Node* CandidateList::find(const std::string& kode) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.kode == kode) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool CandidateList::contains(const std::string& kode) const {
    return find(kode) != nullptr;
}

bool CandidateList::update(const std::string& kode, const Candidate& updated) {
    if (updated.kode.empty()) {
        return false;
    }
    Node* target = find(kode);
    if (target == nullptr) {
        return false;
    }
    if (updated.kode != kode) {
        Node* other = find(updated.kode);
        if (other != nullptr) {
            return false;
        }
    }
    target->data = updated;
    return true;
}

bool CandidateList::removeFront() {
    if (head == nullptr) {
        return false;
    }
    Node* oldHead = head;
    head = head->next;
    delete oldHead;
    --nodeCount;
    if (head == nullptr) {
        tail = nullptr;
    }
    return true;
}

bool CandidateList::removeBack() {
    if (head == nullptr) {
        return false;
    }
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        nodeCount = 0;
        return true;
    }
    Node* previous = head;
    while (previous->next != nullptr && previous->next != tail) {
        previous = previous->next;
    }
    delete tail;
    tail = previous;
    tail->next = nullptr;
    --nodeCount;
    return true;
}

bool CandidateList::removeByKode(const std::string& kode) {
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr) {
        if (current->data.kode == kode) {
            break;
        }
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (previous != nullptr) {
        previous->next = current->next;
    } else {
        head = current->next;
    }
    if (current == tail) {
        tail = previous;
    }
    delete current;
    --nodeCount;
    if (nodeCount == 0) {
        head = nullptr;
        tail = nullptr;
    }
    return true;
}

void CandidateList::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
    nodeCount = 0;
}

bool CandidateList::empty() const {
    return nodeCount == 0;
}

int CandidateList::count() const {
    return nodeCount;
}

void CandidateList::display(std::ostream& out) const {
    if (head == nullptr) {
        out << "List kosong\n";
        return;
    }
    int index = 1;
    Node* current = head;
    out << std::fixed << std::setprecision(2);
    while (current != nullptr) {
        const Candidate& c = current->data;
        out << index << ". " << c.kode << " | " << c.wilayah
            << " | " << c.skenario << " | status=" << statusToString(c.status)
            << " | volume=" << c.volume << " | kualitas=" << c.kualitas
            << " | kontinuitas=" << c.kontinuitas
            << " | kebutuhan=" << c.kebutuhan
            << " | defisit=" << c.defisit
            << " | jarak=" << c.jarak << '\n';
        if (c.status != RecordStatus::VALID && !c.alasanStatus.empty()) {
            out << "   alasan: " << c.alasanStatus << '\n';
        }
        current = current->next;
        ++index;
    }
}
