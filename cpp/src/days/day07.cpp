#include "days.hpp"
#include "util.hpp"

#include <cstdint>
#include <numeric>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

namespace day07 {

struct Point {
    int x = 0;
    int y = 0;
};

Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }

Point midpoint(Point a, Point b) { return {(a.x + b.x) / 2, (a.y + b.y) / 2}; }

struct At {
    Point point;
};

struct Offset {
    std::string from;
    Point delta;
};

struct Between {
    std::string first;
    std::string second;
};

using Rule = std::variant<At, Offset, Between>;
using Rules = std::unordered_map<std::string, std::vector<Rule>>;
using Located = std::unordered_map<std::string, Point>;

template <class... Handlers>
struct Overloaded : Handlers... {
    using Handlers::operator()...;
};

constexpr std::string_view kIs = " is ";
constexpr std::string_view kAt = "at ";
constexpr std::string_view kFrom = " from ";
constexpr std::string_view kBetween = "between ";
constexpr std::string_view kAnd = " and ";
constexpr std::string_view kShovel = "SHOVEL";
constexpr std::string_view kGiantX = "X";

Point parsePoint(std::string_view text) {
    auto numbers = util::ints(text);
    return {static_cast<int>(numbers[0]), static_cast<int>(numbers[1])};
}

Rule parseRule(std::string_view description) {
    if (description.starts_with(kAt)) return At{parsePoint(description.substr(kAt.size()))};

    if (description.starts_with(kBetween)) {
        std::string_view names = description.substr(kBetween.size());
        size_t and_ = names.find(kAnd);
        return Between{std::string(names.substr(0, and_)),
                       std::string(names.substr(and_ + kAnd.size()))};
    }

    size_t from = description.find(kFrom);
    return Offset{std::string(description.substr(from + kFrom.size())),
                  parsePoint(description.substr(0, from))};
}

Rules parseRules(std::string_view input) {
    Rules rules;
    for (std::string_view line : util::lines(input)) {
        size_t is = line.find(kIs);
        if (is == std::string_view::npos) continue;
        rules[std::string(line.substr(0, is))].push_back(parseRule(line.substr(is + kIs.size())));
    }
    return rules;
}

Point locate(const std::string& name, const Rules& rules, Located& located) {
    if (auto known = located.find(name); known != located.end()) return known->second;

    Point point = std::visit(
        Overloaded{
            [](const At& at) { return at.point; },
            [&](const Offset& offset) { return locate(offset.from, rules, located) + offset.delta; },
            [&](const Between& between) {
                return midpoint(locate(between.first, rules, located),
                                locate(between.second, rules, located));
            },
        },
        rules.at(name).front());

    located[name] = point;
    return point;
}

std::string formatPoint(Point p) {
    return std::to_string(p.x) + "," + std::to_string(p.y);
}

std::string part1(std::string_view input) {
    Located located;
    return formatPoint(locate(std::string(kShovel), parseRules(input), located));
}

struct Fraction {
    int64_t numerator = 0;
    int64_t denominator = 1;
};

Fraction reduced(int64_t numerator, int64_t denominator) {
    if (denominator < 0) {
        numerator = -numerator;
        denominator = -denominator;
    }
    int64_t divisor = std::gcd(numerator, denominator);
    if (divisor == 0) return {};
    return {numerator / divisor, denominator / divisor};
}

Fraction operator+(Fraction a, Fraction b) {
    return reduced(a.numerator * b.denominator + b.numerator * a.denominator,
                   a.denominator * b.denominator);
}

Fraction operator-(Fraction a, Fraction b) {
    return a + Fraction{-b.numerator, b.denominator};
}

Fraction operator*(Fraction a, Fraction b) {
    return reduced(a.numerator * b.numerator, a.denominator * b.denominator);
}

Fraction operator/(Fraction a, Fraction b) {
    return reduced(a.numerator * b.denominator, a.denominator * b.numerator);
}

bool isZero(Fraction f) { return f.numerator == 0; }

bool isWhole(Fraction f) { return f.denominator == 1; }

struct FractionPoint {
    Fraction x;
    Fraction y;
};

