/*
 * =============================================================================
 *  008_HashTable / Problem 07 : Max Points on a Line
 *  Source : LeetCode 149 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of points where points[i] = [x_i, y_i] represents a point on
 *  the X-Y plane, return the maximum number of points that lie on the same
 *  straight line.
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int maxPoints(std::vector<std::vector<int>>& points); };
 *
 *  (Motion angle: finding the dominant straight wall in a 2D lidar scan is
 *   the same question - real systems use RANSAC/Hough, which are built on
 *   this counting idea.)
 *
 *  EXAMPLE 1
 *    Input : points = [[1,1],[2,2],[3,3]]
 *    Output: 3
 *  EXAMPLE 2
 *    Input : points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
 *    Output: 4
 *
 *  CONSTRAINTS
 *    1 <= points.length <= 300
 *    points[i].length == 2
 *    -10^4 <= x_i, y_i <= 10^4
 *    All the points are unique.
 *
 *  TARGET : O(n^2) time. For each anchor point, count the other points by
 *           SLOPE in a hash map. Do NOT key the map on a double: represent
 *           the slope as a reduced fraction (dy/g, dx/g) with a normalised
 *           sign, and handle vertical lines.
 * =============================================================================
 */
