#include "days.hpp"
#include "util.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace day09 {

enum class Tile : char {
    Obstruction = '#',
    Unknown     = '.',
    Vertical    = '|',
    Horizontal  = '-',
    F = 'F', Seven = '7', L = 'L', J = 'J',
};

using Mainboard = std::vector<std::vector<Tile>>;

Tile toTile(char ch) {
    switch (ch) {
        case '#': case '.': case '|': case '-':
        case 'F': case '7': case 'L': case 'J':
            return static_cast<Tile>(ch);
        default:
            throw std::invalid_argument(std::string("bad tile: ") + ch);
    }
}

Mainboard parseMainboard(std::string_view input) {
    Mainboard board;
    for (std::string_view row : util::lines(input)) {
        if (row.empty()) continue;
        std::vector<Tile> tiles;
        for (char ch : row) {
            tiles.push_back(toTile(ch));
        }
        board.push_back(std::move(tiles));
    }
    return board;
}

enum class Direction { North, East, South, West };

constexpr std::array<Direction, 4> kAllDirections = {
    Direction::North, Direction::East, Direction::South, Direction::West,
};

struct Offset {
    int rowStep;
    int columnStep;
};

Offset offsetOf(Direction direction) {
    switch (direction) {
        case Direction::North: return {.rowStep = -1, .columnStep = 0};
        case Direction::East:  return {.rowStep = 0, .columnStep = 1};
        case Direction::South: return {.rowStep = 1, .columnStep = 0};
        case Direction::West:  return {.rowStep = 0, .columnStep = -1};
    }
    throw std::invalid_argument("bad direction");
}

Direction opposite(Direction direction) {
    switch (direction) {
        case Direction::North: return Direction::South;
        case Direction::East:  return Direction::West;
        case Direction::South: return Direction::North;
        case Direction::West:  return Direction::East;
    }
    throw std::invalid_argument("bad direction");
}

bool connects(Tile shape, Direction direction) {
    switch (shape) {
        case Tile::Vertical:   return direction == Direction::North || direction == Direction::South;
        case Tile::Horizontal: return direction == Direction::East || direction == Direction::West;
        case Tile::F:          return direction == Direction::South || direction == Direction::East;
        case Tile::Seven:      return direction == Direction::South || direction == Direction::West;
        case Tile::L:          return direction == Direction::North || direction == Direction::East;
        case Tile::J:          return direction == Direction::North || direction == Direction::West;
        case Tile::Obstruction:
        case Tile::Unknown:    return false;
    }
    return false;
}

using PossibleShapes = std::vector<Tile>;
using CandidateBoard = std::vector<std::vector<PossibleShapes>>;

constexpr std::array<Tile, 6> kAllShapes = {
    Tile::Vertical, Tile::Horizontal, Tile::F, Tile::Seven, Tile::L, Tile::J,
};

PossibleShapes startingShapes(Tile tile) {
    switch (tile) {
        case Tile::Obstruction: return {};
        case Tile::Unknown:     return PossibleShapes(kAllShapes.begin(), kAllShapes.end());
        default:                return {tile};
    }
}

CandidateBoard toCandidateBoard(const Mainboard& board) {
    CandidateBoard candidates;
    for (const std::vector<Tile>& row : board) {
        std::vector<PossibleShapes> candidateRow;
        for (Tile tile : row) {
            candidateRow.push_back(startingShapes(tile));
        }
        candidates.push_back(std::move(candidateRow));
    }
    return candidates;
}

struct Position {
    size_t row;
    size_t column;
};

std::optional<Position> neighbourOf(const CandidateBoard& candidates, Position position, Direction direction) {
    Offset offset = offsetOf(direction);
    long long neighbourRow = static_cast<long long>(position.row) + offset.rowStep;
    long long neighbourColumn = static_cast<long long>(position.column) + offset.columnStep;
    if (neighbourRow < 0 || neighbourRow >= static_cast<long long>(candidates.size())) return std::nullopt;
    const std::vector<PossibleShapes>& neighbourRowShapes = candidates[static_cast<size_t>(neighbourRow)];
    if (neighbourColumn < 0 || neighbourColumn >= static_cast<long long>(neighbourRowShapes.size())) return std::nullopt;
    return Position{.row = static_cast<size_t>(neighbourRow), .column = static_cast<size_t>(neighbourColumn)};
}

bool agreesOnSharedSide(Tile shape, Tile neighbourShape, Direction direction) {
    return connects(shape, direction) == connects(neighbourShape, opposite(direction));
}

bool sideIsConsistent(const CandidateBoard& candidates, Position position, Tile shape, Direction direction) {
    std::optional<Position> neighbour = neighbourOf(candidates, position, direction);
    if (!neighbour) return !connects(shape, direction);
    const PossibleShapes& neighbourShapes = candidates[neighbour->row][neighbour->column];
    if (neighbourShapes.empty()) return !connects(shape, direction);
    return std::ranges::any_of(neighbourShapes, [&](Tile neighbourShape) {
        return agreesOnSharedSide(shape, neighbourShape, direction);
    });
}

bool shapeIsPossible(const CandidateBoard& candidates, Position position, Tile shape) {
    return std::ranges::all_of(kAllDirections, [&](Direction direction) {
        return sideIsConsistent(candidates, position, shape, direction);
    });
}

bool pruneTile(CandidateBoard& candidates, Position position) {
    PossibleShapes& shapes = candidates[position.row][position.column];
    size_t removed = std::erase_if(shapes, [&](Tile shape) {
        return !shapeIsPossible(candidates, position, shape);
    });
    return removed > 0;
}

bool sweep(CandidateBoard& candidates) {
    bool changed = false;
    for (size_t row = 0; row < candidates.size(); ++row) {
        for (size_t column = 0; column < candidates[row].size(); ++column) {
            changed = pruneTile(candidates, {.row = row, .column = column}) || changed;
        }
    }
    return changed;
}

Mainboard deduce(Mainboard board) {
    CandidateBoard candidateBoard = toCandidateBoard(board);
    while (sweep(candidateBoard)) {}

    for (size_t row = 0; row < board.size(); ++row) {
        for (size_t column = 0; column < board[row].size(); ++column) {
            const PossibleShapes& remainingShapes = candidateBoard[row][column];
            if (remainingShapes.size() == 1) {
                board[row][column] = remainingShapes.front();
            }
        }
    }
    return board;
}

uint64_t costOf(Tile tile) {
    switch (tile) {
        case Tile::Vertical:   return 2;
        case Tile::Horizontal: return 3;
        case Tile::F:          return 5;
        case Tile::Seven:      return 7;
        case Tile::L:          return 11;
        case Tile::J:          return 13;
        case Tile::Obstruction:
        case Tile::Unknown:    return 0;
    }
    return 0;
}

uint64_t positionFactor(Position position) {
    return 1 + position.row + 1000 * position.column;
}

uint64_t totalCost(const Mainboard& board) {
    uint64_t total = 0;
    for (size_t row = 0; row < board.size(); ++row) {
        for (size_t column = 0; column < board[row].size(); ++column) {
            total += costOf(board[row][column]) * positionFactor({.row = row, .column = column});
        }
    }
    return total;
}

std::string part1(std::string_view input) {
    Mainboard original = parseMainboard(input);
    Mainboard deduced = deduce(original);
    return std::to_string(totalCost(deduced));
}

std::string part2(std::string_view input) {
    (void)input;
    return "TODO";
}

}  // namespace day09
