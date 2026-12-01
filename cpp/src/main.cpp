#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "days.hpp"

namespace fs = std::filesystem;
using Solver = std::string (*)(std::string_view);
struct Day {
    Solver p1, p2;
};

#define AOC_ENTRY(n) {day##n::part1, day##n::part2},
static const Day DAYS[] = {AOC_DAYS(AOC_ENTRY)};
constexpr int NUM_DAYS = sizeof(DAYS) / sizeof(DAYS[0]);

static fs::path input_path(int day, int part) {
    fs::path dir = AOC_INPUT_DIR;
    auto name = [&](int p) {
        return "day" + std::to_string(day) + "_problem" + std::to_string(p) + ".txt";
    };
    if (fs::exists(dir / name(part))) return dir / name(part);
    // Part 2 usually shares part 1's input.
    return dir / name(1);
}

static int run(int day, int part, const char* override_path) {
    fs::path path = override_path ? fs::path(override_path) : input_path(day, part);
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        std::cerr << "can't read " << path.string() << "\n";
        return 1;
    }
    std::stringstream ss;
    ss << f.rdbuf();
    std::string input = ss.str();

    Solver solver = part == 1 ? DAYS[day - 1].p1 : DAYS[day - 1].p2;
    auto start = std::chrono::steady_clock::now();
    std::string answer = solver(input);
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(
                  std::chrono::steady_clock::now() - start)
                  .count();
    std::printf("day %d part %d: %s  (%.2fms)\n", day, part, answer.c_str(), us / 1000.0);
    return 0;
}

int main(int argc, char** argv) {
    const char* usage = "usage: aoc2026 <day> [part] [input-file]\n";
    if (argc < 2) {
        std::cerr << usage;
        return 1;
    }
    int day = std::atoi(argv[1]);
    int part = argc >= 3 ? std::atoi(argv[2]) : 0;
    const char* path = argc >= 4 ? argv[3] : nullptr;
    if (day < 1 || day > NUM_DAYS || part < 0 || part > 2) {
        std::cerr << usage;
        return 1;
    }
    if (part) return run(day, part, path);
    return run(day, 1, path) | run(day, 2, path);
}
