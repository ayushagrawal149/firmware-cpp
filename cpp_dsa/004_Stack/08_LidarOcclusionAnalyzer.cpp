/*
 * =============================================================================
 *  004_Stack / Problem 08 : Lidar Occlusion Analyzer (Monotonic Stack)
 *  Source : Motion Planning / Perception (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A side-facing lidar on an autonomous truck produces, for each beam in
 *  left-to-right order, the height of the obstacle it hits:
 *      heights[0], heights[1], ..., heights[n-1]    (all distinct)
 *
 *  Design a LidarOcclusionAnalyzer class that computes, for every beam i:
 *
 *    1. nextTaller[i]  : index of the first beam to the RIGHT whose obstacle
 *                        is taller than heights[i], or -1.
 *    2. visibleCount[i]: imagine a sensor on top of obstacle i looking right,
 *                        horizontally. It can see obstacle j (j > i) when every
 *                        obstacle strictly between i and j is shorter than
 *                        BOTH heights[i] and heights[j]. Count the visible
 *                        obstacles. (Same rule as LeetCode 1944.)
 *
 *  EXAMPLE
 *    heights      = [10, 6, 8, 5, 11, 9]
 *    nextTaller   = [ 4, 2, 4, 4, -1, -1]
 *    visibleCount = [ 3, 1, 2, 1,  1,  0]
 *      beam 0 (10) sees 6, 8 and 11 - 5 is hidden behind 8, 9 behind 11
 *
 *  CONSTRAINTS
 *    1 <= n <= 10^5, heights are distinct positive integers
 *
 *  TARGET : O(n) for each query type (each index is pushed/popped once).
 *           Explain why a brute-force O(n^2) scan is too slow at 20 Hz with
 *           n = 10^5 beams.
 * =============================================================================
 */
