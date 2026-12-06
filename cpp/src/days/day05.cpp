#include "days.hpp"
#include "util.hpp"

#include <cstdint>
#include <limits>
#include <numeric>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace day05 {

using Value = uint64_t;
using ValueSet = std::set<Value>;

enum class Kind { Append, Multiply, Divide, Replace, Octal, Backspace };

struct Button {
    Kind kind;
    std::string appendDigits{};
    std::string findText{};
    std::string replaceWith{};
    Value operand = 0;
};

Button parseButton(const std::string& label) {
    if (label == "oct") return {.kind = Kind::Octal};
    if (label == "bksp") return {.kind = Kind::Backspace};
    if (label[0] == '*') return {.kind = Kind::Multiply, .operand = std::stoull(label.substr(1))};
    if (label[0] == '/') return {.kind = Kind::Divide, .operand = std::stoull(label.substr(1))};

    size_t arrow = label.find("->");
    if (arrow != std::string::npos) {
        return {.kind = Kind::Replace,
                .findText = label.substr(0, arrow),
                .replaceWith = label.substr(arrow + 2)};
    }
    return {.kind = Kind::Append, .appendDigits = label};
}

std::vector<std::string> buttonLabels(std::string_view input) {
    std::vector<std::string> labels;
    size_t open = 0;
    while ((open = input.find('[', open)) != std::string_view::npos) {
        size_t close = input.find(']', open);
        labels.emplace_back(input.substr(open + 1, close - open - 1));
        open = close + 1;
    }
    return labels;
}

std::vector<Button> parseButtons(std::string_view input) {
    std::vector<Button> buttons;
    for (const std::string& label : buttonLabels(input)) buttons.push_back(parseButton(label));
    return buttons;
}

Value digitsToValue(const std::string& digits) {
    Value value = 0;
    for (char digit : digits) value = value * 10 + (digit - '0');
    return value;
}

std::string replaceAll(std::string text, const std::string& from, const std::string& to) {
    for (size_t pos = 0; (pos = text.find(from, pos)) != std::string::npos; pos += to.size()) {
        text.replace(pos, from.size(), to);
    }
    return text;
}

std::string octalDigits(Value value) {
    std::string octal;
    do {
        octal.insert(octal.begin(), char('0' + value % 8));
        value /= 8;
    } while (value > 0);
    return octal;
}

Value appendDigits(Value value, const std::string& digits) {
    return digitsToValue(std::to_string(value) + digits);
}

Value replaceDigits(Value value, const std::string& from, const std::string& to) {
    return digitsToValue(replaceAll(std::to_string(value), from, to));
}

Value toOctal(Value value) {
    return digitsToValue(octalDigits(value));
}

Value backspace(Value value) {
    return value / 10;
}

Value press(Value value, const Button& button) {
    switch (button.kind) {
        case Kind::Append:    return appendDigits(value, button.appendDigits);
        case Kind::Multiply:  return value * button.operand;
        case Kind::Divide:    return value / button.operand;
        case Kind::Replace:   return replaceDigits(value, button.findText, button.replaceWith);
        case Kind::Octal:     return toOctal(value);
        case Kind::Backspace: return backspace(value);
    }
    return value;
}

constexpr int kUnlimitedPresses = std::numeric_limits<int>::max();
constexpr Value kNoScreenLimit = std::numeric_limits<Value>::max();
constexpr Value kFourDigitScreenLimit = 9999;

ValueSet pressEveryButton(const ValueSet& frontier, const std::vector<Button>& buttons,
                          Value screenLimit, ValueSet& seen) {
    ValueSet newlyReached;
    for (Value value : frontier) {
        for (const Button& button : buttons) {
            Value result = press(value, button);
            if (result > screenLimit) continue;
            if (seen.insert(result).second) newlyReached.insert(result);
        }
    }
    return newlyReached;
}

ValueSet reachable(const std::vector<Button>& buttons, int maxPresses, Value screenLimit) {
    ValueSet seen = {0};
    ValueSet frontier = {0};
    for (int presses = 0; presses < maxPresses && !frontier.empty(); ++presses) {
        frontier = pressEveryButton(frontier, buttons, screenLimit, seen);
    }
    return seen;
}

Value sumOf(const ValueSet& values) {
    return std::accumulate(values.begin(), values.end(), Value{0});
}

std::string part1(std::string_view input) {
    ValueSet values = reachable(parseButtons(input), 3, kNoScreenLimit);
    return std::to_string(sumOf(values));
}

std::string part2(std::string_view input) {
    ValueSet values = reachable(parseButtons(input), kUnlimitedPresses, kFourDigitScreenLimit);
    return std::to_string(sumOf(values));
}

}  // namespace day05
