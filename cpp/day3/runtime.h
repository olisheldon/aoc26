#ifndef RUNTIME_H
#define RUNTIME_H

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

namespace rt {

    // Corner positions relative to a kernel's top-left (r, c).
    struct Offset
    {
        std::size_t dr{};
        std::size_t dc{};
    };
    using Corners = std::array<Offset, 4>;

    // A kernel policy says how many corner sets a kernel of size n has (steps)
    // and what the k-th set looks like (corners). No state, no virtuals, no heap.
    template <typename K>
    concept KernelPolicy = requires(std::size_t n, std::size_t k)
    {
        { K::steps(n) } -> std::convertible_to<std::size_t>;
        { K::corners(n, k) } -> std::same_as<Corners>;
    };

    // Axis-aligned squares only.
    struct Kernel
    {
        static constexpr std::size_t steps(std::size_t) { return 1; }
        static constexpr Corners corners(std::size_t n, std::size_t)
        {
            return {{ {0, 0}, {n, 0}, {0, n}, {n, n} }};
        }
    };

    // Axis-aligned (k = 0) plus every tilted square inscribed in the n x n box.
    struct RotatingKernel
    {
        static constexpr std::size_t steps(std::size_t n) { return n; }
        static constexpr Corners corners(std::size_t n, std::size_t k)
        {
            return {{ {0, k}, {k, n}, {n, n - k}, {n - k, 0} }};
        }
    };

    template <KernelPolicy T = Kernel>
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
        }

        std::uint32_t countSquares() const
        {
            const std::size_t limit = std::min(rows_, cols_);   // valid sizes: 1 .. limit-1
            std::uint32_t res{};

            for (std::size_t n = 1; n < limit; ++n)
            {
                for (std::size_t k = 0; k < T::steps(n); ++k)
                {
                    res += countAt(flatten(T::corners(n, k)), n);
                }
            }
            return res;
        }

        std::size_t rows() const { return rows_; }
        std::size_t cols() const { return cols_; }

    private:
        using Flat = std::array<std::size_t, 4>;

        // (dr, dc) -> index offset into the row-major buffer.
        Flat flatten(const Corners& corners) const
        {
            Flat off{};
            for (std::size_t i = 0; i < off.size(); ++i)
                off[i] = corners[i].dr * cols_ + corners[i].dc;
            return off;
        }

        // Slide one corner set over every position where the whole kernel fits.
        // Bounds are the loop limits, so no per-coordinate range check is needed.
        std::uint32_t countAt(const Flat& off, std::size_t n) const
        {
            std::uint32_t count{};
            for (std::size_t r = 0; r + n < rows_; ++r)
            {
                const char* row = data_.data() + r * cols_;
                for (std::size_t c = 0; c + n < cols_; ++c)
                {
                    const char* p = row + c;
                    count += (p[off[0]] == '#')
                        && (p[off[1]] == '#')
                        && (p[off[2]] == '#')
                        && (p[off[3]] == '#');
                }
            }
            return count;
        }

        std::string data_{};   // rows concatenated, stride == cols_
        std::size_t rows_{};
        std::size_t cols_{};
    };

}

#endif // RUNTIME_H