/*
 * =============================================================================
 *  005_Queue / Problem 06 : Brushfire Clearance Map (Multi-Source BFS)
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Planners prefer paths that stay far from obstacles. The "brushfire"
 *  algorithm computes, for every free cell of an occupancy grid, its distance
 *  (number of 4-connected steps) to the nearest obstacle cell.
 *
 *  Implement ClearanceMap built from a grid ('.' free, '#' obstacle) and a
 *  flag `borderIsObstacle`:
 *    - false: only '#' cells are obstacles. If the grid has no obstacle at
 *      all, every cell's clearance is "infinite" (report -1).
 *    - true : the ring of cells just OUTSIDE the grid also counts as
 *      obstacles, so a border cell has clearance at most 1.
 *  Obstacle cells have clearance 0.
 *
 *  Queries:
 *    clearance(r, c)
 *    countAtLeast(k)       number of free cells with clearance >= k
 *    safestCell()          free cell with the largest clearance
 *                          (first in row-major order on ties)
 *
 *  EXAMPLE
 *      . . . . .
 *      . # . . .
 *      . . . . .
 *    borderIsObstacle = false:
 *      2 1 2 3 4
 *      1 0 1 2 3
 *      2 1 2 3 4         safestCell = (0,4), clearance 4
 *    borderIsObstacle = true:
 *      1 1 1 1 1
 *      1 0 1 2 1
 *      1 1 1 1 1         safestCell = (1,3), clearance 2
 *
 *  TARGET : O(R * C) - ONE BFS seeded with every obstacle, NOT one BFS per cell
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class ClearanceMap
//       public:
//         ClearanceMap(const std::vector<std::string>& grid, bool borderIsObstacle);
//         int clearance(int r, int c) const;
//         std::size_t countAtLeast(int k) const;
//         std::pair<int, int> safestCell() const;
//       private:
//         void computeBrushfire();
//         int rows_, cols_;
//         bool border_;
//         std::vector<std::string> grid_;
//         std::vector<int> dist_;          // flat array, -1 = not reached
//
//  2. Seeding: push every '#' with distance 0.
//     For the border option you do not need fake cells: seed every BORDER
//     free cell with distance 1 (it is one step from the outside ring), as
//     long as that is smaller than what it already has.
//
//  3. Standard BFS relaxation: pop cell, for each free in-bounds neighbour
//     with dist == -1, set dist = dist[cell] + 1 and push.
//     Why is the first visit already the minimum? (All seeds start at
//     distance 0 or 1 - think about what that means for the queue order;
//     push the distance-0 seeds before the distance-1 seeds!)
//
//  4. Flat indexing: idx = r * cols_ + c. One allocation, cache friendly.
//
//  5. main(): both examples, an empty-of-obstacles grid with and without the
//     border flag, and a 1x1 grid.
// ----------------------------------------------------------------------------

#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// Write your code below.
