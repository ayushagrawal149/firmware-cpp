/*
 * =============================================================================
 *  011_Heap / Problem 02 : Terrain-Cost Path Planner (Dijkstra)
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  An off-road rover plans on a terrain-cost map. Each cell holds a digit
 *  '1'..'9' (the cost of DRIVING INTO that cell: 1 = paved, 9 = deep sand)
 *  or '#' (impassable). Moves are 4-connected. The cost of a path is the sum
 *  of the costs of every cell entered (the start cell is free).
 *
 *  BFS no longer works because moves have different costs. Implement
 *  Dijkstra's algorithm with std::priority_queue as a MIN-heap:
 *    - dist[] initialised to infinity, dist[start] = 0
 *    - LAZY DELETION: std::priority_queue cannot decrease a key, so push a
 *      new (dist, cell) entry on every improvement and SKIP popped entries
 *      whose dist is larger than the current dist[cell]
 *    - stop when the goal is popped (its distance is final then)
 *    - rebuild the path from a parent[] array
 *
 *  EXAMPLE
 *      1 1 1 9
 *      9 9 1 9
 *      1 1 1 1
 *      1 9 9 1
 *    plan((0,0) -> (3,3)) cost 6:  (0,0)(0,1)(0,2)(1,2)(2,2)(2,3)(3,3)
 *    plan((0,0) -> (3,0)) cost 7:  around through (2,2), not down the 9s
 *
 *  TARGET : O(E log V) with E = 4V
 * =============================================================================
 */

#include <functional>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <string>
#include <utility>
#include <vector>

struct Cell {
    int row = 0;
    int col = 0;
    bool operator==(const Cell& o) const { return row == o.row && col == o.col; }
};

struct PlanResult {
    int cost = 0;
    std::vector<Cell> path;
    std::size_t expanded = 0;   // nodes popped and NOT skipped as stale
};

class TerrainPlanner {
public:
    explicit TerrainPlanner(std::vector<std::string> grid)
        : grid_(std::move(grid)),
          rows_(static_cast<int>(grid_.size())),
          cols_(grid_.empty() ? 0 : static_cast<int>(grid_[0].size())) {}

    std::optional<PlanResult> plan(Cell start, Cell goal) const {
        using Entry = std::pair<int, int>;   // (distance, cell index)
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
        // TODO 1: validate start/goal (in bounds, not '#')
        // TODO 2: dist(rows_*cols_, INF), parent(rows_*cols_, -1); push start
        // TODO 3: pop; skip stale; goal -> rebuild path and return;
        //         relax the 4 neighbours with cost = stepCost(neighbour)
        // TODO 4: return std::nullopt (goal unreachable)
        (void)start;
        (void)goal;
        (void)open;
        return std::nullopt;
    }

private:
    bool passable(int r, int c) const {
        return r >= 0 && r < rows_ && c >= 0 && c < cols_ && grid_[r][c] != '#';
    }
    int stepCost(int r, int c) const { return grid_[r][c] - '0'; }
    int index(int r, int c) const { return r * cols_ + c; }

    static constexpr int kDr[4] = {-1, 0, 1, 0};
    static constexpr int kDc[4] = {0, 1, 0, -1};
    static constexpr int kInf = std::numeric_limits<int>::max();

    std::vector<std::string> grid_;
    int rows_;
    int cols_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    TerrainPlanner p({"1119",
                      "9919",
                      "1111",
                      "1991"});

    auto a = p.plan({0, 0}, {3, 3});
    std::vector<Cell> expected = {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}, {2, 3}, {3, 3}};
    check(a && a->cost == 6, "cost to (3,3)");
    check(a && a->path == expected, "path to (3,3)");

    auto b = p.plan({0, 0}, {3, 0});
    check(b && b->cost == 7, "cheap detour beats the direct 9");

    auto c = p.plan({2, 2}, {2, 2});
    check(c && c->cost == 0 && c->path.size() == 1, "start == goal");

    TerrainPlanner walled({"1#1",
                           "1#1",
                           "1#1"});
    check(!walled.plan({0, 0}, {0, 2}), "wall makes goal unreachable");
    check(!walled.plan({0, 0}, {0, 1}), "goal on a wall");

    TerrainPlanner flat({"11111", "11111", "11111", "11111", "11111"});
    auto d = flat.plan({0, 0}, {4, 4});
    check(d && d->cost == 8 && d->expanded > 0, "uniform cost grid");
    return 0;
}
