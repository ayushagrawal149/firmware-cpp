/*
 * =============================================================================
 *  016_FenwickTree / Problem 07 : Reverse Pairs
 *  Source : LeetCode 493 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an integer array nums, return the number of reverse pairs in the
 *  array.
 *
 *  A reverse pair is a pair (i, j) where:
 *    0 <= i < j < nums.length and
 *    nums[i] > 2 * nums[j].
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int reversePairs(std::vector<int>& nums); };
 *
 *  EXAMPLE 1
 *    Input : nums = [1,3,2,3,1]
 *    Output: 2           (indices (1,4) and (3,4))
 *  EXAMPLE 2
 *    Input : nums = [2,4,3,5,1]
 *    Output: 3           (indices (1,4), (2,4) and (3,4))
 *
 *  CONSTRAINTS
 *    1 <= nums.length <= 5 * 10^4
 *    -2^31 <= nums[i] <= 2^31 - 1
 *
 *  TARGET : O(n log n). Solve it with a Fenwick tree: compress the values
 *           of nums[i] AND 2 * nums[j] together (use long long: 2 * nums[j]
 *           overflows int), then scan left to right counting earlier values
 *           strictly greater than 2 * nums[j]. Then solve it again with merge
 *           sort and compare.
 * =============================================================================
 */
