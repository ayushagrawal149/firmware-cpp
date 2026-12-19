/*
 * =============================================================================
 *  012_Graph / Problem 01 : Number of Islands (DFS and BFS)
 *  Source : LeetCode 200 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an m x n 2D binary grid which represents a map of '1's (land) and
 *  '0's (water), return the number of islands. An island is surrounded by
 *  water and is formed by connecting adjacent lands horizontally or
 *  vertically. You may assume all four edges of the grid are surrounded by
 *  water.
 *
 *  A grid IS a graph: every cell is a node, edges join 4-neighbours. Counting
 *  islands = counting CONNECTED COMPONENTS. Implement it BOTH ways - this is
 *  the most common BFS/DFS interview question:
 *    numIslandsDFS : recursive depth-first "sink the island"
 *    numIslandsBFS : iterative breadth-first with std::queue
 *
 *  Motion angle: count separate obstacle blobs in an occupancy grid.
 *
 *  EXAMPLE 1                      EXAMPLE 2
 *    1 1 1 1 0                      1 1 0 0 0
 *    1 1 0 1 0                      1 1 0 0 0
 *    1 1 0 0 0                      0 0 1 0 0
 *    0 0 0 0 0                      0 0 0 1 1
 *    Output: 1                      Output: 3
 *
 *  CONSTRAINTS
 *    1 <= m, n <= 300, grid[i][j] is '0' or '1'
 *
 *  TARGET : O(m * n) time. Interview discussion: the DFS recursion depth can
 *           reach m * n = 90 000 frames - why can that crash, and why does
 *           BFS not have that problem?
 * =============================================================================
 */

#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    // LeetCode entry point
    int numIslands(std::vector<std::vector<char>>& grid) { return numIslandsBFS(grid); }

    // Takes a COPY so the caller's grid is not modified.
    int numIslandsDFS(std::vector<std::vector<char>> grid) {
        int count = 0;
        // TODO: scan every cell; on a '1': ++count and sinkDFS from it
        (void)grid;
        return count - 1;   // placeholder so the tests fail until you implement it
    }

    int numIslandsBFS(std::vector<std::vector<char>> grid) {
        int count = 0;
        // TODO: same scan, but call sinkBFS
        (void)grid;
        return count - 1;   // placeholder so the tests fail until you implement it
    }

private:
    // Turn the whole island containing (r, c) into water, recursively.
    void sinkDFS(std::vector<std::vector<char>>& grid, int r, int c) {
        // TODO: return if out of bounds or not '1'; mark '0'; recurse 4 ways
        (void)grid;
        (void)r;
        (void)c;
    }

    // Same, with a queue. Mark a cell when you PUSH it, not when you pop it,
    // otherwise the same cell is queued many times.
    void sinkBFS(std::vector<std::vector<char>>& grid, int r, int c) {
        std::queue<std::pair<int, int>> q;
        // TODO
        (void)grid;
        (void)r;
        (void)c;
        (void)q;
    }

    static constexpr int kDr[4] = {-1, 0, 1, 0};
    static constexpr int kDc[4] = {0, 1, 0, -1};
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

static std::vector<std::vector<char>> parse(const std::vector<std::string>& rows) {
    std::vector<std::vector<char>> g;
    for (const auto& r : rows) g.emplace_back(r.begin(), r.end());
    return g;
}

int main() {
    Solution s;
    auto g1 = parse({"11110", "11010", "11000", "00000"});
    auto g2 = parse({"11000", "11000", "00100", "00011"});
    auto g3 = parse({"10101", "01010", "10101"});   // diagonals do NOT connect
    auto g4 = parse({"0"});

    check(s.numIslandsDFS(g1) == 1, "DFS example 1");
    check(s.numIslandsBFS(g1) == 1, "BFS example 1");
    check(s.numIslandsDFS(g2) == 3, "DFS example 2");
    check(s.numIslandsBFS(g2) == 3, "BFS example 2");
    check(s.numIslandsDFS(g3) == 8 && s.numIslandsBFS(g3) == 8, "checkerboard");
    check(s.numIslandsDFS(g4) == 0 && s.numIslandsBFS(g4) == 0, "all water");
    check(s.numIslands(g2) == 3 && g2[0][0] == '1', "caller's grid untouched");
    return 0;
}
