#pragma once

#include <iosfwd>
#include <string>
#include <vector>

struct TraceLog {
    std::vector<std::string> lines;
    int depth = 0;

    void enter(const std::string& name);
    void leave(const std::string& name);
    void clear();
    void print(std::ostream& out) const;
};
