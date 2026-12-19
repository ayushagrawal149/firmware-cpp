/*
 * =============================================================================
 *  016_FenwickTree / Problem 01 : Count of Smaller Numbers After Self
 *  Source : LeetCode 315 (Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an integer array nums, return an integer array counts where
 *  counts[i] is the number of smaller elements to the right of nums[i].
 *
 *  A FENWICK TREE (binary indexed tree, BIT) stores prefix sums in an array
 *  of n + 1 entries and supports
 *      add(i, delta)     O(log n)
 *      prefixSum(i)      O(log n)       sum of positions 1..i
 *  using the lowest set bit trick: i & (-i).
 *
 *  Plan: walk nums from RIGHT to LEFT. Before inserting nums[i], the number
 *  of already-inserted values that are smaller is a prefix sum over the
 *  VALUE axis. Values range from -10^4 to 10^4, so map them to 1-based ranks
 *  first (coordinate compression).
 *
 *  EXAMPLE 1   Input: [5,2,6,1]   Output: [2,1,1,0]
 *  EXAMPLE 2   Input: [-1]        Output: [0]
 *  EXAMPLE 3   Input: [-1,-1]     Output: [0,0]
 *
 *  CONSTRAINTS
 *    1 <= nums.length <= 10^5, -10^4 <= nums[i] <= 10^4
 *
 *  TARGET : O(n log n)
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class FenwickTree {
public:
    explicit FenwickTree(int n) : tree_(n + 1, 0) {}

    // Positions are 1-based: 1 .. n.
    void add(int i, int delta) {
        // TODO: while i < size: tree_[i] += delta; i += i & (-i)
        (void)i;
        (void)delta;
    }

    int prefixSum(int i) const {
        // TODO: while i > 0: sum += tree_[i]; i -= i & (-i)
        (void)i;
        return -1;
    }

private:
    std::vector<int> tree_;
};

class Solution {
public:
    std::vector<int> countSmaller(std::vector<int>& nums) {
        // TODO 1: sorted unique copy of nums -> rank(x) = 1 + lower_bound index
        // TODO 2: FenwickTree bit(numberOfDistinctValues)
        // TODO 3: for i from n-1 down to 0:
        //           counts[i] = bit.prefixSum(rank(nums[i]) - 1)   // strictly smaller
        //           bit.add(rank(nums[i]), 1)
        (void)nums;
        return {};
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
    std::vector<int> a = {5, 2, 6, 1};
    check(s.countSmaller(a) == std::vector<int>{2, 1, 1, 0}, "example 1");
    std::vector<int> b = {-1};
    check(s.countSmaller(b) == std::vector<int>{0}, "single");
    std::vector<int> c = {-1, -1};
    check(s.countSmaller(c) == std::vector<int>{0, 0}, "equal values are not smaller");
    std::vector<int> d = {3, 2, 1, 0, -10000, 10000};
    check(s.countSmaller(d) == std::vector<int>{4, 3, 2, 1, 0, 0}, "extremes");

    FenwickTree ft(8);
    for (int i = 1; i <= 8; ++i) ft.add(i, i);   // values 1..8
    check(ft.prefixSum(8) == 36 && ft.prefixSum(3) == 6 && ft.prefixSum(0) == 0, "Fenwick prefix sums");
    return 0;
}
