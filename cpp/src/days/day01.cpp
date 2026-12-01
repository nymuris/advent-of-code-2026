#include "days.hpp"
#include "util.hpp"
#include <charconv>
#include <algorithm>
#include <unordered_map>

namespace day01 {

std::string part1(std::string_view input) {
    std::unordered_map<long long, int> counts;

    for (auto line : util::lines(input)) {
        if (line.empty()) continue;
        long long v = 0;
        auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), v);
        if (ec != std::errc()) return "Not a number";
        counts[v]++;
    }

    if (counts.size() < 3) return "Need at least 3 distinct numbers";

    std::vector<std::pair<long long, int>> items(counts.begin(), counts.end());  

    std::partial_sort(items.begin(), items.begin() + 3, items.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;  
            return a.first > b.first;                              
        });

    return std::to_string(items[0].first * items[1].first * items[2].first);
}

std::string part2(std::string_view input) {
    std::unordered_map<long long, int> counts;

    for (auto line : util::lines(input)) {
        if (line.empty()) continue;
        long long v = 0;
        auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), v);
        if (ec != std::errc()) return "Not a number";
        counts[v]++;
    }

    if (counts.size() < 3) return "Need at least 3 distinct numbers";

    std::vector<std::pair<long long, int>> items(counts.begin(), counts.end());  

    std::partial_sort(items.begin(), items.begin() + 3, items.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second < b.second;  
            return a.first < b.first;                              
        });

    return std::to_string(items[0].first * items[1].first * items[2].first);
}

}  
