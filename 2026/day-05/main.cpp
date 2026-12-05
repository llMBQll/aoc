#include "io.hpp"
#include "run.hpp"
#include "string.hpp"

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

std::string calculate(const std::string& value, const std::string_view button)
{
    if (button == "[oct]")
    {
        auto num = mbq::from_string_view<size_t>(value);
        if (num == 0)
            return "0";

        std::string oct;
        while (num)
        {
            oct = static_cast<char>(num % 8 + '0') + oct;
            num /= 8;
        }

        // Limit length to 4
        if (oct.size() > 4)
            return value;
        return oct;
    }
    if (button == "[bksp]")
    {
        if (value.size() <= 1)
            return "0";
        return value.substr(0, value.size() - 1);
    }
    if (button[1] == '*') /* [*A] */
    {
        auto num = mbq::from_string_view<size_t>(value);
        num *= static_cast<size_t>(button[2] - '0');

        // Limit length to 4
        if (num >= 10'000)
            return value;

        return std::to_string(num);
    }
    if (button[1] == '/') /* [/A] */
    {
        auto num = mbq::from_string_view<size_t>(value);
        num /= static_cast<size_t>(button[2] - '0');
        return std::to_string(num);
    }
    if (button[2] == '-') /* [A->B] */
    {
        return value |
               std::views::transform([from = button[1], to = button[4]](const char c) { return c == from ? to : c; }) |
               std::ranges::to<std::string>();
    }
    /* [A] */
    if (value == "0")
        return {button[1]};
    // Limit length to 4
    if (value.size() == 4)
        return value;
    return value + button[1];
}

void part_1_find(const std::vector<std::string_view>& buttons,
                 std::unordered_set<std::string>& result,
                 const std::string value = "0",
                 const size_t depth = 0)
{
    if (depth == 3)
        return;

    for (const auto& button : buttons)
    {
        std::string new_value = calculate(value, button);
        part_1_find(buttons, result, new_value, depth + 1);
        result.insert(std::move(new_value));
    }
}

size_t part_1()
{
    const auto line = *mbq::read_lines(AOC_INPUT_FILE).begin();
    const auto buttons = mbq::split(line, " ");

    std::unordered_set<std::string> result;
    part_1_find(buttons, result);

    return std::ranges::fold_left(
        result, 0, [](const size_t sum, const std::string& val) { return sum + mbq::from_string_view<size_t>(val); });
}

void part_2_find(const std::vector<std::string_view>& buttons,
                 std::unordered_set<std::string>& result,
                 const std::string value = "0")
{
    for (const auto& button : buttons)
    {
        std::string new_value = calculate(value, button);
        if (const auto [_, inserted] = result.insert(new_value); !inserted)
            continue;
        part_2_find(buttons, result, new_value);
    }
}

size_t part_2()
{
    const auto line = *mbq::read_lines(AOC_INPUT_FILE).begin();
    const auto buttons = mbq::split(line, " ");

    std::unordered_set<std::string> result;
    part_2_find(buttons, result);

    return std::ranges::fold_left(
        result, 0, [](const size_t sum, const std::string& val) { return sum + mbq::from_string_view<size_t>(val); });
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
