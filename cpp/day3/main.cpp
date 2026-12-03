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

using Point = std::int64_t;

struct Coord
{
    Point r{};
    Point c{};
};
using Coords = std::vector<Coord>;
using CoordsSets = std::vector<Coords>;

class KernelBase
{
public:
    KernelBase(std::uint32_t n)
    : n_(n)
    {}

protected:
    Coords getCoords(Point r, Point c) const
    {
        return {
            {r, c},
            {r + n_, c},
            {r, c + n_},
            {r + n_, c + n_},
        };
    }
    virtual CoordsSets getCoordsSets(Point r, Point c) const = 0;

std::uint32_t n_;
};

class Kernel : public KernelBase
{
public:
    Kernel(std::uint32_t n)
    : KernelBase(n)
    {}
    CoordsSets getCoordsSets(Point r, Point c) const override
    {
        return {getCoords(r, c)};
    }
};

class RotatingKernel : public KernelBase
{
public:
    RotatingKernel(std::uint32_t n)
    : KernelBase(n)
    {}
    CoordsSets getCoordsSets(Point r, Point c) const override
    {
        CoordsSets coordsSets{};
        for (Point k{0}; k < n_; ++k)
        {
            coordsSets.push_back({
                Coord{r,          c + k},
                Coord{r + k,      c + n_},
                Coord{r + n_,     c + n_ - k},
                Coord{r + n_ - k, c}
            });
        }
        return coordsSets;
    }
};

template <typename T = Kernel>
class Grid
{
public:
    Grid()
    : grid_(parse())
    , rows_(grid_.size())
    , cols_(grid_.at(0).size())
    {}

    std::uint32_t countSquares() const 
    {
        std::uint32_t res{};
        for (std::uint32_t kernelSize{1}; kernelSize < std::min(rows_, cols_); ++kernelSize)
        {
            T kernel{kernelSize};
            for (const auto r : std::ranges::iota_view(0u, rows_))
            {
                for (const auto c : std::ranges::iota_view(0u, cols_))
                {
                    for (const auto& coords : kernel.getCoordsSets(r, c))
                    {
                        if (inRange(coords))
                        {
                            if (isSquare(coords))
                            {
                                res += 1;
                            }
                        }
                    }
                }

            }
        }
        return res;
    }
    
protected:

    bool inRange(const Coords& coords) const
    {
        return std::ranges::all_of(
            coords,
            [this](const auto& coord)
            {
                return coord.r >= 0 && coord.r < rows_
                        && coord.c >= 0 && coord.c < cols_;
            }
        );
    }

    bool isSquare(const Coords& coords) const
    {
        return std::ranges::all_of(
            coords,
            [this](const auto& coord) { return grid_.at(coord.r).at(coord.c) == '#'; }
        );
    }

    std::vector<std::string> parse()
    {
        std::ifstream ifs("../../data/day3.txt");
        std::vector<std::string> buf{};
        std::string line;
        while (std::getline(ifs, line))
        {
            buf.push_back(line);
        }
        return buf;
    }
private:
    const std::vector<std::string> grid_{};
    const std::uint32_t rows_{};
    const std::uint32_t cols_{};
};

int main()
{
    std::print("part1: {}\n", Grid().countSquares());
    std::print("part2: {}\n", Grid<RotatingKernel>().countSquares());
    return 0;
}