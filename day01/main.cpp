#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "utils.hpp"


int solve_part1(std::vector<std::string> input){

    int ans = 0;

    int dial = 50;

    for (auto line : input){
        int dir = line[0] == 'R' ? 1 : -1;
        int amount = std::stoi(line.substr(1));

        dial = (100 + (dial - dir * amount)) % 100;
        if (dial == 0) ans ++;
    }

    return ans;
}

int solve_part2(std::vector<std::string> input){
    int ans = 0;
    int dial = 50;

    for (auto const& line : input){
        int dir = (line[0] == 'R') ? 1 : -1;
        int amount = std::stoi(line.substr(1));

        for (int i = 0; i < amount; ++i) {
            dial = (dial + dir + 100) % 100;
            if (dial == 0) ++ans;
        }
    }

    return ans;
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