#include "days.hpp"
#include "util.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <queue>
#include <string>
#include <string_view>
#include <vector>

namespace day12 {

constexpr std::string_view kRoomPrefix = "Room \"";
constexpr char kOpen = '.';
constexpr char kStartRoom = 'T';
constexpr int kExpansions = 8;
constexpr int64_t kUnreachable = -1;

enum Door { North, East, South, West, kDoorCount };

struct Room {
    std::vector<std::string> recursive;
    std::vector<std::string> mundane;
};

struct Position {
    size_t row;
    size_t column;

    bool operator==(const Position&) const = default;
};

using DoorDistances = std::array<std::array<int64_t, kDoorCount>, kDoorCount>;
using Level = std::map<char, DoorDistances>;

std::map<char, Room> parseRooms(std::string_view input) {
    std::map<char, Room> rooms;
    char name = ' ';
    for (std::string_view line : util::lines(input)) {
        if (line.empty()) {
            continue;
        }
        if (line.starts_with(kRoomPrefix)) {
            name = line[kRoomPrefix.size()];
            continue;
        }
        Room& room = rooms[name];
        if (room.recursive.size() < line.size()) {
            room.recursive.emplace_back(line);
        } else {
            room.mundane.emplace_back(line);
        }
    }
    return rooms;
}

Door opposite(Door door) {
    return static_cast<Door>((door + 2) % kDoorCount);
}

Position doorPosition(size_t size, Door door) {
    size_t middle = size / 2;
    switch (door) {
        case North: return {.row = 0, .column = middle};
        case East:  return {.row = middle, .column = size - 1};
        case South: return {.row = size - 1, .column = middle};
        default:    return {.row = middle, .column = 0};
    }
}

std::optional<Position> neighbourThrough(size_t size, Position position, Door door) {
    switch (door) {
        case North: if (position.row == 0) return std::nullopt; return Position{.row = position.row - 1, .column = position.column};
        case East:  if (position.column + 1 == size) return std::nullopt; return Position{.row = position.row, .column = position.column + 1};
        case South: if (position.row + 1 == size) return std::nullopt; return Position{.row = position.row + 1, .column = position.column};
        default:    if (position.column == 0) return std::nullopt; return Position{.row = position.row, .column = position.column - 1};
    }
}

int64_t stepsInsideRoom(const std::vector<std::string>& grid, Position start, Position goal) {
    std::vector<std::vector<int64_t>> distance(grid.size(), std::vector<int64_t>(grid.size(), kUnreachable));
    std::queue<Position> toVisit;
    distance[start.row][start.column] = 0;
    toVisit.push(start);

    while (!toVisit.empty()) {
        Position current = toVisit.front();
        toVisit.pop();
        if (current == goal) {
            return distance[current.row][current.column];
        }
        for (int door = 0; door < kDoorCount; ++door) {
            std::optional<Position> next = neighbourThrough(grid.size(), current, static_cast<Door>(door));
            if (!next || grid[next->row][next->column] != kOpen) continue;
            if (distance[next->row][next->column] != kUnreachable) continue;
            distance[next->row][next->column] = distance[current.row][current.column] + 1;
            toVisit.push(*next);
        }
    }
    return kUnreachable;
}

Level mundaneLevel(const std::map<char, Room>& rooms) {
    Level level;
    for (const auto& [name, room] : rooms) {
        size_t size = room.mundane.size();
        for (int from = 0; from < kDoorCount; ++from) {
            for (int to = 0; to < kDoorCount; ++to) {
                level[name][from][to] = stepsInsideRoom(room.mundane, doorPosition(size, static_cast<Door>(from)), doorPosition(size, static_cast<Door>(to)));
            }
        }
    }
    return level;
}

struct QueueEntry {
    int64_t distance;
    Position block;
    Door door;

    bool operator>(const QueueEntry& other) const { return distance > other.distance; }
};

int64_t stepsAcrossTemplate(const std::vector<std::string>& layout, const Level& previous, Door from, Door to) {
    size_t size = layout.size();
    Position goal = doorPosition(size, to);
    std::vector<std::vector<std::array<int64_t, kDoorCount>>> distance(size, std::vector<std::array<int64_t, kDoorCount>>(size));
    for (auto& row : distance) {
        for (auto& block : row) {
            block.fill(kUnreachable);
        }
    }

    std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<>> toVisit;
    auto relax = [&](Position block, Door door, int64_t steps) {
        int64_t& known = distance[block.row][block.column][door];
        if (known != kUnreachable && known <= steps) return;
        known = steps;
        toVisit.push({.distance = steps, .block = block, .door = door});
    };
    relax(doorPosition(size, from), from, 0);

    while (!toVisit.empty()) {
        QueueEntry current = toVisit.top();
        toVisit.pop();
        if (current.distance > distance[current.block.row][current.block.column][current.door]) continue;
        if (current.block == goal && current.door == to) return current.distance;

        const DoorDistances& inside = previous.at(layout[current.block.row][current.block.column]);
        for (int door = 0; door < kDoorCount; ++door) {
            int64_t steps = inside[current.door][door];
            if (steps == kUnreachable) continue;
            relax(current.block, static_cast<Door>(door), current.distance + steps);
        }

        std::optional<Position> neighbour = neighbourThrough(size, current.block, current.door);
        if (neighbour) {
            relax(*neighbour, opposite(current.door), current.distance + 1);
        }
    }
    return kUnreachable;
}

Level expandedLevel(const std::map<char, Room>& rooms, const Level& previous) {
    Level level;
    for (const auto& [name, room] : rooms) {
        for (int from = 0; from < kDoorCount; ++from) {
            for (int to = 0; to < kDoorCount; ++to) {
                level[name][from][to] = stepsAcrossTemplate(room.recursive, previous, static_cast<Door>(from), static_cast<Door>(to));
            }
        }
    }
    return level;
}

std::string part1(std::string_view input) {
    std::map<char, Room> rooms = parseRooms(input);
    Level level = mundaneLevel(rooms);
    for (int expansion = 0; expansion <= kExpansions; ++expansion) {
        level = expandedLevel(rooms, level);
    }
    return std::to_string(level.at(kStartRoom)[West][East]);
}

std::string part2(std::string_view input) {
    (void)input;
    return R"(
        *
       /o\        thunder, petrichor, pixie dust,
      /o~*\       a little magic smoke
     /*~o~*\      and exactly one hard copy of pi
    /o~*~o~*\
   /*~o~*~o~*\    all delivered.
        ||
    24/24 stars - Merry Christmas!)";
}

}  // namespace day12
