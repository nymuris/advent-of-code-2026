#include "days.hpp"
#include "util.hpp"

#include <algorithm>
#include <string>

namespace day02 {
namespace {

constexpr std::string_view kWaypoints = "roygbv";
constexpr int kLoopSize = static_cast<int>(kWaypoints.size());

int position(char waypoint) {
    return static_cast<int>(kWaypoints.find(waypoint));
}


int steps(char from, char to) {
    int d = (position(to) - position(from) + kLoopSize) % kLoopSize;
    return d == 0 ? kLoopSize : d;
}

struct Walker {
    char at = 'r';
    long long total = 0;

    void visit(char next) {
        total += steps(at, next);
        at = next;
    }
};

}  

std::string part1(std::string_view input) {
    Walker walker;
    for (auto program : util::lines(input)) {
        for (char instruction : program) walker.visit(instruction);
    }
    return std::to_string(walker.total);
}

std::string part2(std::string_view input) {
    auto backwards_from_r = [](char a, char b) {
        return (kLoopSize - position(a)) % kLoopSize < (kLoopSize - position(b)) % kLoopSize;
    };

    Walker walker;
    for (auto program : util::lines(input)) {
        std::string sorted(program);
        std::sort(sorted.begin(), sorted.end(), backwards_from_r);
        for (char instruction : sorted) walker.visit(instruction);
    }
    return std::to_string(walker.total);
}

}  
