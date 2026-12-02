#pragma once

#include <cstddef>

template <typename ...Types>
class Variant {
public:

    static constexpr std::size_t = sizeof...(Types);
    Variant()
};
