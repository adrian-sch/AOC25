#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "utils.hpp"

bool in_grid(int rows, int cols, int r, int c){
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

std::vector<std::pair<int, int>> get_neighbors(int rows, int cols, int r, int c){
    std::vector<std::pair<int, int>> neighbors;
    std::vector<std::pair<int, int>> deltas = {{-1, -1}, {-1, 0}, {-1, 1},
                                               {0, -1},          {0, 1},
                                               {1, -1},  {1, 0},  {1, 1}};
    for (auto delta : deltas){
        int nr = r + delta.first;
        int nc = c + delta.second;
        if (in_grid(rows, cols, nr, nc)){
            neighbors.push_back({nr, nc});
        }
    }
    return neighbors;
} 

int solve_part1(std::vector<char> input, int rows, int cols){

    int ans = 0;

    for (int i = 0; i < input.size(); i++){
        char c = input[i];
        int c_row = i / cols;
        int c_col = i % cols;

        int n = 0; // count neighbors
        if (c == '@'){
            auto neighbors = get_neighbors(rows, cols, c_row, c_col);
            for (auto neighbor : neighbors){
                int n_row = neighbor.first;
                int n_col = neighbor.second;
                int n_idx = n_row * cols + n_col;
                if (input[n_idx] == '@' || input[n_idx] == 'X'){
                    n ++;
                }
            }
        
            if (n < 4){
                ans ++;
                input[i] = 'X';
            }
        }
    }

    // for (int i = 0; i < input.size(); i++){
    //     std::cout << input[i];
    //     if ((i + 1) % cols == 0){
    //         std::cout << "\n";
    //     }
    // }

    return ans;
}

int solve_part2(std::vector<char> input, int rows, int cols){
    
    int ans = 0;
    bool done = false;
    int step = 0;

    while (!done){
        done = true;

        for (int i = 0; i < input.size(); i++){
            char c = input[i];
            int c_row = i / cols;
            int c_col = i % cols;

            int n = 0; // count neighbors
            if (c == '@'){
                auto neighbors = get_neighbors(rows, cols, c_row, c_col);
                for (auto neighbor : neighbors){
                    int n_row = neighbor.first;
                    int n_col = neighbor.second;
                    int n_idx = n_row * cols + n_col;
                    if (input[n_idx] == '@' || input[n_idx] == 'X'){
                        n ++;
                    }
                }
            
                if (n < 4){
                    ans ++;
                    input[i] = 'X';
                    done = false;
                }
            }
        }

        int n = 0;
        for (int i = 0; i < input.size(); i++){
            // std::cout << input[i];
            // if ((i + 1) % cols == 0){
            //     std::cout << "\n";
            // }
            if (input[i] == 'X'){
                n ++;
                input[i] = '.';
            }
        }

        std::cout << "Removed this step (" << step << "): " << n << ", in total: " << ans << "\n";
        step ++;
    }


    return ans;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input file>\n";
        return 1;
    }

    std::string input_file = argv[1];
    std::vector<std::string> lines = utils::read_lines(input_file);

    int rows = (int)lines.size();
    int cols = (int)lines[0].size();

    std::vector<char> input;
    for (auto const& line : lines){
        for (auto c : line){
            input.push_back(c);
        }
    }

    std::cout << "== Running with input: " << input_file << " ==\n";
    std::cout << "---- Input Begin ----\n";

    for (auto line : lines){
        std::cout << line << std::endl;
    }

    std::cout << "---- Input End ----\n\n";

    // Use input lines for solving puzzles
    auto result1 = solve_part1(input, rows, cols);
    auto result2 = solve_part2(input, rows, cols);

    std::cout << "Part 1: " << result1 << "\n";
    std::cout << "Part 2: " << result2 << "\n";
}