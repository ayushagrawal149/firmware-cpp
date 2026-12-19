/*
 * =============================================================================
 *  006_Deque / Problem 03 : Minimum-Turn Path Planner (0-1 BFS)
 *  Source : Motion Planning (Medium-Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  For a differential-drive warehouse robot, driving straight is cheap but
 *  every 90 degree turn in place costs time and wears the tyres. Find a path
 *  that minimises the NUMBER OF TURNS (path length does not matter).
 *
 *  Model the search state as (row, col, heading):
 *    - drive one cell forward in the current heading     cost 0
 *    - rotate 90 degrees left or right in place          cost 1
 *  The robot may start with ANY heading (cost 0) and may finish with any
 *  heading. Grid: '.' free, '#' wall.
 *
 *  Edge weights are only 0 or 1, so Dijkstra is overkill: use 0-1 BFS with a
 *  DEQUE - push_front for cost-0 edges, push_back for cost-1 edges.
 *
 *  EXAMPLE
 *      . . . #          start (0,0), goal (3,3)
 *      # # . #          East to (0,2), turn South (1), down to (2,2),
 *      . . . .          turn East (2) to (2,3), turn South (3) to (3,3)
 *      . # # .          minTurns = 3
 *
 *  Return -1 if the goal is unreachable or either cell is a wall.
 *
 *  TARGET : O(R * C * 4) time and memory
 * =============================================================================
 */

#include <deque>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

struct Cell {
    int row = 0;
    int col = 0;
};

class MinTurnPlanner {
public:
    explicit MinTurnPlanner(std::vector<std::string> grid)
        : grid_(std::move(grid)),
          rows_(static_cast<int>(grid_.size())),
          cols_(grid_.empty() ? 0 : static_cast<int>(grid_[0].size())) {}

    int minTurns(Cell start, Cell goal) const {
        // TODO 1: validate start and goal (in bounds and free)
        // TODO 2: dist(rows_ * cols_ * 4, INF); seed all 4 headings of start
        //         with cost 0 (push_back each)
        // TODO 3: pop_front a state; skip it if it was already finalised;
        //         if its cell is the goal -> return its cost
        //         forward move  : relax with +0, push_front
        //         turn left/right: relax with +1, push_back
        // TODO 4: return -1
        (void)start;
        (void)goal;
        return -2;   // placeholder so the tests fail until you implement it
    }

private:
    struct State {
        int row;
        int col;
        int heading;   // 0 = N, 1 = E, 2 = S, 3 = W
    };

    int index(int r, int c, int h) const { return (r * cols_ + c) * 4 + h; }

    bool isFree(int r, int c) const {
        return r >= 0 && r < rows_ && c >= 0 && c < cols_ && grid_[r][c] == '.';
    }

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
    MinTurnPlanner p({"...#",
                      "##.#",
                      "....",
                      ".##."});
    check(p.minTurns({0, 0}, {3, 3}) == 3, "example: 3 turns");
    check(p.minTurns({0, 0}, {0, 2}) == 0, "straight line");
    check(p.minTurns({0, 0}, {0, 0}) == 0, "start == goal");
    check(p.minTurns({0, 0}, {0, 3}) == -1, "goal is a wall");

    MinTurnPlanner open({"...",
                         "...",
                         "..."});
    check(open.minTurns({0, 0}, {2, 2}) == 1, "open grid: one turn");

    MinTurnPlanner split({"..#..",
                          "..#..",
                          "..#.."});
    check(split.minTurns({0, 0}, {2, 4}) == -1, "unreachable");

    MinTurnPlanner uturn({".....",
                          "####.",
                          "....."});
    check(uturn.minTurns({0, 0}, {2, 0}) == 2, "U-shaped corridor");
    return 0;
}
