/*
 * =============================================================================
 *  005_Queue / Problem 01 : Rotting Oranges (Multi-Source BFS)
 *  Source : LeetCode 994 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  You are given an m x n grid where each cell can have one of three values:
 *    0 : an empty cell
 *    1 : a fresh orange
 *    2 : a rotten orange
 *  Every minute, any fresh orange that is 4-directionally adjacent to a
 *  rotten orange becomes rotten.
 *
 *  Return the minimum number of minutes that must elapse until no cell has a
 *  fresh orange. If this is impossible, return -1.
 *
 *  Motion angle: replace "rotten" with "hazard" and this is how a robot
 *  predicts how fast a spill or fire spreads across a floor map.
 *
 *  EXAMPLE 1   Input: [[2,1,1],[1,1,0],[0,1,1]]   Output: 4
 *  EXAMPLE 2   Input: [[2,1,1],[0,1,1],[1,0,1]]   Output: -1
 *  EXAMPLE 3   Input: [[0,2]]                     Output: 0
 *
 *  CONSTRAINTS
 *    1 <= m, n <= 10
 *    grid[i][j] is 0, 1, or 2
 *
 *  TARGET : O(m * n) - one BFS seeded with ALL rotten oranges at time 0
 * =============================================================================
 */

#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    int orangesRotting(std::vector<std::vector<int>>& grid) {
        std::queue<std::pair<int, int>> frontier;
        int fresh = 0;
        int minutes = 0;
        // TODO 1: push every rotten cell into the queue, count fresh cells
        // TODO 2: BFS level by level (process queue.size() items per minute);
        //         rot fresh neighbours, decrement fresh, push them
        //         - only count a minute if something rotted in that level
        // TODO 3: return fresh == 0 ? minutes : -1
        (void)grid;
        (void)frontier;
        (void)fresh;
        (void)minutes;
        return -2;   // placeholder so every test fails until you implement it
    }

private:
    static constexpr int kDr[4] = {-1, 0, 1, 0};
    static constexpr int kDc[4] = {0, 1, 0, -1};
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    Solution s;
    std::vector<std::vector<int>> a = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}};
    check(s.orangesRotting(a) == 4, "example 1");
    std::vector<std::vector<int>> b = {{2, 1, 1}, {0, 1, 1}, {1, 0, 1}};
    check(s.orangesRotting(b) == -1, "unreachable fresh orange");
    std::vector<std::vector<int>> c = {{0, 2}};
    check(s.orangesRotting(c) == 0, "no fresh oranges");
    std::vector<std::vector<int>> d = {{2, 1, 1, 1, 2}};
    check(s.orangesRotting(d) == 2, "two sources meet in the middle");
    std::vector<std::vector<int>> e = {{1}};
    check(s.orangesRotting(e) == -1, "fresh with no rotten source");
    return 0;
}
