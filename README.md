# Advent of Code 2026 — Rust & C++

```
inputs/            puzzle inputs (gitignored): dayN_problemP.txt
rust/src/days/     day01.rs … day12.rs
cpp/src/days/      day01.cpp … day12.cpp
```

Each day implements `part1` / `part2`, taking the raw input and returning the answer as a string.
If `dayN_problem2.txt` doesn't exist, part 2 falls back to `dayN_problem1.txt`.

## Rust

```sh
cd rust
cargo run --release -- 1        # day 1, both parts
cargo run --release -- 1 2      # day 1, part 2
cargo run --release -- 1 1 path/to/example.txt
cargo test day01                # example tests (un-ignore them once filled in)
```

## C++ (C++20, CMake)

```sh
cd cpp
cmake -S . -B build -G Ninja    # once
cmake --build build
./build/aoc2026 1               # same arguments as the Rust runner
```

Helpers: `util::ints`, `util::grid` (both languages) and `util::lines` (C++).
