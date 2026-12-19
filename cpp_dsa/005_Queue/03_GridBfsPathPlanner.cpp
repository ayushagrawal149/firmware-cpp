/*
 * =============================================================================
 *  005_Queue / Problem 03 : Occupancy-Grid BFS Path Planner
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A warehouse robot moves on an occupancy grid ('.' free, '#' occupied) one
 *  cell at a time in the 4 cardinal directions, every move costing the same.
 *  Breadth-first search therefore finds a SHORTEST path.
 *
 *  Implement:
 *    OccupancyGrid   - parsed from strings; rows(), cols(), inBounds(c),
 *                      isFree(c); throws std::invalid_argument when rows have
 *                      different lengths or contain other characters
 *    BfsPlanner::plan(grid, start, goal)
 *                    - shortest path as a list of cells from start to goal
 *                      (both included), or std::nullopt if unreachable or if
 *                      start/goal is out of bounds or occupied
 *                    - reconstruct the path with a PARENT array, not by
 *                      storing whole paths in the queue
 *    BfsPlanner::lastExpanded()
 *                    - number of cells popped from the queue during the
 *                      last plan() call (useful to compare with A* later)
 *
 *  EXAMPLE
 *      . . . .
 *      # # . #
 *      . . . .
 *      . # # .
 *    plan((0,0), (3,0)) -> 8 cells:
 *      (0,0) (0,1) (0,2) (1,2) (2,2) (2,1) (2,0) (3,0)
 *    plan((0,0), (3,3)) -> 7 cells
 *    plan((0,0), (1,0)) -> nullopt (goal occupied)
 *
 *  TARGET : O(R * C) time and memory
 * =============================================================================
 */

#include <cstdlib>
#include <iostream>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

struct Cell {
    int row = 0;
    int col = 0;
    bool operator==(const Cell& o) const { return row == o.row && col == o.col; }
};

class OccupancyGrid {
public:
    explicit OccupancyGrid(const std::vector<std::string>& rows) : cells_(rows) {
        // TODO: validate (non-empty, rectangular, only '.' and '#')
    }

    int rows() const { return static_cast<int>(cells_.size()); }
    int cols() const { return cells_.empty() ? 0 : static_cast<int>(cells_[0].size()); }

    bool inBounds(const Cell& c) const {
        // TODO
        (void)c;
        return false;
    }

    bool isFree(const Cell& c) const {
        // TODO: in bounds AND '.'
        (void)c;
        return false;
    }

private:
    std::vector<std::string> cells_;
};

class BfsPlanner {
public:
    std::optional<std::vector<Cell>> plan(const OccupancyGrid& grid, Cell start, Cell goal) {
        expanded_ = 0;
        // TODO 1: reject invalid start/goal
        // TODO 2: std::vector<int> parent(rows * cols, -1); mark start visited
        //         (use index(): row * cols + col)
        // TODO 3: BFS with std::queue<Cell>; stop as soon as goal is popped
        //         (count each pop in expanded_)
        // TODO 4: walk parent[] back from goal, then reverse
        (void)grid;
        (void)start;
        (void)goal;
        return std::nullopt;
    }

    std::size_t lastExpanded() const { return expanded_; }

private:
    static int index(const OccupancyGrid& g, const Cell& c) { return c.row * g.cols() + c.col; }

    static constexpr int kDr[4] = {-1, 0, 1, 0};
    static constexpr int kDc[4] = {0, 1, 0, -1};
    std::size_t expanded_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

static bool validPath(const OccupancyGrid& g, const std::vector<Cell>& p, Cell s, Cell t) {
    if (p.empty() || !(p.front() == s) || !(p.back() == t)) return false;
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (!g.isFree(p[i])) return false;
        if (i > 0) {
            int d = std::abs(p[i].row - p[i - 1].row) + std::abs(p[i].col - p[i - 1].col);
            if (d != 1) return false;
        }
    }
    return true;
}

int main() {
    OccupancyGrid g({"....",
                     "##.#",
                     "....",
                     ".##."});
    BfsPlanner planner;

    auto p1 = planner.plan(g, {0, 0}, {3, 0});
    check(p1 && p1->size() == 8 && validPath(g, *p1, {0, 0}, {3, 0}), "detour around walls");
    check(planner.lastExpanded() > 0, "expanded counter updated");

    auto p2 = planner.plan(g, {0, 0}, {3, 3});
    check(p2 && p2->size() == 7 && validPath(g, *p2, {0, 0}, {3, 3}), "second goal");

    check(!planner.plan(g, {0, 0}, {1, 0}), "goal occupied");
    check(!planner.plan(g, {0, 0}, {9, 9}), "goal out of bounds");

    auto same = planner.plan(g, {2, 2}, {2, 2});
    check(same && same->size() == 1, "start == goal");

    OccupancyGrid boxed({".#.",
                         "##.",
                         "..."});
    check(!planner.plan(boxed, {0, 0}, {2, 2}), "start boxed in");

    bool threw = false;
    try { OccupancyGrid bad({"..", "..."}); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "non-rectangular grid rejected");
    return 0;
}
