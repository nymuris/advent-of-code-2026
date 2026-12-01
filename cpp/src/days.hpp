#pragma once
#include <string>
#include <string_view>

// List of all days; add a new X(nn) here (and src/days/daynn.cpp) to register a day.
#define AOC_DAYS(X) X(01) X(02) X(03) X(04) X(05) X(06) X(07) X(08) X(09) X(10) X(11) X(12)

#define AOC_DECLARE_DAY(n)                      \
    namespace day##n {                          \
    std::string part1(std::string_view input);  \
    std::string part2(std::string_view input);  \
    }

AOC_DAYS(AOC_DECLARE_DAY)
