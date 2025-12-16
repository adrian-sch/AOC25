#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "utils.hpp"


int solve_part1(std::vector<std::string> input){
    return 0;
}

int solve_part2(std::vector<std::string> input){
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input file>\n";
        return 1;
    }

    std::string input_file = argv[1];
    std::vector<std::string> input = utils::read_lines(input_file);

    std::cout << "== Running with input: " << input_file << " ==\n";
    std::cout << "---- Input Begin ----\n";

    for (auto line : input){
        std::cout << line << std::endl;
    }

    std::cout << "---- Input End ----\n\n";

    // Use input lines for solving puzzles
    auto result1 = solve_part1(input);
    auto result2 = solve_part2(input);

    std::cout << "Part 1: " << result1 << "\n";
    std::cout << "Part 2: " << result2 << "\n";
}