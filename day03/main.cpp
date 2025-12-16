#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "utils.hpp"

#include <cstdint>

int solve_part1(std::vector<std::string> input){

    int ans = 0;

    for (auto line : input){
        int first = 0;
        int second = 0;

        for (int i = 0; i < line.size(); ++i){
            char c = line[i];
            int num = c - '0';

            if (num > first && i != line.size() - 1){
                first = num;
                second = 0;
            }
            else if (num > second){
                second = num;
            }
        }

        ans += first * 10 + second;
    }

    return ans;
}

uint64_t solve_part2(std::vector<std::string> input){
    
    uint64_t ans = 0;

    int const num_batteries = 12;

    for (auto line : input){

        int batteries[num_batteries] = {0};

        for (int i = 0; i < line.size(); ++i){
            char c = line[i];
            int num = c - '0';

            int start = std::max(0, num_batteries - (int)(line.size() - i));
            for (int j = start; j < num_batteries; ++j){
                if (num > batteries[j]){
                    batteries[j] = num;
                    //reset all other slots to 0 again
                    for (int m = j + 1; m < num_batteries; ++m){
                        batteries[m] = 0;
                    }
                    break;
                }
            }
        }

        uint64_t result = 0;

        for (int j = 0; j < num_batteries; ++j){
            result = result * 10 + batteries[j];
        }

        ans += result;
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

    auto result1 = solve_part1(input);
    auto result2 = solve_part2(input);

    std::cout << "Part 1: " << result1 << "\n";
    std::cout << "Part 2: " << result2 << "\n";
}