FractionPoint toFractionPoint(Point p) { return {{p.x, 1}, {p.y, 1}}; }

using Terms = std::unordered_map<std::string, Fraction>;

struct Equation {
    Terms terms;
    FractionPoint equals;
};

using Pivots = std::unordered_map<std::string, Equation>;

void addTerm(Equation& equation, const std::string& name, Fraction coefficient) {
    Fraction sum = equation.terms[name] + coefficient;
    if (isZero(sum)) {
        equation.terms.erase(name);
    } else {
        equation.terms[name] = sum;
    }
}

Equation toEquation(const std::string& name, const Rule& rule) {
    Equation equation;
    std::visit(Overloaded{
                   [&](const At& at) {
                       addTerm(equation, name, {1, 1});
                       equation.equals = toFractionPoint(at.point);
                   },
                   [&](const Offset& offset) {
                       addTerm(equation, name, {1, 1});
                       addTerm(equation, offset.from, {-1, 1});
                       equation.equals = toFractionPoint(offset.delta);
                   },
                   [&](const Between& between) {
                       addTerm(equation, name, {2, 1});
                       addTerm(equation, between.first, {-1, 1});
                       addTerm(equation, between.second, {-1, 1});
                   },
               },
               rule);
    return equation;
}

std::vector<Equation> equationsFrom(const Rules& rules) {
    std::vector<Equation> equations;
    for (const auto& [name, definitions] : rules) {
        for (const Rule& rule : definitions) equations.push_back(toEquation(name, rule));
    }
    return equations;
}

void subtractMultiple(Equation& target, const Equation& source, Fraction factor) {
    for (const auto& [name, coefficient] : source.terms) {
        addTerm(target, name, Fraction{0, 1} - factor * coefficient);
    }
    target.equals.x = target.equals.x - factor * source.equals.x;
    target.equals.y = target.equals.y - factor * source.equals.y;
}

void eliminateKnownPivots(Equation& equation, const Pivots& pivots) {
    std::vector<std::string> pivotNames;
    for (const auto& [name, coefficient] : equation.terms) {
        if (pivots.contains(name)) pivotNames.push_back(name);
    }
    for (const std::string& name : pivotNames) {
        subtractMultiple(equation, pivots.at(name), equation.terms.at(name));
    }
}

void scaleToOne(Equation& equation, const std::string& name) {
    Fraction coefficient = equation.terms.at(name);
    for (auto& [other, value] : equation.terms) value = value / coefficient;
    equation.equals.x = equation.equals.x / coefficient;
    equation.equals.y = equation.equals.y / coefficient;
}

void substituteIntoPivots(Pivots& pivots, const std::string& name, const Equation& solved) {
    for (auto& [pivotName, pivot] : pivots) {
        if (auto found = pivot.terms.find(name); found != pivot.terms.end()) {
            subtractMultiple(pivot, solved, found->second);
        }
    }
}

Pivots solve(std::vector<Equation> equations) {
    Pivots pivots;
    for (Equation& equation : equations) {
        eliminateKnownPivots(equation, pivots);
        if (equation.terms.empty()) continue;

        std::string name = equation.terms.begin()->first;
        scaleToOne(equation, name);
        substituteIntoPivots(pivots, name, equation);
        pivots.emplace(name, std::move(equation));
    }
    return pivots;
}

std::optional<Point> determinedPoint(const Pivots& pivots, const std::string& name) {
    auto found = pivots.find(name);
    if (found == pivots.end() || found->second.terms.size() != 1) return std::nullopt;

    const FractionPoint& value = found->second.equals;
    if (!isWhole(value.x) || !isWhole(value.y)) return std::nullopt;
    return Point{static_cast<int>(value.x.numerator), static_cast<int>(value.y.numerator)};
}

std::string part2(std::string_view input) {
    Pivots pivots = solve(equationsFrom(parseRules(input)));
    std::optional<Point> giantX = determinedPoint(pivots, std::string(kGiantX));
    return giantX ? formatPoint(*giantX) : "X is not determined";
}

}  // namespace day07
