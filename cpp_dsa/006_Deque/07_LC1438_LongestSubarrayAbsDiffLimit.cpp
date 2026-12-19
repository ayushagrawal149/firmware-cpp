/*
 * =============================================================================
 *  006_Deque / Problem 07 : Longest Continuous Subarray With Absolute Diff
 *                           Less Than or Equal to Limit
 *  Source : LeetCode 1438 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of integers nums and an integer limit, return the size of
 *  the longest non-empty subarray such that the absolute difference between
 *  any two elements of this subarray is less than or equal to limit.
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int longestSubarray(std::vector<int>& nums, int limit); };
 *
 *  (Motion angle: "longest stretch where the measured speed stayed within a
 *   band of `limit`" - a steady-state detector for a cruise controller.)
 *
 *  EXAMPLE 1   Input: nums = [8,2,4,7], limit = 4               Output: 2
 *  EXAMPLE 2   Input: nums = [10,1,2,4,7,2], limit = 5          Output: 4
 *  EXAMPLE 3   Input: nums = [4,2,2,2,4,4,2,2], limit = 0       Output: 3
 *
 *  CONSTRAINTS
 *    1 <= nums.length <= 10^5
 *    1 <= nums[i] <= 10^9
 *    0 <= limit <= 10^9
 *
 *  TARGET : O(n) with two monotonic deques (window max and window min)
 *           and a two-pointer window.
 * =============================================================================
 */
