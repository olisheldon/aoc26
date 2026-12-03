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

class Time
{
public:
    explicit Time(const std::string& functionName)
    : functionName_(functionName)
    , start_(std::chrono::steady_clock::now())
    {}
    ~Time()
    {
        end_ = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration<double>(end_ - start_).count();
        std::print("{} took {}\n", functionName_, elapsed);
    }
private:
    std::string functionName_;
    std::chrono::time_point<std::chrono::steady_clock> start_{};
    std::chrono::time_point<std::chrono::steady_clock> end_{};
};

int main()
{
    
    {
        std::string s{"runtime part1 rt::Grid<rt::Kernel>"};
        Time time{s};
        auto res = rt::Grid<rt::Kernel>().countSquares();
        std::print("{}: {}\n", s, res);
    }
    {
        std::string s{"runtime part2 rt::Grid<rt::Kernel>"};
        Time time{s};
        auto res = rt::Grid<rt::RotatingKernel>().countSquares();
        std::print("{}: {}\n", s, res);
    }

    ct::Grid ctGrid;
    {
        std::string s{"compiletime part1 ctGrid.countSquares<ct::Mode::Rotating>"};
        Time time{s};
        auto res = ctGrid.countSquares<ct::Mode::Axis>();
        std::print("{}: {}\n", s, res);
    }
    {
        std::string s{"compiletime part2 ctGrid.countSquares<ct::Mode::Rotating>"};
        Time time{s};
        auto res = ctGrid.countSquares<ct::Mode::Rotating>();
        std::print("{}: {}\n", s, res);
    }
    return 0;
}


