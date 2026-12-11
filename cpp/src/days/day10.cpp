#include "days.hpp"
#include "util.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <queue>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace day10 {

constexpr char kPath = '.';
constexpr char kCrystal = '#';
constexpr char kRobot = '@';
constexpr char kShelter = 'S';
constexpr int kUnreachable = -1;
constexpr int kNotComputed = -2;

struct Position {
    size_t row;
    size_t column;

    bool operator==(const Position&) const = default;
};

struct Region {
    std::vector<std::string> layout;
    std::vector<Position> robots;
    std::vector<Position> shelters;
};

Region parseRegion(const std::vector<std::string_view>& rows) {
    Region region;
    for (size_t row = 0; row < rows.size(); ++row) {
        std::string layoutRow(rows[row]);
        for (size_t column = 0; column < layoutRow.size(); ++column) {
            Position position{.row = row, .column = column};
            if (layoutRow[column] == kRobot) {
                region.robots.push_back(position);
                layoutRow[column] = kPath;
            } else if (layoutRow[column] == kShelter) {
                region.shelters.push_back(position);
                layoutRow[column] = kPath;
            }
        }
        region.layout.push_back(std::move(layoutRow));
    }
    return region;
}

std::vector<Region> parseRegions(std::string_view input) {
    std::vector<Region> regions;
    std::vector<std::string_view> currentRows;
    for (std::string_view line : util::lines(input)) {
        if (!line.empty()) {
            currentRows.push_back(line);
            continue;
        }
        if (!currentRows.empty()) {
            regions.push_back(parseRegion(currentRows));
            currentRows.clear();
        }
    }
    if (!currentRows.empty()) regions.push_back(parseRegion(currentRows));
    return regions;
}

constexpr int kDirectionCount = 4;
constexpr int kRowStep[kDirectionCount] = {-1, 1, 0, 0};
constexpr int kColumnStep[kDirectionCount] = {0, 0, -1, 1};

Position moved(const std::vector<std::string>& grid, Position from, int direction) {
    long long nextRow = static_cast<long long>(from.row) + kRowStep[direction];
    long long nextColumn = static_cast<long long>(from.column) + kColumnStep[direction];
    bool outOfBounds = nextRow < 0 || nextRow >= static_cast<long long>(grid.size()) ||
                       nextColumn < 0 || nextColumn >= static_cast<long long>(grid[0].size());
    if (outOfBounds) return from;

    Position next{.row = static_cast<size_t>(nextRow), .column = static_cast<size_t>(nextColumn)};
    if (grid[next.row][next.column] == kCrystal) return from;
    return next;
}

int shortestDistance(const std::vector<std::string>& grid, Position start, Position goal) {
    std::vector<std::vector<int>> distance(grid.size(), std::vector<int>(grid[0].size(), kUnreachable));
    std::queue<Position> toVisit;

    distance[start.row][start.column] = 0;
    toVisit.push(start);

    while (!toVisit.empty()) {
        Position current = toVisit.front();
        toVisit.pop();

        if (current == goal) {
            return distance[current.row][current.column];
        }

        for (int direction = 0; direction < kDirectionCount; ++direction) {
            Position next = moved(grid, current, direction);
            bool alreadyVisited = distance[next.row][next.column] != kUnreachable;
            if (alreadyVisited) continue;

            distance[next.row][next.column] = distance[current.row][current.column] + 1;
            toVisit.push(next);
        }
    }

    return kUnreachable;
}

using DistanceTable = std::vector<std::vector<int>>;

DistanceTable robotToShelterDistances(const Region& region) {
    DistanceTable distances;
    for (Position robot : region.robots) {
        std::vector<int> fromRobot;
        for (Position shelter : region.shelters) {
            fromRobot.push_back(shortestDistance(region.layout, robot, shelter));
        }
        distances.push_back(std::move(fromRobot));
    }
    return distances;
}

int cheapestTotal(const DistanceTable& distances, size_t robot, size_t takenShelters, std::vector<int>& memo) {
    if (robot == distances.size()) return 0;
    int& cached = memo[takenShelters];
    if (cached != kNotComputed) return cached;

    int best = kUnreachable;
    for (size_t shelter = 0; shelter < distances[robot].size(); ++shelter) {
        size_t shelterBit = size_t{1} << shelter;
        if ((takenShelters & shelterBit) || distances[robot][shelter] == kUnreachable) continue;

        int rest = cheapestTotal(distances, robot + 1, takenShelters | shelterBit, memo);
        if (rest == kUnreachable) continue;

        int total = distances[robot][shelter] + rest;
        if (best == kUnreachable || total < best) best = total;
    }

    cached = best;
    return best;
}

int shortestPathsPerRegion(const Region& region) {
    DistanceTable distances = robotToShelterDistances(region);
    std::vector<int> memo(size_t{1} << region.shelters.size(), kNotComputed);
    return cheapestTotal(distances, 0, 0, memo);
}

std::string part1(std::string_view input) {
    std::vector<Region> regions = parseRegions(input);
    long long product = 1;
    for (const Region& region : regions) {
        product *= shortestPathsPerRegion(region);
    }

    return std::to_string(product);
}

std::vector<Position> reachableTiles(const std::vector<std::string>& grid, Position start) {
    std::vector<std::vector<bool>> seen(grid.size(), std::vector<bool>(grid[0].size(), false));
    std::vector<Position> tiles{start};
    seen[start.row][start.column] = true;

    for (size_t next = 0; next < tiles.size(); ++next) {
        for (int direction = 0; direction < kDirectionCount; ++direction) {
            Position neighbour = moved(grid, tiles[next], direction);
            if (seen[neighbour.row][neighbour.column]) continue;
            seen[neighbour.row][neighbour.column] = true;
            tiles.push_back(neighbour);
        }
    }
    return tiles;
}

