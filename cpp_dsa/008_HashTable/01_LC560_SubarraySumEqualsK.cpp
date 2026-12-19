/*
 * =============================================================================
 *  008_HashTable / Problem 01 : Subarray Sum Equals K
 *  Source : LeetCode 560 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of integers nums and an integer k, return the total number
 *  of subarrays whose sum equals k. A subarray is a contiguous non-empty
 *  sequence of elements within an array.
 *
 *  Motion angle: nums = per-tick encoder deltas (they can be negative),
 *  k = a target displacement -> "how many time windows moved the axis by
 *  exactly k counts?"
 *
 *  EXAMPLE 1   Input: nums = [1,1,1], k = 2   Output: 2
 *  EXAMPLE 2   Input: nums = [1,2,3], k = 3   Output: 2
 *
 *  CONSTRAINTS
 *    1 <= nums.length <= 2 * 10^4
 *    -1000 <= nums[i] <= 1000
 *    -10^7 <= k <= 10^7
 *
 *  TARGET : O(n) time with a hash map of prefix-sum frequencies.
 *           (A sliding window does NOT work because values can be negative.)
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    int subarraySum(std::vector<int>& nums, int k) {
        std::unordered_map<int, int> prefixCount;   // prefix sum -> times seen
        prefixCount[0] = 1;                         // the empty prefix
        int prefix = 0;
        int count = 0;
        // TODO: for each x:
        //         prefix += x
        //         count  += number of earlier prefixes equal to (prefix - k)
        //         record prefix in prefixCount
        (void)nums;
        (void)k;
        (void)prefix;
        return count - 1;   // placeholder so the tests fail until you implement it
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    Solution s;
    std::vector<int> a = {1, 1, 1};
    check(s.subarraySum(a, 2) == 2, "example 1");
    std::vector<int> b = {1, 2, 3};
    check(s.subarraySum(b, 3) == 2, "example 2");
    std::vector<int> c = {1, -1, 0};
    check(s.subarraySum(c, 0) == 3, "zero target with negatives");
    std::vector<int> d = {3, 4, 7, 2, -3, 1, 4, 2};
    check(s.subarraySum(d, 7) == 4, "mixed signs");
    std::vector<int> e = {5};
    check(s.subarraySum(e, 4) == 0, "no match");
    return 0;
}
