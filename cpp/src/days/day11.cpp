#include "days.hpp"
#include "util.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace day11 {

constexpr std::string_view kAssignmentPrefix = "acc = ";
constexpr std::string_view kAdditionPrefix = "acc = acc + ";
constexpr std::string_view kSubtractionSuffix = " - acc";
constexpr std::string_view kConditionMarker = " if acc ";
constexpr int64_t kItemNumber = 2026;
constexpr int64_t kLowest = std::numeric_limits<int64_t>::min();
constexpr int64_t kHighest = std::numeric_limits<int64_t>::max();

struct Conditional {
    bool isGreater;
    int64_t toCompareWith;
};

struct Instruction {
    int64_t num;
    bool isAddition;
    std::optional<Conditional> condition;
};

int64_t toInt64(std::string_view text) {
    int64_t value = 0;
    auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (ec != std::errc{} || ptr != text.data() + text.size()) {
        throw std::invalid_argument("not a number: " + std::string(text));
    }
    return value;
}

Instruction parseInstruction(std::string_view expression) {
    if (expression.starts_with(kAdditionPrefix)) {
        expression.remove_prefix(kAdditionPrefix.size());
        return Instruction{.num = toInt64(expression), .isAddition = true, .condition = std::nullopt};
    }
    if (expression.starts_with(kAssignmentPrefix) && expression.ends_with(kSubtractionSuffix)) {
        expression.remove_prefix(kAssignmentPrefix.size());
        expression.remove_suffix(kSubtractionSuffix.size());
        return Instruction{.num = toInt64(expression), .isAddition = false, .condition = std::nullopt};
    }
    throw std::invalid_argument("bad instruction: " + std::string(expression));
}

Conditional parseConditional(std::string_view condition) {
    char comparison = condition.front();
    if (comparison != '<' && comparison != '>') {
        throw std::invalid_argument("bad comparison: " + std::string(condition));
    }
    condition.remove_prefix(2);
    return Conditional{.isGreater = comparison == '>', .toCompareWith = toInt64(condition)};
}

std::vector<Instruction> parseInstructions(std::string_view input) {
    std::vector<Instruction> instructions;
    for (std::string_view line : util::lines(input)) {
        if (line.empty()) {
            continue;
        }
        size_t pos = line.find(kConditionMarker);
        Instruction instruction = parseInstruction(line.substr(0, pos));
        if (pos != std::string_view::npos) {
            instruction.condition = parseConditional(line.substr(pos + kConditionMarker.size()));
        }
        instructions.push_back(instruction);
    }
    return instructions;
}

bool conditionHolds(const std::optional<Conditional>& condition, int64_t accumulator) {
    if (!condition.has_value()) {
        return true;
    }
    if (condition->isGreater) {
        return accumulator > condition->toCompareWith;
    }
    return accumulator < condition->toCompareWith;
}

int64_t applied(const Instruction& instruction, int64_t accumulator) {
    if (instruction.isAddition) {
        return accumulator + instruction.num;
    }
    return instruction.num - accumulator;
}

int64_t runInstructions(const std::vector<Instruction>& instructions, int64_t startValue) {
    int64_t accumulator = startValue;
    for (const Instruction& instruction : instructions) {
        if (!conditionHolds(instruction.condition, accumulator)) {
            continue;
        }
        accumulator = applied(instruction, accumulator);
    }
    return accumulator;
}

std::string part1(std::string_view input) {
    std::vector<Instruction> instructions = parseInstructions(input);
    return std::to_string(runInstructions(instructions, kItemNumber));
}

struct Range {
    int64_t low;
    int64_t high;
};

Range valuesWhereConditionHolds(const Conditional& condition) {
    if (condition.isGreater) {
        return Range{.low = condition.toCompareWith + 1, .high = kHighest};
    }
    return Range{.low = kLowest, .high = condition.toCompareWith - 1};
}

Range valuesWhereConditionFails(const Conditional& condition) {
    if (condition.isGreater) {
        return Range{.low = kLowest, .high = condition.toCompareWith};
    }
    return Range{.low = condition.toCompareWith, .high = kHighest};
}

std::optional<Range> intersection(Range first, Range second) {
    Range overlap{.low = std::max(first.low, second.low), .high = std::min(first.high, second.high)};
    if (overlap.low > overlap.high) {
        return std::nullopt;
    }
    return overlap;
}

Range undone(const Instruction& instruction, Range valuesAfter) {
    if (instruction.isAddition) {
        return Range{.low = valuesAfter.low - instruction.num, .high = valuesAfter.high - instruction.num};
    }
    return Range{.low = instruction.num - valuesAfter.high, .high = instruction.num - valuesAfter.low};
}

std::vector<Range> merged(std::vector<Range> ranges) {
    std::ranges::sort(ranges, [](Range first, Range second) { return first.low < second.low; });
    std::vector<Range> result;
    for (Range range : ranges) {
        if (!result.empty() && range.low <= result.back().high + 1) {
            result.back().high = std::max(result.back().high, range.high);
            continue;
        }
        result.push_back(range);
    }
    return result;
}

std::vector<Range> valuesBefore(const Instruction& instruction, const std::vector<Range>& valuesAfter) {
    std::vector<Range> before;
    if (!instruction.condition.has_value()) {
        for (Range range : valuesAfter) {
            before.push_back(undone(instruction, range));
        }
        return merged(before);
    }

    Range holds = valuesWhereConditionHolds(*instruction.condition);
    Range fails = valuesWhereConditionFails(*instruction.condition);
    for (Range range : valuesAfter) {
        if (std::optional<Range> ran = intersection(undone(instruction, range), holds)) {
            before.push_back(*ran);
        }
        if (std::optional<Range> skipped = intersection(range, fails)) {
            before.push_back(*skipped);
        }
    }
    return merged(before);
}

int64_t countValues(const std::vector<Range>& ranges) {
    int64_t count = 0;
    for (Range range : ranges) {
        count += range.high - range.low + 1;
    }
    return count;
}

std::string part2(std::string_view input) {
    std::vector<Instruction> instructions = parseInstructions(input);
    std::vector<Range> possibleValues = {Range{.low = kItemNumber, .high = kItemNumber}};
    for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
        possibleValues = valuesBefore(*it, possibleValues);
    }
    return std::to_string(countValues(possibleValues));
}

}  // namespace day11
