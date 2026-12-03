#ifndef COMPILE_TIME_H
#define COMPILE_TIME_H

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

// Plan: every kernel check depends only on the kernel size n and the rotation
// step k, never on the grid contents or on (r, c). So the full table of corner
// offsets is built at compile time, and at runtime we just slide each entry
// over the grid. Bounds checks become loop bounds.

namespace ct
{

// ---- grid, embedded at compile time ---------------------------------------
inline constexpr char RAW[] = {
#embed "../../data/day3.txt"
};
inline constexpr std::string_view TEXT{RAW, sizeof RAW};

// STRIDE = bytes per line including the line terminator ('\n' or "\r\n").
inline constexpr std::size_t STRIDE = TEXT.find('\n') + 1;
inline constexpr std::size_t COLS   = (STRIDE >= 2 && TEXT[STRIDE - 2] == '\r') ? STRIDE - 2 : STRIDE - 1;
// Works with or without a trailing newline at the end of the file.
inline constexpr std::size_t ROWS   = (TEXT.size() + 1) / STRIDE;
// Kernel sizes run 1 .. MAX_N - 1 (matches the runtime version).
inline constexpr std::size_t MAX_N  = std::min(ROWS, COLS);

// ---- precomputed kernel checks --------------------------------------------
enum class Mode
{
    Axis,     // plain axis-aligned squares
    Rotating  // axis-aligned + all tilted squares
};

struct Check
{
    std::size_t n;                    // kernel size, decides the loop bounds
    std::array<std::size_t, 4> off;   // flattened corner offsets from (r, c)
};

consteval std::size_t checkCount(Mode m)
{
    std::size_t total = 0;
    for (std::size_t n = 1; n < MAX_N; ++n)
        total += (m == Mode::Rotating) ? n : 1;
    return total;
}

template <Mode M>
consteval auto makeChecks()
{
    std::array<Check, checkCount(M)> out{};
    std::size_t i = 0;

    auto at = [](std::size_t dr, std::size_t dc) { return dr * STRIDE + dc; };

    for (std::size_t n = 1; n < MAX_N; ++n)
    {
        // k = 0 is the axis-aligned square, so Rotating is a strict superset.
        const std::size_t steps = (M == Mode::Rotating) ? n : 1;
        for (std::size_t k = 0; k < steps; ++k)
        {
            out[i++] = Check{
                n,
                {
                    at(0,     k),
                    at(k,     n),
                    at(n,     n - k),
                    at(n - k, 0),
                }
            };
        }
    }
    return out;
}

template <Mode M>
inline constexpr auto kChecks = makeChecks<M>();

// ---- runtime application --------------------------------------------------
// Declared constexpr so it can also be evaluated fully at compile time, e.g.
//   constexpr auto answer = ct::countSquares<ct::Mode::Rotating>();
// (full compile-time evaluation may need -fconstexpr-steps / -fconstexpr-ops-limit)
template <Mode M = Mode::Axis>
constexpr std::uint32_t countSquares()
{
    std::uint32_t res{};
    for (const Check& chk : kChecks<M>)
    {
        // r + n < ROWS and c + n < COLS replace the per-coordinate range test.
        for (std::size_t r = 0; r + chk.n < ROWS; ++r)
        {
            const char* row = RAW + r * STRIDE;
            for (std::size_t c = 0; c + chk.n < COLS; ++c)
            {
                const char* p = row + c;
                res += (p[chk.off[0]] == '#')
                    && (p[chk.off[1]] == '#')
                    && (p[chk.off[2]] == '#')
                    && (p[chk.off[3]] == '#');
            }
        }
    }
    return res;
}

} // namespace ct

#endif // COMPILE_TIME_H