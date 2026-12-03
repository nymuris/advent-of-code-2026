#include "days.hpp"
#include "util.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace day03 {

using Grid = std::vector<std::string>;

Grid parseGrid(std::string_view input) {
    Grid grid;
    for (std::string_view line : util::lines(input)) {
        if (line.empty()) continue;
        grid.emplace_back(line);
    }
    return grid;
}

int sumOverTrees(const Grid& grid, int (*countAt)(const Grid&, int, int)) {
    int result = 0;
    for (int r = 0; r < static_cast<int>(grid.size()); ++r)
        for (int c = 0; c < static_cast<int>(grid[r].size()); ++c)
            if (grid[r][c] == '#')
                result += countAt(grid, r, c);
    return result;
}

int countSquares(const Grid& grid, int r, int c) {
    const int rows = grid.size();
    const int cols = grid[0].size();

    int count = 0;
    for (int s = 1; r + s < rows && c + s < cols; ++s) {
        if (grid[r][c + s] == '#' &&
            grid[r + s][c] == '#' &&
            grid[r + s][c + s] == '#') {
            ++count;
        }
    }
    return count;
}

int countSquaresRotated(const Grid& grid, int r, int c) {
    const int rows = grid.size();
    const int cols = grid[0].size();
    const int maxD = std::max(rows, cols);

    auto isTree = [&](int rr, int cc) {
        return rr >= 0 && rr < rows && cc >= 0 && cc < cols && grid[rr][cc] == '#';
    };

    int count = 0;
    for (int dr = 1; dr <= maxD; ++dr) {
        for (int dc = 0; dc <= maxD; ++dc) {
            if (isTree(r + dr,       c + dc)       &&
                isTree(r - dc,       c + dr)       &&
                isTree(r + dr - dc,  c + dc + dr)) {
                ++count;
            }
        }
    }
    return count;
}

std::string part1(std::string_view input) {
    return std::to_string(sumOverTrees(parseGrid(input), countSquares));
}

std::string part2(std::string_view input) {
    return std::to_string(sumOverTrees(parseGrid(input), countSquaresRotated));
}

}  // namespace day03
