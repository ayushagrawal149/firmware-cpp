/*
 * =============================================================================
 *  012_Graph / Problem 04 : Occupancy-Grid Obstacle Clusterer
 *  Source : Motion Planning / Perception (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  After each lidar scan, occupied cells of the local grid must be grouped
 *  into OBSTACLES so the tracker can follow each one. Two occupied cells
 *  belong to the same obstacle when they are neighbours - 8-connected by
 *  default (diagonal contact counts), optionally 4-connected.
 *
 *  For every cluster report: number of cells, bounding box
 *  (minRow, minCol, maxRow, maxCol) and centroid (mean row, mean col).
 *  Ignore clusters smaller than minCells (sensor noise). Sort the result by
 *  cell count descending, ties by (minRow, minCol) ascending.
 *
 *  Use ITERATIVE BFS (std::queue): a 2000 x 2000 grid full of one obstacle
 *  would overflow the call stack with recursive DFS.
 *
 *  EXAMPLE   '#' = occupied
 *      # # . . #
 *      # . . . #
 *      . . # # .
 *      . . . . .
 *      # # . . .
 *
 *    8-connected, minCells 1 -> 3 clusters:
 *      B: (0,4) (1,4) (2,3) (2,2)   size 4, box rows 0-2 cols 2-4,
 *                                   centroid (1.25, 3.25)
 *      A: (0,0) (0,1) (1,0)         size 3
 *      C: (4,0) (4,1)               size 2
 *    4-connected -> 4 clusters (B splits into {(0,4),(1,4)} and {(2,2),(2,3)})
 *    8-connected, minCells 3 -> [B, A]
 *
 *  TARGET : O(R * C) time, O(R * C) visited memory
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. enum class Connectivity { Four, Eight };
//
//  2. struct Cluster {
//       std::size_t cells;
//       int minRow, minCol, maxRow, maxCol;
//       double centroidRow, centroidCol;
//     };
//
//  3. class ObstacleClusterer
//       public:
//         ObstacleClusterer(Connectivity conn, std::size_t minCells);
//         std::vector<Cluster> cluster(const std::vector<std::string>& grid) const;
//       private:
//         Cluster flood(const std::vector<std::string>& grid, int r, int c,
//                       std::vector<char>& visited) const;
//         const std::vector<std::pair<int,int>>& offsets() const;
//
//  4. Keep two static offset tables (4 and 8 neighbours) and pick one -
//     the BFS code itself must not change between connectivities.
//
//  5. Inside flood(): accumulate count, sumRow, sumCol and the min/max as
//     you pop cells; compute the centroid at the end.
//
//  6. Mark visited when PUSHING (see 01_LC200 - same reason).
//
//  7. main(): the example with both connectivities and minCells 3,
//     an empty grid, a grid with no obstacles, and a full grid.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// Write your code below.
