# Advent of Code 2026 — C++

```
inputs/            puzzle inputs (gitignored): dayN_problemP.txt
cpp/src/days/      day01.cpp … day12.cpp
```

Each day implements `part1` / `part2`, taking the raw input and returning the answer as a string.
If `dayN_problem2.txt` doesn't exist, part 2 falls back to `dayN_problem1.txt`.

## C++ (C++20, CMake)

```sh
cd cpp
cmake -S . -B build -G Ninja    # once
cmake --build build
./build/aoc2026 1               # day 1, both parts
./build/aoc2026 1 2             # day 1, part 2
./build/aoc2026 1 1 path/to/example.txt
```

Helpers: `util::lines`, `util::ints`, `util::grid`.
