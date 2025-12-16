#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "utils.hpp"
#include <unordered_set>
#include <algorithm>
#include <cstdint>

int64_t solve_part1_naive(std::vector<std::string> input){

    int64_t ans = 0;

    for (auto line : input){
        auto tmp = utils::split_string(line, '-');
        int64_t from = std::stoll(tmp[0]);
        int64_t to = std::stoll(tmp[1]);

        for (int64_t i = from; i <= to; ++i){
            std::string num_str = std::to_string(i);

            if (num_str.size() % 2 != 0) continue;

            std::string first_half = num_str.substr(0, num_str.size() / 2);
            std::string second_half = num_str.substr(num_str.size() / 2);

            if (first_half == second_half){
                std::cout << "Found matching number: " << i << std::endl;
                ans += i;
            }
        }

    }

    return ans;
}

int64_t solve_part1(std::vector<std::string> input){

    int64_t ans = 0;

    // helper: precompute powers of 10 up to 18 digits (adjust if needed)
    std::vector<int64_t> pow10(20,1);
    for (size_t i = 1; i < pow10.size(); ++i) pow10[i] = pow10[i-1] * 10LL;

    // count digits helper
    auto digits = [](int64_t x){
        if (x == 0) return 1;
        int d = 0;
        while (x) { x /= 10; ++d; }
        return d;
    };

    for (auto const& line : input) {
        auto tmp = utils::split_string(line, '-');
        int64_t from = std::stoll(tmp[0]);
        int64_t to   = std::stoll(tmp[1]);

        int maxDigits = digits(to);
        // consider only even total lengths 2*k
        for (int k = 1; 2*k <= maxDigits; ++k) {
            int64_t factor = pow10[k] + 1; // number = A * factor

            // compute A bounds from the range [from, to]
            int64_t a_min = (from + factor - 1) / factor; // ceil(from/factor)
            int64_t a_max = to / factor;

            // enforce that A is k digits (no leading zeros)
            int64_t a_lo = std::max<int64_t>(pow10[k-1], a_min);
            int64_t a_hi = std::min<int64_t>(pow10[k]-1, a_max);

            if (a_lo > a_hi) continue;

            for (int64_t A = a_lo; A <= a_hi; ++A) {
                int64_t num = A * factor;
                // use num (e.g., accumulate)
                ans += num;
            }
        }
    }

    return ans;
}

int64_t solve_part2(std::vector<std::string> input){
    int64_t ans = 0;

    auto is_repeated = [](const std::string &s)->bool{
        int n = (int)s.size();
        // need at least two repeats
        for (int k = 1; k <= n/2; ++k) {
            if (n % k != 0) continue;
            bool ok = true;
            for (int i = 0; i < n; ++i) {
                if (s[i] != s[i % k]) { ok = false; break; }
            }
            if (ok) return true;
        }
        return false;
    };

    for (auto const& line : input){
        auto tmp = utils::split_string(line, '-');
        int64_t from = std::stoll(tmp[0]);
        int64_t to = std::stoll(tmp[1]);
        if (to < from) std::swap(from, to);

        for (int64_t i = from; i <= to; ++i){
            std::string s = std::to_string(i);
            if (is_repeated(s)) {
                // optional debug: std::cout << "Found repeated: " << i << std::endl;
                ans += i;
            }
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
    std::vector<std::string> lines = utils::read_lines(input_file);

    std::vector<std::string> input;

    for (auto line : lines){
        auto tmp = utils::split_string(line, ',');
        for (auto const& item : tmp){
            input.push_back(item);
        }
    }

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