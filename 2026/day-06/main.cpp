#include "io.hpp"
#include "run.hpp"
#include "string.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <format>
#include <inplace_vector>
#include <print>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

using grid_type = std::unordered_map<size_t, std::inplace_vector<size_t, 4>>;

grid_type parse_input(std::string_view file)
{
    grid_type grid;
    for (const auto& line : mbq::read_lines(file))
    {
        const auto parts = mbq::split(line, "-");
        const auto id = mbq::from_string_view<size_t>(parts[0]);
        for (const auto connected : mbq::split(parts[1], ","))
        {
            const auto connected_id = mbq::from_string_view<size_t>(connected);
            if (std::ranges::find(grid[id], connected_id) == grid[id].end())
                grid[id].push_back(connected_id);
            if (std::ranges::find(grid[connected_id], id) == grid[connected_id].end())
                grid[connected_id].push_back(id);
        }
    }
    return grid;
}

std::optional<std::vector<size_t>> find_edge(const grid_type& grid,
                                             const size_t a,
                                             const size_t b,
                                             const size_t max_steps,
                                             const size_t step = 1,
                                             std::vector<size_t> path = {})
{
    if (std::ranges::find(path, a) != path.end())
        return std::nullopt;
    path.push_back(a);

    if (a != b && step == max_steps)
        return std::nullopt;

    if (a == b)
        return path;

    const auto current = grid.find(a);

    if (step != 1 && current->second.size() != 3)
        return std::nullopt;

    for (const auto connected : current->second)
    {
        auto res = find_edge(grid, connected, b, max_steps, step + 1, path);
        if (res)
            return res;
    }
    return std::nullopt;
}

std::vector<size_t>
parallel(const grid_type& grid, const std::vector<size_t>& current_line, const std::vector<size_t>& previous_line)
{
    const auto line_contains = [](const std::vector<size_t>& line, const int64_t index, const size_t id) -> bool {
        if (index < 0 || static_cast<size_t>(index) >= line.size())
            return false;
        return line[static_cast<size_t>(index)] == id;
    };

    std::vector<size_t> new_line;
    new_line.reserve(current_line.size());

    for (const auto [index, id] : current_line | std::views::enumerate)
    {
        const auto it = grid.find(id);
        for (const size_t new_id : it->second)
        {
            bool valid = true;
            if (index != 0)
                valid = valid && !line_contains(current_line, index - 1, new_id);
            valid = valid && !line_contains(current_line, index + 1, new_id);
            valid = valid && !line_contains(previous_line, index, new_id);
            if (valid)
            {
                new_line.push_back(new_id);
                continue;
            }
        }
    }

    return new_line;
}

size_t part_1()
{
    const auto grid = parse_input(AOC_INPUT_FILE);
    const auto a = static_cast<size_t>(std::sqrt(grid.size()));

    std::inplace_vector<size_t, 4> corners;
    for (const auto& [id, connected] : grid)
        if (connected.size() == 2)
            corners.push_back(id);

    std::vector<size_t> prev = {};
    std::vector<size_t> current = *find_edge(grid, corners[0], corners[1], a).or_else([&]() {
        return find_edge(grid, corners[0], corners[2], a);
    });

    for (size_t i = 0; i < a / 2; ++i)
        prev = std::exchange(current, parallel(grid, current, prev));

    return current[a / 2];
}

std::string part_2()
{
    const auto grid = parse_input(AOC_INPUT_FILE);
    const auto a = static_cast<size_t>(std::sqrt(grid.size()));

    std::inplace_vector<size_t, 4> corners;
    for (const auto& [id, connected] : grid)
        if (connected.size() == 2)
            corners.push_back(id);

    std::vector<size_t> prev = {};
    std::vector<size_t> current = *find_edge(grid, corners[0], corners[1], a).or_else([&]() {
        return find_edge(grid, corners[0], corners[2], a);
    });

    std::vector<std::vector<size_t>> untangled;
    for (size_t i = 0; i < a; ++i)
    {
        untangled.push_back(current);
        prev = std::exchange(current, parallel(grid, current, prev));
    }

    const std::array<std::pair<int64_t, int64_t>, 3> target_points = {
        std::make_pair(47, 30),
        std::make_pair(29, 59),
        std::make_pair(56, 35),
    };
    std::array<std::array<std::pair<int64_t, int64_t>, 4>, 4> point_variants;
    for (const auto [index, id] : std::array<size_t, 4>{1, 2, 3, 2026} | std::views::enumerate)
    {
        for (size_t row = 0; row < untangled.size(); ++row)
        {
            for (size_t col = 0; col < untangled[row].size(); ++col)
            {
                if (untangled[row][col] == id)
                {
                    point_variants[0][static_cast<size_t>(index)] = {static_cast<int64_t>(row),
                                                                     static_cast<int64_t>(col)};
                    point_variants[1][static_cast<size_t>(index)] = {-static_cast<int64_t>(row),
                                                                     static_cast<int64_t>(col)};
                    point_variants[2][static_cast<size_t>(index)] = {static_cast<int64_t>(row),
                                                                     -static_cast<int64_t>(col)};
                    point_variants[3][static_cast<size_t>(index)] = {-static_cast<int64_t>(row),
                                                                     -static_cast<int64_t>(col)};
                    break;
                }
            }
        }
    }

    const auto center = static_cast<int64_t>(a / 2);

    for (auto& variant : point_variants)
    {
        for (size_t rotation = 0; rotation < 4; ++rotation)
        {
            std::println("testing: {}", variant);

            std::array<std::pair<int64_t, int64_t>, 3> diffs{};
            for (size_t i = 0; i < 3; ++i)
                diffs[i] = {target_points[i].first - variant[i].first, target_points[i].second - variant[i].second};
            std::println("{}", diffs);
            if (diffs[0] == diffs[1] && diffs[1] == diffs[2])
                return std::format("{},{}", variant[3].first + diffs[0].first, variant[3].second + diffs[0].second);

            for (auto& [y, x] : variant)
            {
                const auto diff_y = center - y;
                const auto diff_x = center - x;

                y = center - diff_x;
                x = center + diff_y;
            }
        }
    }

    return "error";
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
