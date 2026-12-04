#include "io.hpp"
#include "run.hpp"

#include <cstdint>
#include <ranges>

size_t part_1()
{
    const auto forest = mbq::read_lines(AOC_INPUT_FILE) | std::ranges::to<std::vector>();
    const size_t rows = forest.size();
    const size_t cols = forest[0].size();

    size_t count = 0;
    for (size_t row = 0; row + 1 < rows; ++row)
    {
        for (size_t col = 0; col + 1 < cols; ++col)
        {
            if (forest[row][col] != '#')
                continue;

            for (size_t len = 1; row + len < rows && col + len < cols; ++len)
            {
                if (forest[row][col + len] == '#' && forest[row + len][col] == '#' &&
                    forest[row + len][col + len] == '#')
                {
                    ++count;
                }
            }
        }
    }
    return count;
}

size_t part_2()
{
    const auto forest = mbq::read_lines(AOC_INPUT_FILE) | std::ranges::to<std::vector>();
    const auto rows = static_cast<int64_t>(forest.size());
    const auto cols = static_cast<int64_t>(forest[0].size());

    const auto get_value = [rows, cols, &forest](int64_t row, int64_t col) -> char {
        if (row < 0 || row >= rows || col < 0 || col >= cols)
            return '\0';
        return forest[static_cast<size_t>(row)][static_cast<size_t>(col)];
    };

    size_t count = 0;
    for (int64_t row = 0; row + 1 < rows; ++row)
    {
        for (int64_t col = 0; col + 1 < cols; ++col)
        {
            if (forest[static_cast<size_t>(row)][static_cast<size_t>(col)] != '#')
                continue;

            for (int64_t i = 1; row + i < rows; ++i)
            {
                for (int64_t j = 0; j < i; ++j)
                {
                    /*  Coordinates:
                     *   A B
                     *   D C
                     */

                    const char b = get_value(row + j, col + i - j);
                    const char c = get_value(row + i - j, col - j);
                    const char d = get_value(row + i, col + i - 2 * j);
                    if (b == '#' && c == '#' && d == '#')
                        ++count;
                }
            }
        }
    }
    return count;
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