struct Compartment {
    std::vector<std::array<size_t, kDirectionCount>> tileAfterMove;
    std::vector<int> distanceToShelter;
    size_t startTile;
    size_t shelterTile;
};

size_t tileIndexOf(const std::vector<Position>& tiles, Position position) {
    return static_cast<size_t>(std::ranges::find(tiles, position) - tiles.begin());
}

Position shelterAmong(const Region& region, const std::vector<Position>& tiles) {
    std::vector<Position> sheltersHere;
    for (Position shelter : region.shelters) {
        if (std::ranges::find(tiles, shelter) != tiles.end()) sheltersHere.push_back(shelter);
    }
    if (sheltersHere.size() != 1) throw std::runtime_error("each robot needs exactly one shelter in its area");
    return sheltersHere.front();
}

Compartment compartmentOf(const Region& region, Position robot) {
    std::vector<Position> tiles = reachableTiles(region.layout, robot);
    Position shelter = shelterAmong(region, tiles);

    Compartment compartment{
        .tileAfterMove = {},
        .distanceToShelter = {},
        .startTile = tileIndexOf(tiles, robot),
        .shelterTile = tileIndexOf(tiles, shelter),
    };
    for (Position tile : tiles) {
        std::array<size_t, kDirectionCount> afterMove{};
        for (int direction = 0; direction < kDirectionCount; ++direction) {
            afterMove[static_cast<size_t>(direction)] = tileIndexOf(tiles, moved(region.layout, tile, direction));
        }
        compartment.tileAfterMove.push_back(afterMove);
        compartment.distanceToShelter.push_back(shortestDistance(region.layout, tile, shelter));
    }
    return compartment;
}

using State = std::vector<int>;

struct StateHash {
    size_t operator()(const State& state) const {
        size_t hash = 0;
        for (int tile : state) {
            hash ^= static_cast<size_t>(tile) + 0x9e3779b97f4a7c15 + (hash << 6) + (hash >> 2);
        }
        return hash;
    }
};

State startState(const std::vector<Compartment>& compartments) {
    State state;
    for (const Compartment& compartment : compartments) {
        state.push_back(static_cast<int>(compartment.startTile));
    }
    return state;
}

State afterBroadcast(const std::vector<Compartment>& compartments, const State& state, int direction) {
    State next;
    for (size_t robot = 0; robot < compartments.size(); ++robot) {
        size_t tile = static_cast<size_t>(state[robot]);
        next.push_back(static_cast<int>(compartments[robot].tileAfterMove[tile][static_cast<size_t>(direction)]));
    }
    return next;
}

bool allSheltered(const std::vector<Compartment>& compartments, const State& state) {
    for (size_t robot = 0; robot < compartments.size(); ++robot) {
        if (static_cast<size_t>(state[robot]) != compartments[robot].shelterTile) return false;
    }
    return true;
}

int fewestRemainingBroadcasts(const std::vector<Compartment>& compartments, const State& state) {
    int slowestRobot = 0;
    for (size_t robot = 0; robot < compartments.size(); ++robot) {
        int distance = compartments[robot].distanceToShelter[static_cast<size_t>(state[robot])];
        if (distance == kUnreachable) return kUnreachable;
        slowestRobot = std::max(slowestRobot, distance);
    }
    return slowestRobot;
}

struct SearchEntry {
    int estimatedTotal;
    int broadcastsSoFar;
    State state;

    bool operator>(const SearchEntry& other) const { return estimatedTotal > other.estimatedTotal; }
};

int fewestBroadcasts(const Region& region) {
    std::vector<Compartment> compartments;
    for (Position robot : region.robots) {
        compartments.push_back(compartmentOf(region, robot));
    }

    State start = startState(compartments);
    std::unordered_map<State, int, StateHash> fewestBroadcastsTo{{start, 0}};
    std::priority_queue<SearchEntry, std::vector<SearchEntry>, std::greater<>> toVisit;
    toVisit.push({.estimatedTotal = fewestRemainingBroadcasts(compartments, start), .broadcastsSoFar = 0, .state = start});

    while (!toVisit.empty()) {
        SearchEntry current = toVisit.top();
        toVisit.pop();
        if (current.broadcastsSoFar > fewestBroadcastsTo[current.state]) continue;
        if (allSheltered(compartments, current.state)) return current.broadcastsSoFar;

        for (int direction = 0; direction < kDirectionCount; ++direction) {
            State next = afterBroadcast(compartments, current.state, direction);
            int broadcasts = current.broadcastsSoFar + 1;
            auto known = fewestBroadcastsTo.find(next);
            if (known != fewestBroadcastsTo.end() && known->second <= broadcasts) continue;

            int remaining = fewestRemainingBroadcasts(compartments, next);
            if (remaining == kUnreachable) continue;
            fewestBroadcastsTo[next] = broadcasts;
            toVisit.push({.estimatedTotal = broadcasts + remaining, .broadcastsSoFar = broadcasts, .state = std::move(next)});
        }
    }
    throw std::runtime_error("robots can never all be sheltered at once");
}

std::string part2(std::string_view input) {
    std::vector<Region> regions = parseRegions(input);
    long long product = 1;
    for (const Region& region : regions) {
        product *= fewestBroadcasts(region);
    }

    return std::to_string(product);
}

}  // namespace day10
