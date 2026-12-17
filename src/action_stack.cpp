#include "action_stack.hpp"

#include <ostream>

bool ActionStack::push(const std::string& label, const std::string& detail) {
    if (top_ >= ACTION_STACK_CAPACITY) {
        return false;
    }
    items_[top_].label = label;
    items_[top_].detail = detail;
    ++top_;
    return true;
}

bool ActionStack::pop(Action& action) {
    if (top_ == 0) {
        return false;
    }
    --top_;
    action = items_[top_];
    items_[top_] = Action();
    return true;
}

bool ActionStack::peek(Action& action) const {
    if (top_ == 0) {
        return false;
    }
    action = items_[top_ - 1];
    return true;
}

std::size_t ActionStack::count() const {
    return top_;
}

bool ActionStack::empty() const {
    return top_ == 0;
}

void ActionStack::print(std::ostream& out) const {
    out << "Riwayat aksi (Stack LIFO manual) — " << top_ << " entri\n";
    if (top_ == 0) {
        out << "Stack kosong.\n";
        return;
    }
    for (std::size_t i = top_; i > 0; --i) {
        const Action& action = items_[i - 1];
        out << (top_ - i + 1) << ". " << action.label;
        if (!action.detail.empty()) {
            out << " — " << action.detail;
        }
        out << '\n';
    }
}
