/*
 * =============================================================================
 *  004_Stack / Problem 07 : Largest Rectangle in Histogram
 *  Source : LeetCode 84 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of integers heights representing the histogram's bar
 *  heights where the width of each bar is 1, return the area of the largest
 *  rectangle in the histogram.
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int largestRectangleArea(std::vector<int>& heights); };
 *
 *  EXAMPLE 1
 *    Input : heights = [2,1,5,6,2,3]
 *    Output: 10        (bars 5 and 6, width 2, height 5)
 *  EXAMPLE 2
 *    Input : heights = [2,4]
 *    Output: 4
 *
 *  CONSTRAINTS
 *    1 <= heights.length <= 10^5
 *    0 <= heights[i] <= 10^4
 *
 *  TARGET : O(n) time with a monotonic stack.
 *
 *  FOLLOW-UP (motion planning): LeetCode 85 "Maximal Rectangle" applies this
 *  row by row to a 0/1 occupancy grid to find the largest free rectangle,
 *  e.g. the biggest clear parking area for a robot. Try it next.
 * =============================================================================
 */
