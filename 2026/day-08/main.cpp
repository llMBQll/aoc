#include "io.hpp"
#include "run.hpp"
#include "string.hpp"

#include <ranges>

std::string part_1()
{
    const auto lines = mbq::read_lines(AOC_INPUT_FILE) | std::ranges::to<std::vector>();

    const auto seed = lines[0].substr(lines[0].find(':') + 2);
    const auto start = mbq::from_string_view<size_t>(lines[1].substr(lines[1].find(':') + 2));
    const auto length = mbq::from_string_view<size_t>(lines[2].substr(lines[2].find(':') + 2));

    std::string password = seed;
    size_t step = 1;
    while (password.size() <= (start + length))
    {
        password.append_range(password.substr(step - 1, step) | std::views::reverse);
        ++step;
    }

    return password.substr(start - 1, length);
}

std::string part_2()
{
    const auto lines = mbq::read_lines(AOC_INPUT_FILE) | std::ranges::to<std::vector>();

    const auto seed = lines[0].substr(lines[0].find(':') + 2);
    const auto start = mbq::from_string_view<size_t>(lines[1].substr(lines[1].find(':') + 2)) + 100'000'000'000'000;
    const auto length = mbq::from_string_view<size_t>(lines[2].substr(lines[2].find(':') + 2));

    const auto size_at_step = [c = seed.size()](size_t step) { return c + step * (step + 1) / 2; };

    size_t final_step = 1;
    while (size_at_step(final_step) < start + length)
        ++final_step;

    const auto penultimate_size = size_at_step(final_step - 1);
    const auto offset = start - penultimate_size;

    std::string password = seed;
    size_t step = 1;
    while (password.size() <= offset + 2 * final_step)
    {
        password.append_range(password.substr(step - 1, step) | std::views::reverse);
        ++step;
    }

    return password.substr(final_step, final_step) | std::views::reverse | std::views::drop(offset) |
           std::views::take(length) | std::ranges::to<std::string>();
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
