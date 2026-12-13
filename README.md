# Advent of Code 2026

All 24 stars done in C++20.

```
         *
        /o\
       /o~*\
      /*~o~*\
         ||
```

## Running it

```sh
cd cpp
cmake -S . -B build -G Ninja    # first time only
cmake --build build
./build/aoc2026 1               # day 1, both parts
./build/aoc2026 1 2             # just part 2
./build/aoc2026 1 1 example.txt # try it on an example
```

Puzzle inputs go in `inputs/dayN_problem1.txt` (gitignored, since AoC asks not to share them). If a day has a separate part 2 input, name it `dayN_problem2.txt`—otherwise part 2 just reuses the first one.

## C++ stuff I picked up along the way

- Lambdas (`[&]`)
- `std::erase_if`
- `std::ranges::any_of`, `all_of`, `count_if`
- `operator== = default`
- `std::string_view` (`starts_with`, `ends_with`, `remove_prefix`, `remove_suffix`)
- `std::from_chars`
- `std::isalnum` / `isdigit` / `isalpha` / `isspace` (and casting to `unsigned char` first)
- `std::priority_queue` with `std::greater<>`
- Custom hash structs for `std::unordered_map` with `std::vector` keys
- Raw string literals (`R"(...)"`)
- `std::variant` + `std::visit`