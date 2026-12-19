/*
 * =============================================================================
 *  005_Queue / Problem 10 : Frontier-Based Exploration
 *  Source : Motion Planning / SLAM (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot mapping an unknown building keeps an occupancy grid where every
 *  cell is -1 (unknown), 0 (free) or 1 (occupied). To explore efficiently it
 *  drives to FRONTIERS: free cells that touch (4-neighbour) at least one
 *  unknown cell.
 *
 *  Design a FrontierExplorer class that, given the grid and the robot cell:
 *
 *  1. nearestFrontier(): BFS from the robot through FREE cells only (4-way,
 *     neighbour order N, E, S, W). Return the first frontier cell reached
 *     and its path distance, or nothing if no frontier is reachable
 *     (exploration complete).
 *
 *  2. frontierRegions(): group ALL frontier cells into regions of
 *     8-connected frontier cells (a second BFS / flood fill). For every
 *     region return its size and centroid; sort regions by size descending.
 *     Regions smaller than a minimum size (constructor parameter) are
 *     ignored as noise.
 *
 *  EXAMPLE (minRegionSize = 1)
 *       0  0 -1
 *       0  1 -1
 *       0  0  0          robot at (2,0)
 *
 *    frontier cells: (0,1) and (2,2)
 *    nearestFrontier() -> (2,2), distance 2
 *    frontierRegions() -> two regions of size 1: centroids (0,1) and (2,2)
 *
 *  CONSTRAINTS
 *    up to 2000 x 2000 cells; the robot cell is always free
 *
 *  TARGET : O(R * C) for each query
 * =============================================================================
 */
