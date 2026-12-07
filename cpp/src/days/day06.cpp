#include "days.hpp"
#include "util.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <optional>
#include <queue>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace day06 {

using Graph = std::unordered_map<int, std::unordered_set<int>>;

int toInt(std::string_view text) {
    int value = 0;
    std::from_chars(text.data(), text.data() + text.size(), value);
    return value;
}

void connect(Graph& graph, int a, int b) {
    graph[a].insert(b);
    graph[b].insert(a);
}

Graph parseGraph(std::string_view input) {
    Graph graph;
    for (std::string_view manual : util::lines(input)) {
        if (manual.empty()) continue;
        size_t dash = manual.find('-');
        if (dash == std::string_view::npos) continue;

        int light = toInt(manual.substr(0, dash));
        std::string_view connectedWith = manual.substr(dash + 1);
        while (true) {
            size_t comma = connectedWith.find(',');
            connect(graph, light, toInt(connectedWith.substr(0, comma)));
            if (comma == std::string_view::npos) break;
            connectedWith.remove_prefix(comma + 1);
        }
    }
    return graph;
}

constexpr size_t kInsideNeighbours = 4;

std::vector<int> outerRing(const Graph& graph) {
    std::vector<int> ring;
    for (const auto& [light, neighbours] : graph) {
        if (neighbours.size() < kInsideNeighbours) ring.push_back(light);
    }
    return ring;
}

void removeLight(Graph& graph, int light) {
    for (int neighbour : graph[light]) graph[neighbour].erase(light);
    graph.erase(light);
}

void peelOuterRing(Graph& graph) {
    for (int light : outerRing(graph)) removeLight(graph, light);
}

int middleLight(Graph graph) {
    while (graph.size() > 1) peelOuterRing(graph);
    return graph.begin()->first;
}

std::string part1(std::string_view input) {
    return std::to_string(middleLight(parseGraph(input)));
}

struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point&) const = default;
};

struct Anchor {
    int light;
    Point target;
};

struct Orientation {
    int xFromX, xFromY, yFromX, yFromY;

    Point apply(Point p) const {
        return {xFromX * p.x + xFromY * p.y, yFromX * p.x + yFromY * p.y};
    }
};

constexpr std::array<Orientation, 8> kOrientations = {{
    {1, 0, 0, 1}, {0, -1, 1, 0}, {-1, 0, 0, -1}, {0, 1, -1, 0},
    {1, 0, 0, -1}, {-1, 0, 0, 1}, {0, 1, 1, 0}, {0, -1, -1, 0},
}};

constexpr size_t kCornerNeighbours = 2;

const std::array<Anchor, 3> kAnchors = {{
    {1, {47, 30}},
    {2, {29, 59}},
    {3, {56, 35}},
}};

constexpr int kWantedLight = 2026;

std::unordered_map<int, int> distancesFrom(const Graph& graph, int start) {
    std::unordered_map<int, int> distance = {{start, 0}};
    std::queue<int> queue;
    queue.push(start);
    while (!queue.empty()) {
        int light = queue.front();
        queue.pop();
        for (int neighbour : graph.at(light)) {
            if (distance.contains(neighbour)) continue;
            distance[neighbour] = distance[light] + 1;
            queue.push(neighbour);
        }
    }
    return distance;
}

std::vector<int> corners(const Graph& graph) {
    std::vector<int> found;
    for (const auto& [light, neighbours] : graph) {
        if (neighbours.size() == kCornerNeighbours) found.push_back(light);
    }
    return found;
}

int sideLength(const Graph& graph) {
    int side = 1;
    while (side * side < static_cast<int>(graph.size())) ++side;
    return side;
}

int cornerInSameRow(const Graph& graph, int origin, const std::unordered_map<int, int>& fromOrigin) {
    int side = sideLength(graph);
    for (int corner : corners(graph)) {
        if (fromOrigin.at(corner) == side - 1) return corner;
    }
    return origin;
}

std::unordered_map<int, Point> layOutGrid(const Graph& graph) {
    int side = sideLength(graph);
    int origin = corners(graph).front();
    auto fromOrigin = distancesFrom(graph, origin);
    auto fromRowEnd = distancesFrom(graph, cornerInSameRow(graph, origin, fromOrigin));

    std::unordered_map<int, Point> position;
    for (const auto& [light, d0] : fromOrigin) {
        int row = (d0 + fromRowEnd.at(light) - (side - 1)) / 2;
        position[light] = {d0 - row, row};
    }
    return position;
}

Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }
Point operator-(Point a, Point b) { return {a.x - b.x, a.y - b.y}; }

std::optional<Point> placeLight(const std::unordered_map<int, Point>& grid,
                                const std::array<Anchor, 3>& anchors, int light) {
    for (const Orientation& orientation : kOrientations) {
        Point shift = anchors[0].target - orientation.apply(grid.at(anchors[0].light));
        auto place = [&](int id) { return orientation.apply(grid.at(id)) + shift; };

        bool fitsAll = std::all_of(anchors.begin(), anchors.end(),
                                   [&](const Anchor& a) { return place(a.light) == a.target; });
        if (fitsAll) return place(light);
    }
    return std::nullopt;
}

std::string formatPoint(Point p) {
    return std::to_string(p.x) + "," + std::to_string(p.y);
}

std::string locateLight(std::string_view input, const std::array<Anchor, 3>& anchors, int light) {
    auto grid = layOutGrid(parseGraph(input));
    std::optional<Point> placed = placeLight(grid, anchors, light);
    return placed ? formatPoint(*placed) : "no orientation fits the anchors";
}

std::string part2(std::string_view input) {
    return locateLight(input, kAnchors, kWantedLight);
}

}  // namespace day06
