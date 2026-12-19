/*
 * =============================================================================
 *  014_UnionFind / Problem 08 : Traversability Monitor (Percolation)
 *  Source : Motion Planning / Exploration (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A rover maps a strip of terrain R rows x C columns. Initially every cell
 *  is UNKNOWN (treated as blocked). As the mapper confirms cells as
 *  traversable, they are revealed one at a time. The mission can start as
 *  soon as there is a 4-connected path of traversable cells from ANY cell of
 *  the top row to ANY cell of the bottom row.
 *
 *  Design a TraversabilityMonitor class:
 *    reveal(r, c) -> bool        whether top and bottom are connected after
 *                                this reveal (revealing twice is harmless)
 *    percolates()
 *    firstPercolationStep()      1-based index of the reveal that first
 *                                connected top and bottom, or -1
 *    regions()                   number of connected traversable regions
 *
 *  Trick: add two VIRTUAL nodes, TOP and BOTTOM. Every revealed top-row cell
 *  is united with TOP, every revealed bottom-row cell with BOTTOM. Then
 *  "percolates" is a single find(TOP) == find(BOTTOM). (Careful: regions()
 *  must not count the virtual nodes.)
 *
 *  EXAMPLE  (3 x 3)
 *    reveal (0,1) -> false   reveal (1,1) -> false
 *    reveal (2,2) -> false   reveal (2,1) -> true
 *    firstPercolationStep() = 4      regions() = 1
 *
 *  FOLLOW-UP
 *    LeetCode 1970 "Last Day Where You Can Still Cross" is the REVERSE:
 *    cells become blocked over time. Union-find cannot un-union - so process
 *    the days BACKWARDS (unblocking cells). Implement it.
 *
 *  TARGET : O(alpha(R*C)) per reveal
 * =============================================================================
 */
