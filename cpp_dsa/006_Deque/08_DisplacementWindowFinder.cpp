/*
 * =============================================================================
 *  006_Deque / Problem 08 : Shortest Window Reaching a Net Displacement
 *  Source : Motion Control / Diagnostics (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A linear-rail robot logs its per-tick signed displacement d[i] (mm): it
 *  moves back and forth, so values can be negative. Diagnostics need the
 *  SHORTEST contiguous run of ticks whose net displacement is at least D -
 *  the fastest the axis ever travelled D mm.
 *
 *  Design a DisplacementWindowFinder class:
 *    shortestWindow(d, D) -> {start, length} of the shortest window with
 *                            sum >= D (earliest start on ties),
 *                            or nothing if no window qualifies.
 *
 *  Why the easy two-pointer approach fails: with negative values, growing
 *  the window can DECREASE the sum, so the window is not monotonic.
 *  Use prefix sums P[0..n] and a deque of candidate start indices whose
 *  prefix values are increasing:
 *    - while P[j] - P[front] >= D: record the window, pop_front
 *    - while P[back] >= P[j]: pop_back (a later, lower prefix is a better start)
 *    - push_back(j)
 *  Prove both pops are safe.
 *
 *  EXAMPLES
 *    d = [3, -2, 4, -1, 5], D = 8   -> start 2, length 3   (4 - 1 + 5)
 *    d = [2, -1, 2],        D = 3   -> start 0, length 3
 *    d = [1, 2],            D = 4   -> none
 *    d = [1],               D = 1   -> start 0, length 1
 *  (The bare version is LeetCode 862.)
 *
 *  CONSTRAINTS
 *    1 <= n <= 10^5, |d[i]| <= 10^5, 1 <= D <= 10^9   (use 64-bit prefixes)
 *
 *  TARGET : O(n) time, O(n) memory
 * =============================================================================
 */
