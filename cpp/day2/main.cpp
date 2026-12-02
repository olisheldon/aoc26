#include <fstream>
#include <ranges>
#include <vector>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <print>
#include <numeric>
#include <chrono>

constexpr std::string_view FILENAME{"../data/day2.txt"};
constexpr std::string_view WAYPOINTS{"roygbv"};
constexpr std::size_t N = WAYPOINTS.size();
constexpr char PROGRAM_DATA[] = {
#embed "../../data/day2.txt"
};
constexpr std::string_view PROGRAM{PROGRAM_DATA, sizeof PROGRAM_DATA};

constexpr std::uint16_t getDistance(std::uint16_t s, std::uint16_t d)
{
    return d > s ? d - s : N - (s - d);
}

constexpr char getNextOptimalWaypoint(char waypoint)
{
    auto s{WAYPOINTS.find(waypoint)};
    const auto N{WAYPOINTS.size()};
    return WAYPOINTS[(s + N - 1) % N];
}

// what actually is this?
// it is the distance from going from s to d
consteval auto Generate2DWaypointMatrix()
{
    std::array<std::array<std::uint16_t, N>, N> waypoints{};

    for (std::size_t s = 0; s < N; ++s)
    {
        for (std::size_t d = 0; d < N; ++d)
        {
            waypoints[s][d] = static_cast<std::uint16_t>(getDistance(s, d));
        }
    }
    return waypoints;
}
constexpr static auto waypointsMatrix = Generate2DWaypointMatrix();

template<typename T>
std::vector<T> parse()
{
    std::ifstream file("../../data/day2.txt");
    return std::ranges::istream_view<T>(file)
            | std::ranges::to<std::vector<T>>();
}

consteval
int constevalPart1()
{
    int distance{};
    char waypoint{'r'};
    for (const auto& p : PROGRAM)
    {
        distance += waypointsMatrix[WAYPOINTS.find(waypoint)][WAYPOINTS.find(p)];
        waypoint = p;
    }
    return distance;
}

int runtimePart1()
{
    auto program{parse<char>()};

    int distance{};
    char waypoint{'r'};
    for (const auto& p : program)
    {
        distance += getDistance(WAYPOINTS.find(waypoint), WAYPOINTS.find(p));
        waypoint = p;
    }
    return distance;
}

void debugSelection(const std::array<int, WAYPOINTS.size()>& selection)
{
    std::cout
    << "["
    << selection.at(0) << ", "
    << selection.at(1) << ", "
    << selection.at(2) << ", "
    << selection.at(3) << ", "
    << selection.at(4) << ", "
    << selection.at(5)
    << "]"
    << std::endl;
}

int runtimePart2()
{
    auto program{parse<char>()};

    int distance{};
    char waypoint{'r'};
    std::array<int, WAYPOINTS.size()> targetSelection{};
    std::array<int, WAYPOINTS.size()> selection{};
    for (const auto& w : program)
    {
        targetSelection[WAYPOINTS.find(w)] += 1;
    }
    // debugSelection(targetSelection);

    do
    {
        // debugSelection(selection);
        auto originalWaypoint{waypoint};
        while(selection[WAYPOINTS.find(waypoint)] == targetSelection[WAYPOINTS.find(waypoint)])
        {
            waypoint = getNextOptimalWaypoint(waypoint);
        }
        
        selection[WAYPOINTS.find(waypoint)] += 1;
        auto d{getDistance(WAYPOINTS.find(originalWaypoint), WAYPOINTS.find(waypoint))};
        distance += d;
        // std::print("go from {} to {} costing {}\n", originalWaypoint, waypoint, d);
    }
    while (selection != targetSelection);

    return distance;
}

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
        Time time{"constevalPart1"};
        constexpr auto p1 = constevalPart1();
        static_assert(3585 == p1);
        std::print("constevalPart1: {}\n", p1);
    }
    std::print("\n");
    {
        Time time{"runtimePart1"};
        const auto p1 = runtimePart1();
        std::print("runtimePart1: {}\n", p1);
    }

    // {
    //     Time time{"constevalPart2"};
    //     constexpr auto p2 = constevalPart2();
    //     std::print("part2: {}\n", p2);
    // }
    std::print("\n");
    {
        Time time{"runtimePart2"};
        const auto p2 = runtimePart2();
        std::print("runtimePart2: {}\n", p2);
    }
    
    return 0;
}