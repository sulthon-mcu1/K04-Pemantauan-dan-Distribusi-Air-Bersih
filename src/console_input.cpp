#include "console_input.hpp"

#include <cctype>
#include <istream>
#include <limits>

namespace {

void discardLine(std::istream& in) {
    in.clear();
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

InputResult readWithExtraction(std::istream& in, bool success) {
    if (success) {
        return InputResult::OK;
    }
    if (in.eof()) {
        return InputResult::END;
    }
    discardLine(in);
    return InputResult::INVALID;
}

}

InputResult readMenuChoice(std::istream& in, int& value) {
    return readWithExtraction(in, static_cast<bool>(in >> value));
}

InputResult readToken(std::istream& in, std::string& value) {
    return readWithExtraction(in, static_cast<bool>(in >> value));
}

InputResult readDoubleValue(std::istream& in, double& value) {
    return readWithExtraction(in, static_cast<bool>(in >> value));
}

InputResult readLineValue(std::istream& in, std::string& value) {
    const int next = in.peek();
    if (next != '\n' && next != '\r' && next != std::char_traits<char>::eof()) {
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    if (next == '\n' || next == '\r') {
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    if (!std::getline(in, value)) {
        if (in.eof()) {
            return InputResult::END;
        }
        discardLine(in);
        return InputResult::INVALID;
    }
    if (!value.empty() && value.back() == '\r') {
        value.pop_back();
    }
    return InputResult::OK;
}

bool isBlank(const std::string& value) {
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(value[i]))) {
            return false;
        }
    }
    return true;
}
