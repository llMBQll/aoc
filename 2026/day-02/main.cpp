#include "io.hpp"
#include "run.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <string_view>

int64_t part_1()
{
    constexpr static std::string_view WAYPOINTS{"roygbv"};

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
    const auto program = *mbq::read_lines(AOC_INPUT_FILE).begin();
    std::array<int64_t, 26> counts{};
    for (const char next : program)
        counts[next - 'a']++;

    // Original order "roygbv" reversed apart from "r". Ensures max distance between steps.
    constexpr static std::string_view ORDER{"rvbgyo"};

    int64_t total_distance = 0;
    char last = 'r';
    for (const char current : ORDER)
    {
        int64_t count = counts[current - 'a'];
        if (count == 0)
            continue;

        const int64_t distance = ORDER.size() - (std::ranges::find(ORDER, current) - std::ranges::find(ORDER, last));
        total_distance += distance;
        total_distance += (count - 1) * ORDER.size();

        last = current;
    }

    return total_distance;
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
