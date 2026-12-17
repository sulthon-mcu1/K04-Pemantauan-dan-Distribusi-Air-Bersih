#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

constexpr std::size_t ACTION_STACK_CAPACITY = 100;

struct Action {
    std::string label;
    std::string detail;
};

class ActionStack {
public:
    bool push(const std::string& label, const std::string& detail);
    bool pop(Action& action);
    bool peek(Action& action) const;
    std::size_t count() const;
    bool empty() const;
    void print(std::ostream& out) const;

private:
    Action items_[ACTION_STACK_CAPACITY];
    std::size_t top_ = 0;
};
