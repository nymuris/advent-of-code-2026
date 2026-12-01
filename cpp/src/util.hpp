#pragma once
#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace util {

inline std::vector<std::string_view> lines(std::string_view s) {
    std::vector<std::string_view> out;
    while (!s.empty()) {
        auto nl = s.find('\n');
        auto line = s.substr(0, nl);
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        out.push_back(line);
        if (nl == std::string_view::npos) break;
        s.remove_prefix(nl + 1);
    }
    return out;
}

// All signed integers appearing anywhere in `s`.
inline std::vector<int64_t> ints(std::string_view s) {
    std::vector<int64_t> out;
    for (size_t i = 0; i < s.size();) {
        bool neg = s[i] == '-' && i + 1 < s.size() && std::isdigit((unsigned char)s[i + 1]);
        if (std::isdigit((unsigned char)s[i]) || neg) {
            size_t start = i++;
            while (i < s.size() && std::isdigit((unsigned char)s[i])) ++i;
            out.push_back(std::stoll(std::string(s.substr(start, i - start))));
        } else {
            ++i;
        }
    }
    return out;
}

// Input as a grid of chars, one row per line.
inline std::vector<std::string> grid(std::string_view s) {
    std::vector<std::string> out;
    for (auto l : lines(s)) out.emplace_back(l);
    return out;
}

}  // namespace util
