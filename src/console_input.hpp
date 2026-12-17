#pragma once

#include <iosfwd>
#include <string>

enum class InputResult {
    OK,
    INVALID,
    END
};

InputResult readMenuChoice(std::istream& in, int& value);
InputResult readToken(std::istream& in, std::string& value);
InputResult readDoubleValue(std::istream& in, double& value);
InputResult readLineValue(std::istream& in, std::string& value);
bool isBlank(const std::string& value);
