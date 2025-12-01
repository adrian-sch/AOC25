#include "utils.hpp"
#include <fstream>
#include <iostream>

namespace utils{

    std::vector<std::string> read_lines(const std::string& path) {
        std::vector<std::string> lines;
        std::ifstream in(path);
        if (!in){
            std::cerr << "Could not open input file: " << path << "\n";
            return lines;
        }

        std::string line;
        while (std::getline(in, line)) {
            lines.push_back(line);
        }

        return lines;
    }

}