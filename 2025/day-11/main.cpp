#include "io.hpp"
#include "run.hpp"
#include "string.hpp"
#include "tuple_hash.hpp" // IWYU pragma: keep - std::hash for std::tuple

#include <cstdint>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <vector>

using map_type = std::unordered_map<std::string, std::vector<std::string>>;

map_type read_input(std::string_view file_name)
{
    map_type map;
    for (const auto& line : mbq::read_lines(file_name))
    {
        const auto mapping = mbq::split(line, " ");

        auto connections =
            mapping | std::views::drop(1) |
            std::views::transform([](const std::string_view& view) { return std::string{view.data(), view.size()}; }) |
            std::ranges::to<std::vector>();

        map[{mapping[0].data(), mapping[0].size() - 1}] = std::move(connections);
        map["out"] = connections = {};
    }
    return map;
}

int64_t part_1_dfs(map_type& map, const std::string& name)
{
    if (name == "out")
        return 1;

    int64_t total = 0;
    auto& dest = map[name];
    for (const auto& new_name : dest)
        total += part_1_dfs(map, new_name);
    return total;
}

int64_t part_1()
{
    auto map = read_input(AOC_INPUT_FILE);
    return part_1_dfs(map, "you");
}

using cache_type = std::unordered_map<std::tuple<std::string, bool, bool>, int64_t>;

int64_t part_2_dfs(cache_type& cache, map_type& map, const std::string& name, const bool dac, const bool fft)
{
    const auto it = cache.find({name, dac, fft});
    if (it != cache.end())
        return it->second;

    if (name == "out" && dac && fft)
        return 1;

    int64_t total = 0;
    auto& dest = map[name];
    for (const auto& new_name : dest)
        total += part_2_dfs(cache, map, new_name, dac || name == "dac", fft || name == "fft");

    cache[{name, dac, fft}] = total;

    return total;
}

int64_t part_2()
{
    auto map = read_input(AOC_INPUT_FILE);
    cache_type cache;
    return part_2_dfs(cache, map, "svr", false, false);
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
