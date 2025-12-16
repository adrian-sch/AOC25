#pragma once

#include <string>
#include <vector>

namespace utils{

// Read all lines from `path` into a vector of strings. If the file
// cannot be opened, returns an empty vector.
std::vector<std::string> read_lines(const std::string& path);

// Split a string `s` by the given `delimiter` character and
// return a vector of substrings.
std::vector<std::string> split_string(const std::string& s, char delimiter);

// Check if a string represents a valid number (consists only of digits).
bool is_number(const std::string& str);

}