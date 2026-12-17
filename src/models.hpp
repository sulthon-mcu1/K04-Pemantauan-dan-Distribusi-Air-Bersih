#pragma once

#include <string>

enum class RecordStatus {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

inline const char* statusToString(RecordStatus status) {
    switch (status) {
        case RecordStatus::VALID: return "VALID";
        case RecordStatus::DATA_INCOMPLETE: return "DATA_INCOMPLETE";
        case RecordStatus::INVALID: return "INVALID";
    }
    return "INVALID";
}

struct Candidate {
    std::string kode;
    std::string wilayah;
    std::string skenario;

    double volume = 0.0;
    double kualitas = 0.0;
    double kontinuitas = 0.0;
    double kebutuhan = 0.0;
    double jarak = 0.0;
    double defisit = 0.0;

    RecordStatus status = RecordStatus::INVALID;
    std::string alasanStatus;

    double skorVolume = 0.0;
    double skorKualitas = 0.0;
    double skorKontinuitas = 0.0;
    double skorKebutuhan = 0.0;
    double skorDefisit = 0.0;
    double skorJarak = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
};

struct Node {
    Candidate data;
    Node* next = nullptr;

    Node() = default;
    explicit Node(const Candidate& c) : data(c), next(nullptr) {}
};
