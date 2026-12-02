#include "io.hpp"
#include "run.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <ranges>
#include <string_view>

constexpr static std::string_view WAYPOINTS{"roygbv"};

int64_t part_1()
{
    const auto program = *mbq::read_lines(AOC_INPUT_FILE).begin();

    size_t index = 0;
    size_t distance = 0;
    for (const char next : program)
    {
        for (size_t i = 1; i <= WAYPOINTS.size(); ++i)
        {
            ++distance;
            if (WAYPOINTS[(index + i) % WAYPOINTS.size()] == next)
            {
                index = (index + i) % WAYPOINTS.size();
                break;
            }
        }
    }

    return distance;
}

int64_t part_2()
{
    auto program = *mbq::read_lines(AOC_INPUT_FILE).begin();

    std::array<int64_t, 26> lookup{};
    for (const auto [index, waypoint] : WAYPOINTS | std::views::reverse | std::views::enumerate)
        lookup[waypoint - 'a'] = index + 1;
    lookup['r' - 'a'] = 0;
    std::ranges::sort(program, [&lookup](char lhs, char rhs) { return lookup[lhs - 'a'] < lookup[rhs - 'a']; });

    size_t index = 0;
    size_t distance = 0;
    for (const char next : program)
    {
        for (size_t i = 1; i <= WAYPOINTS.size(); ++i)
        {
            ++distance;
            if (WAYPOINTS[(index + i) % WAYPOINTS.size()] == next)
            {
                index = (index + i) % WAYPOINTS.size();
                break;
            }
        }
    }

    return distance;
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
