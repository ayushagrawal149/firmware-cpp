/*
 * =============================================================================
 *  001_Array / Problem 07 : Trapping Rain Water
 *  Source : LeetCode 42 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given n non-negative integers representing an elevation map where the width
 *  of each bar is 1, compute how much water it can trap after raining.
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int trap(std::vector<int>& height); };
 *
 *  EXAMPLE 1
 *    Input : height = [0,1,0,2,1,0,1,3,2,1,2,1]
 *    Output: 6
 *  EXAMPLE 2
 *    Input : height = [4,2,0,3,2,5]
 *    Output: 9
 *
 *  CONSTRAINTS
 *    n == height.length
 *    1 <= n <= 2 * 10^4
 *    0 <= height[i] <= 10^5
 *
 *  TARGET : O(n) time, O(1) extra space (two pointers).
 *           First get an O(n)-space version working with leftMax/rightMax
 *           arrays, then optimise.
 * =============================================================================
 */
