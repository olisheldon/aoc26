#include <fstream>
#include <ranges>
#include <vector>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <print>
#include <numeric>
#include <chrono>
#include <algorithm>

constexpr std::string_view FILENAME{"../data/day3.txt"};
// constexpr char GRID_DATA[] = {
// #embed "../../data/day3.txt"
// };
// constexpr std::string_view GRID{GRID_DATA, sizeof GRID_DATA};

#include "runtime.h"
#include "compile_time.h"

int main()
{
    std::print("part1: {}\n", Grid().countSquares());
    std::print("part2: {}\n", Grid<RotatingKernel>().countSquares());

    std::print("consteval part1: {}\n", ct::countSquares<ct::Mode::Axis>());
    std::print("consteval part2: {}\n", ct::countSquares<ct::Mode::Rotating>());
    return 0;
}


