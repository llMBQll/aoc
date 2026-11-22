#pragma once

#include <fstream>
#include <generator>
#include <print>
#include <string>

namespace mbq
{
    inline std::generator<std::string> read_lines(std::string_view file_name)
    {
        std::ifstream file(file_name.data());
        if (!file)
        {
            std::println(stderr, "{} not open", file_name);
            std::exit(1);
        }

        std::string line;
        while (std::getline(file, line))
        {
            co_yield line;
        }
    }
} // namespace mbq
