#include <fstream>
#include <ranges>
#include <vector>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <print>
#include <numeric>

static size_t K = 3;

template<typename T>
std::vector<T> parse()
{
    std::ifstream file("../../data/day1.txt");
    std::vector<T> data{};
    for (auto value : std::ranges::istream_view<T>(file))
    {
        data.push_back(value);
    }
    return data;
}

template<typename T>
std::unordered_map<T, std::vector<T>> createFreqs(const std::vector<T>& data)
{
    std::unordered_map<T, T> counter{}; // num : freq
    for (const auto& val : data)
    {
        if (!counter.contains(val))
        {
            counter.insert({val, 1});
        }
        else
        {
            counter.at(val)++;
        }
    }
    
    std::unordered_map<std::uint32_t, std::vector<std::uint32_t>> freqs{}; // freq : [nums]
    for (const auto& [num, freq] : counter)
    {
        if (!freqs.contains(freq))
        {
            freqs.insert({freq, {num}});
        }
        else
        {
            freqs.at(freq).push_back(num);
        }
    }
    return freqs;
}

void part1()
{
    auto freqs{createFreqs<std::uint32_t>(parse<std::uint32_t>())};

    std::vector<std::uint32_t> mostFrequent{};
    auto num{freqs.size()};
    while (mostFrequent.size() < K)
    {
        while (freqs.contains(num) && freqs.at(num).size() > 0)
        {
            mostFrequent.push_back(freqs.at(num).back());
            freqs.at(num).pop_back();
            if (freqs.at(num).size() > K)
            {
                break;
            }
        }
        num -= 1;
    }

    int res{1};
    for (const auto num : mostFrequent)
    {
        res *= num;
    }
    std::print("part1: {}\n", res);
}

void part2()
{
    auto freqs{createFreqs<std::uint32_t>(parse<std::uint32_t>())};

    std::vector<std::uint32_t> leastFrequent{};
    auto num{0};
    while (leastFrequent.size() < K)
    {
        while (freqs.contains(num) && freqs.at(num).size() > 0)
        {
            leastFrequent.push_back(freqs.at(num).back());
            freqs.at(num).pop_back();
            if (freqs.at(num).size() > K)
            {
                break;
            }
        }
        num += 1;
    }
    
    int res{1};
    for (const auto num : leastFrequent)
    {
        res *= num;
    }
    std::print("part2: {}\n", res);
}


int main()
{
    part1();
    part2();
    
    return 0;
}