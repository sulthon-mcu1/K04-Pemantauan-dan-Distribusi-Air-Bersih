#include "call_trace.hpp"

#include <ostream>
#include <string>

void TraceLog::enter(const std::string& name) {
    std::string line;
    for (int i = 0; i < depth; ++i) {
        line += "  ";
    }
    line += "-> " + name;
    lines.push_back(line);
    ++depth;
}

void TraceLog::leave(const std::string& name) {
    if (depth > 0) {
        --depth;
    }
    std::string line;
    for (int i = 0; i < depth; ++i) {
        line += "  ";
    }
    line += "<- " + name;
    lines.push_back(line);
}

void TraceLog::clear() {
    lines.clear();
    depth = 0;
}

void TraceLog::print(std::ostream& out) const {
    out << "Jejak pemanggilan fungsi (log; bukan struktur CallStack tiruan):\n";
    if (lines.empty()) {
        out << "  (belum ada pemanggilan tercatat)\n";
        return;
    }
    for (std::size_t i = 0; i < lines.size(); ++i) {
        out << lines[i] << '\n';
    }
}
