#pragma once

#include <format>

namespace mbq
{
    template <typename T>
    struct Point
    {
        T row;
        T col;
    };

    template <typename T>
    bool operator==(const Point<T>& lhs, const Point<T>& rhs)
    {
        return lhs.row == rhs.row && lhs.col == rhs.col;
    }

    template <typename T>
    Point<T> operator-(const Point<T>& lhs, const Point<T>& rhs)
    {
        return {lhs.row - rhs.row, lhs.col - rhs.col};
    }

    template <typename T>
    Point<T> operator-(const Point<T>& p)
    {
        return {-p.row, -p.col};
    }

    template <typename T>
    Point<T> operator+(const Point<T>& lhs, const Point<T>& rhs)
    {
        return {lhs.row + rhs.row, lhs.col + rhs.col};
    }

    template <typename T>
    Point<T> operator*(const Point<T>& lhs, T rhs)
    {
        return {lhs.row * rhs, lhs.col * rhs};
    }

    template <typename T>
    Point<T> operator/(const Point<T>& lhs, T rhs)
    {
        return {lhs.row / rhs, lhs.col / rhs};
    }
} // namespace mbq

template <typename T>
struct std::formatter<::mbq::Point<T>>
{
    constexpr auto parse(format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(const ::mbq::Point<T>& point, format_context& ctx) const
    {
        return std::format_to(ctx.out(), "{{{}, {}}}", point.row, point.col);
    }
};
