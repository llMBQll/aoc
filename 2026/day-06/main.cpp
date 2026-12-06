#include "io.hpp"
#include "point.hpp"
#include "run.hpp"
#include "string.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <format>
#include <inplace_vector>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

using Point = mbq::Point<int64_t>;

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
    // Due to constraints we can only move in a stright line so we only check if we are not going back
    if (path.size() > 1 && path[path.size() - 2] == a)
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

std::vector<size_t> next_parallel_line(const grid_type& grid,
                                       const std::vector<size_t>& current_line,
                                       const std::vector<size_t>& previous_line)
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
        prev = std::exchange(current, next_parallel_line(grid, current, prev));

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

    const std::array<Point, 3> target_points = {
        Point{.row = 47, .col = 30},
        Point{.row = 29, .col = 59},
        Point{.row = 56, .col = 35},
    };

    std::array<std::array<Point, 4>, 4> point_variants;
    for (int64_t row = 0; row < static_cast<int64_t>(a); ++row)
    {
        for (const auto [sindex, id] : std::array<size_t, 4>{1, 2, 3, 2026} | std::views::enumerate)
        {
            const auto index = static_cast<size_t>(sindex);
            const auto it = std::ranges::find(current, id);
            if (it != current.end())
            {
                const auto col = it - current.begin();
                point_variants[0][index] = {.row = row, .col = col};
                point_variants[1][index] = {.row = -row, .col = col};
                point_variants[2][index] = {.row = row, .col = -col};
                point_variants[3][index] = {.row = -row, .col = -col};
            }
        }

        prev = std::exchange(current, next_parallel_line(grid, current, prev));
    }

    const Point center{static_cast<int64_t>(a / 2), static_cast<int64_t>(a / 2)};
    for (auto& variant : point_variants)
    {
        for (size_t rotation = 0; rotation < 4; ++rotation)
        {
            std::array<Point, 3> diffs{};
            for (size_t i = 0; i < 3; ++i)
                diffs[i] = target_points[i] - variant[i];
            if (diffs[0] == diffs[1] && diffs[1] == diffs[2])
                return std::format("{}", variant[3] + diffs[0]);

            for (auto& point : variant)
            {
                const auto diff = center - point;

                point.row = center.row - diff.col;
                point.col = center.col + diff.row;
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
