#ifndef COMPILE_TIME_H
#define COMPILE_TIME_H

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

// Plan: the problem input is NOT baked into the binary.
//
// At compile time we generate every kernel (size n = 1 .. CT_MAX_KERNEL) and,
// for each kernel, its corner checks, stored as (dr, dc) offsets from the
// kernel's top-left (r, c). None of that depends on the grid.
//
// At runtime we load the grid, then slide each precomputed check over it.
// Bounds checks become loop limits (r + n < rows, c + n < cols).

#ifndef CT_MAX_KERNEL
#define CT_MAX_KERNEL 150   // largest kernel size in the table; override with -DCT_MAX_KERNEL=...
#endif

namespace ct
{

    inline constexpr std::size_t MAX_KERNEL = CT_MAX_KERNEL;

    // ---- kernel table, generated at compile time ------------------------------
    enum class Mode
    {
        Axis,     // axis-aligned squares only (Kernel)
        Rotating  // axis-aligned + all tilted squares (RotatingKernel)
    };

    struct Offset
    {
        std::uint16_t dr;
        std::uint16_t dc;
    };

    struct Check
    {
        std::uint16_t n;                 // kernel size
        std::array<Offset, 4> corners;   // offsets from (r, c)
    };

    consteval std::size_t checkCount(Mode m)
    {
        // Axis: one check per size. Rotating: n checks per size (k = 0 .. n-1).
        return (m == Mode::Rotating) ? MAX_KERNEL * (MAX_KERNEL + 1) / 2 : MAX_KERNEL;
    }

    template <Mode M>
    consteval auto makeChecks()
    {
        std::array<Check, checkCount(M)> out{};
        std::size_t i = 0;

        for (std::size_t n = 1; n <= MAX_KERNEL; ++n)   // sorted by n, so runtime can stop early
        {
            const std::size_t steps = (M == Mode::Rotating) ? n : 1;  // k = 0 is the axis-aligned square
            for (std::size_t k = 0; k < steps; ++k)
            {
                auto o = [](std::size_t dr, std::size_t dc)
                {
                    return Offset{static_cast<std::uint16_t>(dr), static_cast<std::uint16_t>(dc)};
                };
                out[i++] = Check{
                    static_cast<std::uint16_t>(n),
                    {
                        o(0,     k),
                        o(k,     n),
                        o(n,     n - k),
                        o(n - k, 0),
                    }
                };
            }
        }
        return out;
    }

    template <Mode M>
    inline constexpr auto kChecks = makeChecks<M>();

    // ---- runtime: load the grid, apply the precomputed checks -----------------
    class Grid
    {
    public:
        explicit Grid(const std::string& path = "../../data/day3.txt")
        {
            std::ifstream ifs(path);
            if (!ifs)
                throw std::runtime_error("cannot open " + path);

            std::string line;
            while (std::getline(ifs, line))
            {
                if (!line.empty() && line.back() == '\r')
                    line.pop_back();
                if (line.empty())
                    continue;
                if (cols_ == 0)
                    cols_ = line.size();
                else if (line.size() != cols_)
                    throw std::runtime_error("ragged grid");
                data_ += line;
                ++rows_;
            }
            if (rows_ == 0)
                throw std::runtime_error("empty grid");
            if (std::min(rows_, cols_) - 1 > MAX_KERNEL)
                throw std::runtime_error("grid larger than kernel table; raise CT_MAX_KERNEL");
        }

        template <Mode M = Mode::Axis>
        std::uint32_t countSquares() const
        {
            const std::size_t limit = std::min(rows_, cols_);   // valid sizes: n < limit
            std::uint32_t res{};

            for (const Check& chk : kChecks<M>)
            {
                const std::size_t n = chk.n;
                if (n >= limit)
                    break;   // table is sorted by n

                // Flatten the 4 corners for this grid's width (cheap: once per check).
                std::array<std::size_t, 4> off{};
                for (std::size_t i = 0; i < 4; ++i)
                    off[i] = chk.corners[i].dr * cols_ + chk.corners[i].dc;

                for (std::size_t r = 0; r + n < rows_; ++r)
                {
                    const char* row = data_.data() + r * cols_;
                    for (std::size_t c = 0; c + n < cols_; ++c)
                    {
                        const char* p = row + c;
                        res += (p[off[0]] == '#')
                            && (p[off[1]] == '#')
                            && (p[off[2]] == '#')
                            && (p[off[3]] == '#');
                    }
                }
            }
            return res;
        }

        std::size_t rows() const { return rows_; }
        std::size_t cols() const { return cols_; }

    private:
        std::string data_{};     // rows concatenated, stride == cols_
        std::size_t rows_{};
        std::size_t cols_{};
    };

} // namespace ct

#endif // COMPILE_TIME_H