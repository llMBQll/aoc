#include "io.hpp"
#include "run.hpp"

#include <array>
#include <cstdint>
#include <ranges>
#include <string>

std::generator<std::string> permutations()
{
    const auto tranformed = [](const std::string& s) -> std::string {
        constexpr static std::array<char, 6> lookup{'r', 'o', 'y', 'g', 'b', 'v'};
        auto t = s;
        for (auto& c : t)
            c = lookup[c - '0'];
        return t;
    };

    std::string p{"0"};
    co_yield tranformed(p);

    while (true)
    {
        size_t len = p.size();
        ++p[len - 1];

        bool carry = false;
        for (size_t i = len; i != 0; --i)
        {
            if (carry)
                ++p[i - 1];

            carry = false;
            if (p[i - 1] == '6')
            {
                p[i - 1] = '0';
                carry = true;
            }
        }
        if (carry)
            p = '0' + p;

        co_yield tranformed(p);
    }
}

int64_t part_1()
{
    int64_t total = 0;
    for (const auto& barcode : mbq::read_lines(AOC_INPUT_FILE))
    {
        for (const auto& sequence : permutations())
        {
            bool found = true;
            for (size_t i = 0; i < barcode.size(); ++i)
            {
                if (barcode[i] != '?' && barcode[i] != sequence[i % sequence.size()])
                {
                    found = false;
                    break;
                }
            }
            if (found)
            {
                total += sequence.size();
                break;
            }
        }
    }

    return total;
}

int64_t part_2()
{
    int64_t total = 0;

    const auto barcode = mbq::read_lines(AOC_INPUT_FILE) | std::views::join | std::ranges::to<std::string>();
    for (const auto& sequence : permutations())
    {
        bool found = true;
        for (size_t i = 0; i < barcode.size(); ++i)
        {
            if (barcode[i] != '?' && barcode[i] != sequence[i % sequence.size()])
            {
                found = false;
                break;
            }
        }
        if (found)
        {
            total += sequence.size();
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
