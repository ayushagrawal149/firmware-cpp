/*
 * =============================================================================
 *  011_Heap / Problem 01 : K Closest Points to Origin
 *  Source : LeetCode 973 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of points where points[i] = [x_i, y_i] represents a point
 *  on the X-Y plane and an integer k, return the k closest points to the
 *  origin (0, 0). The distance is the Euclidean distance. You may return the
 *  answer in any order. The answer is guaranteed to be unique (except for the
 *  order that it is in).
 *
 *  Motion angle: "the k nearest lidar returns to the robot" - with the robot
 *  at the origin of its own frame.
 *
 *  EXAMPLE 1   Input: points = [[1,3],[-2,2]], k = 1          Output: [[-2,2]]
 *  EXAMPLE 2   Input: points = [[3,3],[5,-1],[-2,4]], k = 2   Output: [[3,3],[-2,4]]
 *
 *  CONSTRAINTS
 *    1 <= k <= points.length <= 10^4
 *    -10^4 <= x_i, y_i <= 10^4
 *
 *  TARGET : O(n log k) with a MAX-heap of size k (the root is the farthest of
 *           the k best so far - evict it when something closer arrives).
 *           Compare squared distances: no sqrt, no floating point.
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> kClosest(std::vector<std::vector<int>>& points, int k) {
        // max-heap of (squared distance, index into points)
        std::priority_queue<std::pair<long long, int>> heap;
        // TODO 1: for each point push (dist2, i); if heap.size() > k pop the max
        // TODO 2: drain the heap into the result
        (void)points;
        (void)k;
        (void)heap;
        return {};
    }

private:
    static long long dist2(const std::vector<int>& p) {
        return 1LL * p[0] * p[0] + 1LL * p[1] * p[1];
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

static std::vector<std::vector<int>> sorted(std::vector<std::vector<int>> v) {
    std::sort(v.begin(), v.end());
    return v;
}

int main() {
    using Points = std::vector<std::vector<int>>;
    Solution s;

    Points a = {{1, 3}, {-2, 2}};
    check(sorted(s.kClosest(a, 1)) == Points{{-2, 2}}, "example 1");

    Points b = {{3, 3}, {5, -1}, {-2, 4}};
    check(sorted(s.kClosest(b, 2)) == sorted({{3, 3}, {-2, 4}}), "example 2");

    Points c = {{0, 1}, {1, 0}};
    check(sorted(s.kClosest(c, 2)) == sorted({{0, 1}, {1, 0}}), "k == n");

    Points d = {{10000, 10000}, {-10000, -10000}, {1, 1}};
    check(sorted(s.kClosest(d, 1)) == Points{{1, 1}}, "large coordinates");
    return 0;
}
