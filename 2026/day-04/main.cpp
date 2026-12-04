#include "io.hpp"
#include "run.hpp"

#include <ranges>
#include <string>

bool valid_sequence(const auto& barcode, size_t sequence_size)
{
    std::string sequence(sequence_size, '?');

    for (size_t i = 0; i < barcode.size(); ++i)
    {
        const char& barcode_digit = barcode[i];
        char& sequence_digit = sequence[i % sequence.size()];

        if (barcode_digit == '?' || barcode_digit == sequence_digit)
        {
            continue;
        }

        if (sequence_digit == '?')
        {
            sequence_digit = barcode_digit;
            continue;
        }

        return false;
    }

    return true;
}

size_t part_1()
{
    size_t total = 0;
    for (const auto& barcode : mbq::read_lines(AOC_INPUT_FILE))
    {
        for (size_t size = 1; size <= barcode.size(); ++size)
        {
            if (valid_sequence(barcode, size))
            {
                total += size;
                break;
            }
        }
    }

    return total;
}

size_t part_2()
{
    size_t total = 0;

    const auto barcode = mbq::read_lines(AOC_INPUT_FILE) | std::views::join | std::ranges::to<std::string>();
    for (size_t size = 1; size <= barcode.size(); ++size)
    {
        if (valid_sequence(barcode, size))
        {
            total += size;
            break;
        }
    }

    return total;
}

int main()
{
    mbq::run("Part 1", part_1);
    mbq::run("Part 2", part_2);
}
