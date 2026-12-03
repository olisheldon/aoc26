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
    std::println("part1: {}", Grid().countSquares());
    std::println("part2: {}", Grid<RotatingKernel>().countSquares());

    ct::Grid grid;   // or ct::Grid{"path/to/day3.txt"}
    std::println("consteval part1: {}", grid.countSquares<ct::Mode::Axis>());
    std::println("consteval part2: {}", grid.countSquares<ct::Mode::Rotating>());
    return 0;
}


