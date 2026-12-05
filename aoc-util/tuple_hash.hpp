#pragma once

#include <tuple>
#include <utility>

template <>
struct std::hash<std::tuple<>>
{
    std::size_t operator()(const std::tuple<>) const noexcept
    {
        return 0;
    }
};

template <typename Head, typename... Tail>
struct std::hash<std::tuple<Head, Tail...>>
{
    std::size_t operator()(const std::tuple<Head, Tail...>& t) const noexcept
    {
        // Tuple hashing from https://stackoverflow.com/a/7115547
        // Converted to a general tuple solution

        size_t h = std::hash<Head>{}(std::get<0>(t));
        [&]<size_t... I>(std::index_sequence<I...>) {
            ((h ^= std::hash<Tail>{}(std::get<I + 1>(t)) + 0x9e3779b9 + (h << 6) + (h >> 2)), ...);
        }(std::make_index_sequence<sizeof...(Tail)>{});
        return h;
    }
};
