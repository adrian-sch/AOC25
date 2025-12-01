#pragma once

#include <string>
#include <vector>

namespace utils{

// Read all lines from `path` into a vector of strings. If the file
// cannot be opened, returns an empty vector.
std::vector<std::string> read_lines(const std::string& path);

}