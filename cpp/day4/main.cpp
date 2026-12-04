#include <fstream>
#include <ranges>
#include <vector>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <print>
#include <numeric>
#include <sstream>

std::vector<std::string> parse()
{
    std::ifstream ifs("../../data/day4.txt");
    std::string line;
    std::vector<std::string> res{};
    while (std::getline(ifs, line))
    {
        res.push_back(line);
    }
    return res;
}

bool isContradiction(size_t instructionLen, const std::string& barcode)
{
    std::vector<char> res(instructionLen, 'X');
    for (const auto& [i, b] : std::views::enumerate(barcode))
    {
        if ('?' == b)
        {
            continue;
        }
        if (
            res.at(i % instructionLen) != 'X' &&
            res.at(i % instructionLen) != b
        )
        {
            return true;
        }
        res.at(i % instructionLen) = b;
    }
    return false;
}

int optimize(const std::vector<std::string>& barcodes)
{
    int res{};
    for (const auto& barcode : barcodes)
    {
        for (const size_t instructionLen : std::ranges::iota_view(1u, barcode.size() + 1))
        {
            if (!isContradiction(instructionLen, barcode))
            {
                res += instructionLen;
                break;
            }
        }
    }
    return res;
}


int main()
{
    auto barcodes{parse()};
    std::println("part1: {}", optimize(barcodes));
    std::stringstream ss;
    for (const auto& b : barcodes) ss << b;
    std::println("part2: {}", optimize({ss.str()}));
    
    return 0;
}