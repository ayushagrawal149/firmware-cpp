/*
 * =============================================================================
 *  011_Heap / Problem 03 : 8-Connected A* Grid Planner
 *  Source : Motion Planning (Medium-Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A* is Dijkstra with a HEURISTIC h(n) that estimates the remaining cost to
 *  the goal. The open set is a min-heap ordered by f = g + h. With an
 *  ADMISSIBLE heuristic (never overestimates) A* still returns an optimal
 *  path while expanding far fewer nodes.
 *
 *  Grid: '.' free, '#' blocked. Moves are 8-connected:
 *    orthogonal step cost 1, diagonal step cost sqrt(2).
 *    NO CORNER CUTTING: a diagonal move is allowed only if BOTH orthogonal
 *    cells it squeezes between are free (a robot has width).
 *
 *  Heuristic options:
 *    None    h = 0                       (this IS Dijkstra)
 *    Octile  h = (dx + dy) + (sqrt(2) - 2) * min(dx, dy)
 *            exact cost on an empty 8-connected grid -> admissible
 *
 *  Implement AStarPlanner::plan(start, goal, heuristic) returning the path
 *  cost, the path and the number of EXPANDED nodes (popped, not stale).
 *  Heap ties on f: prefer the LARGER g (deeper node) - it reaches the goal
 *  sooner on open ground.
 *
 *  EXAMPLE
 *    5x5 empty grid, (0,0) -> (4,4)      cost 4*sqrt(2) = 5.657
 *    .....
 *    ####.        (0,0) -> (2,0)   cost 10 (corner cutting at (1,4) is
 *    .....                         forbidden, so every move is orthogonal)
 *
 *  TARGET : O(E log V); Octile must expand <= nodes than None on every test
 * =============================================================================
 */

#include <cmath>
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

enum class Heuristic { None, Octile };

struct SearchResult {
    double cost = 0.0;
    std::vector<Cell> path;
    std::size_t expanded = 0;
};

class AStarPlanner {
public:
    explicit AStarPlanner(std::vector<std::string> grid)
        : grid_(std::move(grid)),
          rows_(static_cast<int>(grid_.size())),
          cols_(grid_.empty() ? 0 : static_cast<int>(grid_[0].size())) {}

    std::optional<SearchResult> plan(Cell start, Cell goal, Heuristic h) const {
        std::priority_queue<OpenEntry, std::vector<OpenEntry>, std::greater<OpenEntry>> open;
        // TODO 1: validate start/goal
        // TODO 2: g(rows_*cols_, +inf), parent(rows_*cols_, -1), g[start] = 0,
        //         push {heuristic(start), 0, start}
        // TODO 3: pop; skip if entry.g > g[cell] (stale); count expanded;
        //         goal -> rebuild path, return
        //         for each of the 8 moves: canMove()? relax with stepCost
        // TODO 4: std::nullopt
        (void)start;
        (void)goal;
        (void)h;
        (void)open;
        return std::nullopt;
    }

private:
    struct OpenEntry {
        double f;
        double g;
        int index;
        // "greater" for a min-heap on f; on equal f the LARGER g must come out first
        bool operator>(const OpenEntry& o) const {
            if (f != o.f) return f > o.f;
            return g < o.g;
        }
    };

    bool isFree(int r, int c) const {
        return r >= 0 && r < rows_ && c >= 0 && c < cols_ && grid_[r][c] == '.';
    }

    // Move from (r, c) by (dr, dc), each in {-1, 0, 1}, not both 0.
    bool canMove(int r, int c, int dr, int dc) const {
        // TODO: target free; for diagonals also (r+dr, c) and (r, c+dc) free
        (void)r;
        (void)c;
        (void)dr;
        (void)dc;
        return false;
    }

    static double heuristic(Heuristic h, Cell a, Cell b) {
        // TODO: None -> 0, Octile -> formula from the description
        (void)h;
        (void)a;
        (void)b;
        return 0.0;
    }

    int index(int r, int c) const { return r * cols_ + c; }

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
static bool near(double a, double b) { return std::fabs(a - b) < 1e-6; }

int main() {
    const double kSqrt2 = std::sqrt(2.0);

    AStarPlanner open({".....", ".....", ".....", ".....", "....."});
    auto a = open.plan({0, 0}, {4, 4}, Heuristic::Octile);
    auto d = open.plan({0, 0}, {4, 4}, Heuristic::None);
    check(a && near(a->cost, 4 * kSqrt2) && a->path.size() == 5, "diagonal on open grid");
    check(a && d && near(a->cost, d->cost), "A* and Dijkstra agree on cost");
    check(a && d && a->expanded < d->expanded, "A* expands fewer nodes");

    AStarPlanner wall({".....",
                       "####.",
                       "....."});
    auto w = wall.plan({0, 0}, {2, 0}, Heuristic::Octile);
    check(w && near(w->cost, 10.0), "no corner cutting around the wall");
    check(w && w->path.front() == Cell{0, 0} && w->path.back() == Cell{2, 0}, "path endpoints");

    AStarPlanner pinch({".#",
                        "#."});
    check(!pinch.plan({0, 0}, {1, 1}, Heuristic::Octile), "diagonal squeeze is blocked");

    AStarPlanner closed({"..#..",
                         "..#..",
                         "..#.."});
    check(!closed.plan({0, 0}, {0, 4}, Heuristic::Octile), "unreachable goal");
    return 0;
}
