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

    bool operator==(const Position&) const = default;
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

CandidateBoard deducedCandidates(const Mainboard& board) {
    CandidateBoard candidates = toCandidateBoard(board);
    while (sweep(candidates)) {}
    return candidates;
}

Mainboard withDecidedShapes(Mainboard board, const CandidateBoard& candidates) {
    for (size_t row = 0; row < board.size(); ++row) {
        for (size_t column = 0; column < board[row].size(); ++column) {
            const PossibleShapes& remainingShapes = candidates[row][column];
            if (remainingShapes.size() == 1) {
                board[row][column] = remainingShapes.front();
            }
        }
    }
    return board;
}

Mainboard deduce(const Mainboard& board) {
    return withDecidedShapes(board, deducedCandidates(board));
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

std::vector<Position> tracePositions(const Mainboard& board) {
    std::vector<Position> traces;
    for (size_t row = 0; row < board.size(); ++row) {
        for (size_t column = 0; column < board[row].size(); ++column) {
            if (board[row][column] != Tile::Obstruction) traces.push_back({.row = row, .column = column});
        }
    }
    return traces;
}

std::vector<Position> neighboursOf(const CandidateBoard& candidates, Position position) {
    std::vector<Position> neighbours;
    for (Direction direction : kAllDirections) {
        if (std::optional<Position> neighbour = neighbourOf(candidates, position, direction)) {
            neighbours.push_back(*neighbour);
        }
    }
    return neighbours;
}

bool settleFrom(CandidateBoard& candidates, std::vector<Position> pending) {
    while (!pending.empty()) {
        Position position = pending.back();
        pending.pop_back();
        if (!pruneTile(candidates, position)) continue;
        if (candidates[position.row][position.column].empty()) return false;
        std::vector<Position> neighbours = neighboursOf(candidates, position);
        pending.insert(pending.end(), neighbours.begin(), neighbours.end());
    }
    return true;
}

bool definitelyConnects(const CandidateBoard& candidates, Position position, Direction direction) {
    const PossibleShapes& shapes = candidates[position.row][position.column];
    return !shapes.empty() && std::ranges::all_of(shapes, [&](Tile shape) {
        return connects(shape, direction);
    });
}

size_t countDefiniteConnections(const CandidateBoard& candidates, Position position) {
    return static_cast<size_t>(std::ranges::count_if(kAllDirections, [&](Direction direction) {
        return definitelyConnects(candidates, position, direction);
    }));
}

std::optional<Direction> connectionExcept(const CandidateBoard& candidates, Position position, std::optional<Direction> excluded) {
    for (Direction direction : kAllDirections) {
        if (direction != excluded && definitelyConnects(candidates, position, direction)) return direction;
    }
    return std::nullopt;
}

struct Path {
    std::vector<Position> tiles;
    bool closed;
};

Path followPath(const CandidateBoard& candidates, Position start) {
    Path path{.tiles = {start}, .closed = false};
    Position current = start;
    Direction heading = *connectionExcept(candidates, start, std::nullopt);
    while (true) {
        current = *neighbourOf(candidates, current, heading);
        if (current == start) {
            path.closed = true;
            return path;
        }
        path.tiles.push_back(current);
        std::optional<Direction> onward = connectionExcept(candidates, current, opposite(heading));
        if (!onward) return path;
        heading = *onward;
    }
}

std::optional<Direction> directionBetween(const CandidateBoard& candidates, Position from, Position to) {
    for (Direction direction : kAllDirections) {
        if (neighbourOf(candidates, from, direction) == to) return direction;
    }
    return std::nullopt;
}

using Side = std::pair<Position, Direction>;

struct LoopFindings {
    bool hasSmallLoop = false;
    std::vector<Side> sidesClosingSmallLoops;
};

void markVisited(std::vector<std::vector<bool>>& visited, const Path& path) {
    for (Position position : path.tiles) {
        visited[position.row][position.column] = true;
    }
}

LoopFindings findLoops(const CandidateBoard& candidates, const std::vector<Position>& traces) {
    LoopFindings findings;
    std::vector<std::vector<bool>> visited(candidates.size(), std::vector<bool>(candidates.front().size(), false));

    for (Position position : traces) {
        if (visited[position.row][position.column] || countDefiniteConnections(candidates, position) != 1) continue;
        Path path = followPath(candidates, position);
        markVisited(visited, path);
        if (path.tiles.size() == traces.size()) continue;
        std::optional<Direction> towardStart = directionBetween(candidates, path.tiles.back(), position);
        if (towardStart) findings.sidesClosingSmallLoops.push_back({path.tiles.back(), *towardStart});
    }

    for (Position position : traces) {
        if (visited[position.row][position.column] || countDefiniteConnections(candidates, position) != 2) continue;
        Path path = followPath(candidates, position);
        markVisited(visited, path);
        if (path.closed && path.tiles.size() < traces.size()) findings.hasSmallLoop = true;
    }
    return findings;
}

bool removeShapesConnecting(CandidateBoard& candidates, Position position, Direction direction) {
    PossibleShapes& shapes = candidates[position.row][position.column];
    std::erase_if(shapes, [&](Tile shape) { return connects(shape, direction); });
    return !shapes.empty();
}

bool forbidConnection(CandidateBoard& candidates, Side side) {
    auto [position, direction] = side;
    Position neighbour = *neighbourOf(candidates, position, direction);
    if (!removeShapesConnecting(candidates, position, direction)) return false;
    if (!removeShapesConnecting(candidates, neighbour, opposite(direction))) return false;
    std::vector<Position> pending = neighboursOf(candidates, position);
    std::vector<Position> neighbourNeighbours = neighboursOf(candidates, neighbour);
    pending.insert(pending.end(), neighbourNeighbours.begin(), neighbourNeighbours.end());
    return settleFrom(candidates, pending);
}

bool applyLoopRule(CandidateBoard& candidates, const std::vector<Position>& traces) {
    while (true) {
        LoopFindings findings = findLoops(candidates, traces);
        if (findings.hasSmallLoop) return false;
        if (findings.sidesClosingSmallLoops.empty()) return true;
        for (Side side : findings.sidesClosingSmallLoops) {
            if (!forbidConnection(candidates, side)) return false;
        }
    }
}

std::optional<Position> firstUndecidedTile(const CandidateBoard& candidates, const std::vector<Position>& traces) {
    for (Position position : traces) {
        if (candidates[position.row][position.column].size() > 1) return position;
    }
    return std::nullopt;
}

std::optional<CandidateBoard> completeLoop(CandidateBoard candidates, const std::vector<Position>& traces) {
    if (!applyLoopRule(candidates, traces)) return std::nullopt;

    std::optional<Position> guess = firstUndecidedTile(candidates, traces);
    if (!guess) return candidates;

    for (Tile shape : PossibleShapes(candidates[guess->row][guess->column])) {
        CandidateBoard attempt = candidates;
        attempt[guess->row][guess->column] = {shape};
        if (!settleFrom(attempt, neighboursOf(attempt, *guess))) continue;
        if (std::optional<CandidateBoard> solved = completeLoop(std::move(attempt), traces)) return solved;
    }
    return std::nullopt;
}

std::string part2(std::string_view input) {
    Mainboard board = parseMainboard(input);
    std::vector<Position> traces = tracePositions(board);
    std::optional<CandidateBoard> solved = completeLoop(deducedCandidates(board), traces);
    if (!solved) throw std::runtime_error("no single closed loop exists");
    return std::to_string(totalCost(withDecidedShapes(board, *solved)));
}

}  // namespace day09
