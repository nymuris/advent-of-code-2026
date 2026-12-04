#include "days.hpp"
#include "util.hpp"

#include <string>
#include <string_view>

namespace day04 {


bool fitsPeriod(std::string_view barcode, size_t period) {
    std::string instructions(period, '?');
    for (size_t i = 0; i < barcode.size(); ++i) {
        char color = barcode[i];
        if (color == '?') continue;
        char& slot = instructions[i % period];
        if (slot == '?') slot = color;
        else if (slot != color) return false;
    }
    return true;
}

size_t fewestInstructions(std::string_view barcode) {
    for (size_t period = 1; period < barcode.size(); ++period) {
        if (fitsPeriod(barcode, period)) return period;
    }
    return barcode.size();
}

std::string part1(std::string_view input) {
    long long total = 0;
    for (std::string_view barcode : util::lines(input)) {
        if (barcode.empty()) continue;
        total += fewestInstructions(barcode);
    }
    return std::to_string(total);
}

std::string part2(std::string_view input) {
    std::string barcode;
    for (std::string_view line : util::lines(input)) barcode += line;
    return std::to_string(fewestInstructions(barcode));
}

}  // namespace day04
