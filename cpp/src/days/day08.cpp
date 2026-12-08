#include "days.hpp"
#include "util.hpp"

#include <charconv>
#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>

namespace day08 {

struct Puzzle {
    std::string seed;
    size_t passwordStart = 0;
    size_t passwordLength = 0;
};

constexpr std::string_view kSeedLabel = "Seed: ";
constexpr std::string_view kStartLabel = "Password start: ";
constexpr std::string_view kLengthLabel = "Password length: ";
constexpr std::string_view kLineEnd = "\r\n";

size_t toSize(std::string_view text) {
    size_t value = 0;
    std::from_chars(text.data(), text.data() + text.size(), value);
    return value;
}

std::string_view valueAfter(std::string_view input, std::string_view label) {
    size_t start = input.find(label);
    if (start == std::string_view::npos) return {};
    std::string_view rest = input.substr(start + label.size());
    return rest.substr(0, rest.find_first_of(kLineEnd));
}

Puzzle parsePuzzle(std::string_view input) {
    return {
        .seed = std::string(valueAfter(input, kSeedLabel)),
        .passwordStart = toSize(valueAfter(input, kStartLabel)),
        .passwordLength = toSize(valueAfter(input, kLengthLabel)),
    };
}

constexpr uint64_t kStartShift = 100000000000000;

uint64_t triangle(uint64_t n) { return n * (n + 1) / 2; }

uint64_t exactSqrt(uint64_t value) {
    uint64_t root = static_cast<uint64_t>(std::sqrt(static_cast<double>(value)));
    while (root * root > value) --root;
    while ((root + 1) * (root + 1) <= value) ++root;
    return root;
}

uint64_t stepsFinishedBefore(uint64_t appendedIndex) {
    return (exactSqrt(8 * appendedIndex + 1) - 1) / 2;
}

uint64_t copiedFrom(uint64_t seedLength, uint64_t index) {
    uint64_t appendedIndex = index - seedLength;
    uint64_t finishedSteps = stepsFinishedBefore(appendedIndex);
    uint64_t step = finishedSteps + 1;
    uint64_t offsetInBlock = appendedIndex - triangle(finishedSteps);
    return (step - 1) + (step - 1 - offsetInBlock);
}

char letterAt(const std::string& seed, uint64_t index) {
    while (index >= seed.size()) index = copiedFrom(seed.size(), index);
    return seed[index];
}

std::string readPassword(const std::string& seed, uint64_t firstLetter, uint64_t length) {
    std::string password;
    for (uint64_t i = 0; i < length; ++i) password += letterAt(seed, firstLetter - 1 + i);
    return password;
}

std::string part1(std::string_view input) {
    Puzzle puzzle = parsePuzzle(input);
    return readPassword(puzzle.seed, puzzle.passwordStart, puzzle.passwordLength);
}

std::string part2(std::string_view input) {
    Puzzle puzzle = parsePuzzle(input);
    return readPassword(puzzle.seed, puzzle.passwordStart + kStartShift, puzzle.passwordLength);
}

}  // namespace day08
