/*
 * =============================================================================
 *  014_UnionFind / Problem 02 : Incremental Obstacle Map
 *  Source : Motion Planning / Mapping (Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot builds its occupancy map one lidar hit at a time. Every new hit
 *  marks one cell OCCUPIED. After each hit the planner wants to know how many
 *  separate obstacles (4-connected clusters of occupied cells) exist, and how
 *  big the largest one is.
 *
 *  Re-running BFS over the whole map after every hit is O(R*C) per hit.
 *  With union-find each hit costs O(alpha): the new cell starts as its own
 *  cluster (count + 1), then it is united with every occupied neighbour
 *  (count - 1 for each successful merge).
 *
 *  Implement IncrementalObstacleMap(rows, cols):
 *    markOccupied(r, c) -> number of clusters after this hit
 *                          (marking an already occupied cell changes nothing;
 *                           out-of-bounds -> throw std::out_of_range)
 *    clusterCount()
 *    largestCluster()   -> cells in the biggest cluster (0 if none)
 *    sameObstacle(r1, c1, r2, c2) -> both occupied and in one cluster
 *
 *  EXAMPLE  (3 x 3)
 *    mark (0,0) -> 1     mark (0,1) -> 1     mark (1,2) -> 2
 *    mark (2,1) -> 3     mark (1,1) -> 1     (joins all three)
 *    mark (0,0) -> 1     (already occupied)
 *    largestCluster() = 5
 *  (This is LeetCode 305, Number of Islands II.)
 *
 *  TARGET : O(alpha(R*C)) per hit, O(R*C) memory
 * =============================================================================
 */

#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

class DisjointSet {
public:
    explicit DisjointSet(int n) : parent_(n), size_(n, 1) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        // TODO: path compression (write it again from memory)
        return x;   // placeholder (safe index) - replace with the real find
    }

    bool unite(int a, int b) {
        // TODO: union by size; return whether a merge happened
        (void)a;
        (void)b;
        return false;
    }

    int sizeOf(int x) { return size_[find(x)]; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
};

class IncrementalObstacleMap {
public:
    IncrementalObstacleMap(int rows, int cols)
        : rows_(rows), cols_(cols), occupied_(rows * cols, false), dsu_(rows * cols) {}

    int markOccupied(int r, int c) {
        // TODO 1: bounds check; already occupied -> return clusters_
        // TODO 2: occupied, ++clusters_, update largest_
        // TODO 3: for each occupied 4-neighbour: if dsu_.unite(...) -> --clusters_;
        //         after merging update largest_ with dsu_.sizeOf(cell)
        (void)r;
        (void)c;
        return -1;
    }

    int clusterCount() const { return clusters_; }

    int largestCluster() const { return largest_; }

    bool sameObstacle(int r1, int c1, int r2, int c2) {
        // TODO: both in bounds, both occupied, same root
        (void)r1;
        (void)c1;
        (void)r2;
        (void)c2;
        return false;
    }

private:
    int index(int r, int c) const { return r * cols_ + c; }
    bool inBounds(int r, int c) const { return r >= 0 && r < rows_ && c >= 0 && c < cols_; }

    static constexpr int kDr[4] = {-1, 0, 1, 0};
    static constexpr int kDc[4] = {0, 1, 0, -1};

    int rows_;
    int cols_;
    std::vector<bool> occupied_;
    DisjointSet dsu_;
    int clusters_ = 0;
    int largest_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    IncrementalObstacleMap m(3, 3);
    std::vector<int> counts;
    counts.push_back(m.markOccupied(0, 0));
    counts.push_back(m.markOccupied(0, 1));
    counts.push_back(m.markOccupied(1, 2));
    counts.push_back(m.markOccupied(2, 1));
    check(counts == std::vector<int>{1, 1, 2, 3}, "LeetCode 305 sequence");
    check(m.largestCluster() == 2, "largest before the bridge");
    check(!m.sameObstacle(0, 0, 2, 1), "separate obstacles");

    check(m.markOccupied(1, 1) == 1, "bridge cell merges three clusters");
    check(m.largestCluster() == 5 && m.sameObstacle(0, 0, 2, 1), "merged obstacle");
    check(m.markOccupied(0, 0) == 1 && m.largestCluster() == 5, "duplicate hit ignored");
    check(!m.sameObstacle(0, 0, 2, 2), "free cell is not part of an obstacle");

    bool threw = false;
    try { m.markOccupied(3, 0); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "out of bounds throws");

    IncrementalObstacleMap big(500, 500);
    int last = 0;
    for (int r = 0; r < 500; r += 2)
        for (int c = 0; c < 500; ++c) last = big.markOccupied(r, c);
    check(last == 250 && big.largestCluster() == 500, "250 horizontal walls");
    return 0;
}
