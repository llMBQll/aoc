#include "io.hpp"
#include "run.hpp"
#include "string.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <utility>

size_t part_1()
{
    std::array<size_t, 1000> id_counts{};
    for (const auto& line : mbq::read_lines(AOC_INPUT_FILE))
    {
        const auto id = mbq::from_string_view<size_t>(line);
        id_counts[id]++;
    }

    std::array<size_t, 3> max_counts{0, 0, 0};
    for (size_t index = 0; index < id_counts.size(); ++index)
    {
        if (id_counts[index] <= id_counts[max_counts[0]])
            continue;

        max_counts[0] = index;
        for (size_t i = 1; i < max_counts.size(); ++i)
            if (id_counts[max_counts[i]] < id_counts[max_counts[i - 1]])
                std::swap(max_counts[i], max_counts[i - 1]);
    }

    return max_counts[0] * max_counts[1] * max_counts[2];
}

size_t part_2()
{
    std::array<int64_t, 1000> id_counts{};
    for (const auto& line : mbq::read_lines(AOC_INPUT_FILE))
    {
        const auto id = mbq::from_string_view<size_t>(line);
        id_counts[id]++;
    }

    // Initialize with max element so that all found will be smaller or equal
    const auto max = static_cast<size_t>(std::ranges::max_element(id_counts) - id_counts.begin());

    std::array<size_t, 3> min_counts{max, max, max};
    for (size_t index = 0; index < id_counts.size(); ++index)
    {
        // Additional condition since a lot of indices will be empty
        if (id_counts[index] == 0 || id_counts[index] >= id_counts[min_counts[0]])
            continue;

        min_counts[0] = index;
        for (size_t i = 1; i < min_counts.size(); ++i)
            if (id_counts[min_counts[i]] > id_counts[min_counts[i - 1]])
                std::swap(min_counts[i], min_counts[i - 1]);
    }

    return min_counts[0] * min_counts[1] * min_counts[2];
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
