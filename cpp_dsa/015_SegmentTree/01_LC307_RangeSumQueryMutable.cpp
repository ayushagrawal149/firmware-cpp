/*
 * =============================================================================
 *  015_SegmentTree / Problem 01 : Range Sum Query - Mutable
 *  Source : LeetCode 307 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an integer array nums, handle multiple queries of the following types:
 *    1. Update the value of an element in nums.
 *    2. Calculate the sum of the elements of nums between indices left and
 *       right inclusive where left <= right.
 *
 *  Implement the NumArray class:
 *    NumArray(int[] nums)            initialise the object
 *    void update(int index, int val) set nums[index] = val
 *    int sumRange(int left, int right) sum of nums[left..right]
 *
 *  Motion angle: per-segment travel energy along a route, re-estimated as
 *  traffic changes; "energy needed from segment l to r" is a range sum.
 *
 *  EXAMPLE
 *    NumArray a([1, 3, 5]);
 *    a.sumRange(0, 2) -> 9
 *    a.update(1, 2)          // nums = [1, 2, 5]
 *    a.sumRange(0, 2) -> 8
 *
 *  CONSTRAINTS
 *    1 <= nums.length <= 3 * 10^4, -100 <= nums[i] <= 100
 *    at most 3 * 10^4 calls to update and sumRange
 *
 *  TARGET : O(n) build, O(log n) update and query.
 *           This skeleton is the RECURSIVE form (node, nodeLeft, nodeRight);
 *           05_IterativeEnvelopeTree practises the bottom-up form.
 * =============================================================================
 */

#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

class NumArray {
public:
    explicit NumArray(const std::vector<int>& nums)
        : n_(static_cast<int>(nums.size())), tree_(4 * nums.size() + 4, 0) {
        if (n_ > 0) build(nums, 1, 0, n_ - 1);
    }

    void update(int index, int val) {
        if (n_ > 0) update(1, 0, n_ - 1, index, val);
    }

    int sumRange(int left, int right) const {
        return n_ > 0 ? query(1, 0, n_ - 1, left, right) : 0;
    }

private:
    // Node `node` covers nums[lo..hi]; its children are 2*node and 2*node+1.
    void build(const std::vector<int>& nums, int node, int lo, int hi) {
        // TODO: leaf -> tree_[node] = nums[lo]
        //       else build both halves (mid = lo + (hi - lo) / 2), then
        //       tree_[node] = tree_[2*node] + tree_[2*node+1]
        (void)nums;
        (void)node;
        (void)lo;
        (void)hi;
    }

    void update(int node, int lo, int hi, int index, int val) {
        // TODO: descend to the leaf for `index`, set it, recompute on the way up
        (void)node;
        (void)lo;
        (void)hi;
        (void)index;
        (void)val;
    }

    int query(int node, int lo, int hi, int left, int right) const {
        // TODO: no overlap      -> 0
        //       full overlap    -> tree_[node]
        //       partial overlap -> query both children and add
        (void)node;
        (void)lo;
        (void)hi;
        (void)left;
        (void)right;
        return 0;
    }

    int n_;
    std::vector<int> tree_;   // 4n is always enough for a recursive segment tree
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    NumArray a({1, 3, 5});
    check(a.sumRange(0, 2) == 9, "initial sum");
    a.update(1, 2);
    check(a.sumRange(0, 2) == 8, "sum after update");
    check(a.sumRange(1, 1) == 2 && a.sumRange(2, 2) == 5, "single elements");

    NumArray one({-7});
    check(one.sumRange(0, 0) == -7, "single element array");

    // Randomised comparison against a plain vector.
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> val(-100, 100);
    const int n = 257;   // deliberately not a power of two
    std::vector<int> ref(n);
    for (int& x : ref) x = val(rng);
    NumArray st(ref);
    bool same = true;
    for (int step = 0; step < 2000; ++step) {
        int i = static_cast<int>(rng() % n), j = static_cast<int>(rng() % n);
        if (step % 3 == 0) {
            int v = val(rng);
            ref[i] = v;
            st.update(i, v);
        } else {
            if (i > j) std::swap(i, j);
            int expected = 0;
            for (int k = i; k <= j; ++k) expected += ref[k];
            same = same && st.sumRange(i, j) == expected;
        }
    }
    check(same, "2000 random operations match brute force");
    return 0;
}
