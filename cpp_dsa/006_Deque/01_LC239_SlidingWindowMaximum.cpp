/*
 * =============================================================================
 *  006_Deque / Problem 01 : Sliding Window Maximum
 *  Source : LeetCode 239 (Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  You are given an array of integers nums and a sliding window of size k
 *  which moves from the very left of the array to the very right. You can
 *  only see the k numbers in the window. Each time the window moves right by
 *  one position, report the maximum of the window.
 *
 *  Motion angle: "peak motor current over the last k samples" for an
 *  over-current monitor is exactly this computation.
 *
 *  EXAMPLE 1
 *    Input : nums = [1,3,-1,-3,5,3,6,7], k = 3
 *    Output: [3,3,5,5,6,7]
 *  EXAMPLE 2
 *    Input : nums = [1], k = 1
 *    Output: [1]
 *
 *  CONSTRAINTS
 *    1 <= nums.length <= 10^5
 *    -10^4 <= nums[i] <= 10^4
 *    1 <= k <= nums.length
 *
 *  TARGET : O(n) with a MONOTONIC DEQUE of indices
 * =============================================================================
 */

#include <deque>
#include <iostream>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<int> maxSlidingWindow(std::vector<int>& nums, int k) {
        std::deque<int> window;   // indices; their values are decreasing front -> back
        std::vector<int> result;
        // TODO: for each index i
        //   1. pop_front while the front index has left the window (<= i - k)
        //   2. pop_back while nums[back] <= nums[i]  (they can never be a max again)
        //   3. push_back(i)
        //   4. once i >= k - 1, the front is the max of the current window
        (void)nums;
        (void)k;
        (void)window;
        return result;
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
    std::vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    check(s.maxSlidingWindow(a, 3) == std::vector<int>{3, 3, 5, 5, 6, 7}, "example 1");
    std::vector<int> b = {1};
    check(s.maxSlidingWindow(b, 1) == std::vector<int>{1}, "single element");
    std::vector<int> c = {9, 8, 7};
    check(s.maxSlidingWindow(c, 2) == std::vector<int>{9, 8}, "decreasing input");
    std::vector<int> d = {1, 3, 1, 2, 0, 5};
    check(s.maxSlidingWindow(d, 3) == std::vector<int>{3, 3, 2, 5}, "max expires");
    std::vector<int> e = {4, 4, 4};
    check(s.maxSlidingWindow(e, 2) == std::vector<int>{4, 4}, "duplicates");
    return 0;
}
