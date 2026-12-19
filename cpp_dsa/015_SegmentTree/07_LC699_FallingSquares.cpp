/*
 * =============================================================================
 *  015_SegmentTree / Problem 07 : Falling Squares
 *  Source : LeetCode 699 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  There are several squares being dropped onto the X-axis of a 2D plane.
 *
 *  You are given a 2D integer array positions where positions[i] =
 *  [left_i, sideLength_i] represents the i-th square with a side length of
 *  sideLength_i that is dropped with its left edge aligned with X-coordinate
 *  left_i.
 *
 *  Each square is dropped one at a time from a height above any landed
 *  squares. It then falls downward (negative Y direction) until it either
 *  lands on the top side of another square or on the X-axis. A square
 *  brushing the left/right side of another square does not count as landing
 *  on it. Once it lands, it freezes in place and cannot be moved.
 *
 *  After each square is dropped, you must record the height of the current
 *  tallest stack of squares. Return an integer array ans where ans[i]
 *  represents the height described above after dropping the i-th square.
 *
 *  Implement it in LeetCode form:
 *      class Solution {
 *      public:
 *          std::vector<int> fallingSquares(std::vector<std::vector<int>>& positions);
 *      };
 *
 *  (Motion angle: a palletising robot stacking boxes of different widths
 *   along a conveyor needs exactly this height map.)
 *
 *  EXAMPLE 1
 *    Input : positions = [[1,2],[2,3],[6,1]]
 *    Output: [2,5,5]
 *  EXAMPLE 2
 *    Input : positions = [[100,100],[200,100]]
 *    Output: [100,100]
 *
 *  CONSTRAINTS
 *    1 <= positions.length <= 1000
 *    1 <= left_i <= 10^8
 *    1 <= sideLength_i <= 10^6
 *
 *  TARGET : O(n log n). The x-range is huge, so COORDINATE-COMPRESS every
 *           left and right edge first, then use a segment tree with
 *           range-assign (lazy) and range-max over the compressed cells.
 *           Be careful: a square covers [left, left + side), half-open.
 * =============================================================================
 */
