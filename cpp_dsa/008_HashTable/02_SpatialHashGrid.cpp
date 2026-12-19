/*
 * =============================================================================
 *  008_HashTable / Problem 02 : Spatial Hash Grid for Obstacle Queries
 *  Source : Motion Planning / Collision Checking (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A local planner checks thousands of candidate robot positions per cycle
 *  against hundreds of moving circular obstacles. Checking every obstacle
 *  every time is O(n). A SPATIAL HASH divides the plane into square cells of
 *  side `cellSize` and stores, per cell, the obstacles whose bounding box
 *  overlaps that cell. Only occupied cells are stored (unordered_map), so
 *  the world can be unbounded and coordinates can be negative.
 *
 *  Implement SpatialHashGrid:
 *    insert(o)        add obstacle o (id, x, y, radius) to EVERY cell its
 *                     bounding box overlaps. Inserting an existing id moves it
 *                     (remove the old entry first).
 *    remove(id)       false if unknown. Erase cells that become empty.
 *    queryRadius(x, y, r)
 *                     ids of obstacles whose circle intersects the query
 *                     circle, sorted ascending, no duplicates
 *    occupiedCells()
 *
 *  You must also write the hash functor for the (cx, cy) cell key.
 *
 *  EXAMPLE  (cellSize 1.0)
 *    insert 1 (0.5, 0.5) r0.2     insert 2 (2.5, 0.5) r0.2
 *    insert 3 (-0.5,-0.5) r0.3    insert 4 (10, 10)   r3
 *    queryRadius(0, 0, 1)   -> [1, 3]
 *    queryRadius(8, 8, 0.5) -> [4]
 *    remove(1); queryRadius(0, 0, 1) -> [3]
 *
 *  TARGET : O(cells overlapped) insert/remove, O(cells in query box + hits) query
 * =============================================================================
 */

#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Obstacle {
    int id = 0;
    double x = 0.0;
    double y = 0.0;
    double radius = 0.0;
};

struct CellKey {
    int cx = 0;
    int cy = 0;
    bool operator==(const CellKey& o) const { return cx == o.cx && cy == o.cy; }
};

struct CellKeyHash {
    std::size_t operator()(const CellKey& k) const noexcept {
        // TODO: combine std::hash<int>{}(k.cx) and std::hash<int>{}(k.cy).
        //       A good combine: h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2)).
        //       Question: returning 0 here is still CORRECT - why is it a
        //       disaster for performance?
        (void)k;
        return 0;
    }
};

class SpatialHashGrid {
public:
    explicit SpatialHashGrid(double cellSize) : cellSize_(cellSize) {}

    void insert(const Obstacle& o) {
        // TODO: if o.id exists -> remove it first
        //       for every cell from cellOf(x - r, y - r) to cellOf(x + r, y + r):
        //           cells_[key].push_back(o.id)
        //       obstacles_[o.id] = o
        (void)o;
    }

    bool remove(int id) {
        // TODO: look up the obstacle, remove its id from every overlapped cell,
        //       erase cells that become empty, erase it from obstacles_
        (void)id;
        return false;
    }

    std::vector<int> queryRadius(double x, double y, double r) const {
        // TODO: visit every cell of the query circle's bounding box, test each
        //       candidate with an exact circle-circle check, sort + unique
        (void)x;
        (void)y;
        (void)r;
        return {};
    }

    std::size_t occupiedCells() const { return cells_.size(); }

private:
    CellKey cellOf(double x, double y) const {
        // TODO: use std::floor - plain int casting truncates toward zero and
        //       puts -0.5 into cell 0 instead of cell -1
        (void)x;
        (void)y;
        return {};
    }

    double cellSize_;
    std::unordered_map<CellKey, std::vector<int>, CellKeyHash> cells_;
    std::unordered_map<int, Obstacle> obstacles_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    SpatialHashGrid grid(1.0);
    grid.insert({1, 0.5, 0.5, 0.2});
    grid.insert({2, 2.5, 0.5, 0.2});
    grid.insert({3, -0.5, -0.5, 0.3});
    grid.insert({4, 10.0, 10.0, 3.0});

    check(grid.queryRadius(0, 0, 1) == std::vector<int>{1, 3}, "neighbours incl. negative coords");
    check(grid.queryRadius(8, 8, 0.5) == std::vector<int>{4}, "large obstacle spans cells");
    check(grid.queryRadius(50, 50, 1).empty(), "empty region");

    check(grid.remove(1), "remove existing");
    check(!grid.remove(1), "remove twice");
    check(grid.queryRadius(0, 0, 1) == std::vector<int>{3}, "removed obstacle gone");

    grid.insert({2, 0.2, 0.2, 0.1});   // obstacle 2 moved
    check(grid.queryRadius(0, 0, 1) == std::vector<int>{2, 3}, "moved obstacle found");
    check(grid.queryRadius(2.5, 0.5, 0.1).empty(), "old position cleaned up");

    grid.remove(2);
    grid.remove(3);
    grid.remove(4);
    check(grid.occupiedCells() == 0, "empty cells erased");

    CellKeyHash h;
    check(h({1, 2}) != h({2, 1}), "hash is not symmetric");
    return 0;
}
