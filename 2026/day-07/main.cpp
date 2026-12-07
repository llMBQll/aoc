#include "io.hpp"
#include "point.hpp"
#include "run.hpp"
#include "string.hpp"

#include <cstdint>
#include <format>
#include <functional>
#include <memory>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <vector>

using Point = mbq::Point<int64_t>;

using map_t = std::unordered_map<std::string, std::function<Point()>>;
using cache_t = std::unordered_map<std::string, Point>;
using get_fn_t = std::function<Point()>;

std::unique_ptr<map_t> parse_input(std::string_view file)
{
    auto map = std::make_unique<map_t>();

    for (const auto& line : mbq::read_lines(file))
    {
        const auto parts = mbq::split(line, " ");
        const std::string name{parts[0]};
        const auto op = parts[2];

        if (op == "at")
        {
            const auto point_parts = mbq::split_convert<int64_t>(parts[3], ",");
            Point at{.row = point_parts[0], .col = point_parts[1]};

            (*map)[name] = [name, at]() {
                std::println("[{}] = {}", name, at);

                return at;
            };
        }
        else if (op == "between")
        {
            std::string a{parts[3]};
            std::string b{parts[5]};

            (*map)[name] = [map = map.get(), name, a, b, cached = std::optional<Point>{}]() mutable {
                std::println("[{}] = ([{}] + [{}]) / 2", name, a, b);

                if (cached)
                    return *cached;
                const auto res = ((*map)[a]() + (*map)[b]()) / int64_t{2};
                cached = res;
                return res;
            };
        }
        else /* from */
        {
            const auto point_parts = mbq::split_convert<int64_t>(parts[2], ",");
            Point diff{.row = point_parts[0], .col = point_parts[1]};

            std::string from{parts[4]};

            (*map)[name] = [map = map.get(), name, diff, from, cached = std::optional<Point>{}]() mutable {
                std::println("[{}] = [{}] + {}", name, from, diff);

                if (cached)
                    return *cached;
                const auto res = (*map)[from]() + diff;
                cached = res;
                return res;
            };
        }
    }

    return map;
}

std::string part_1()
{
    auto grid = parse_input(AOC_INPUT_FILE);
    const auto res = (*grid)["SHOVEL"]();
    return std::format("{}", res);
}

std::string part_2()
{
    auto grid = parse_input(AOC_INPUT_FILE);
    const auto res = (*grid)["X"]();
    return std::format("{}", res);
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
