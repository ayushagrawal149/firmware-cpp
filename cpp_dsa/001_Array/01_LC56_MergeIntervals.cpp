/*
 * =============================================================================
 *  001_Array / Problem 01 : Merge Intervals
 *  Source : LeetCode 56 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of intervals where intervals[i] = [start_i, end_i], merge all
 *  overlapping intervals and return an array of the non-overlapping intervals
 *  that cover all the intervals in the input.
 *
 *  Motion-control angle: the same routine merges overlapping "keep-out" time
 *  windows reported by several safety monitors into one clean schedule.
 *
 *  EXAMPLE 1
 *    Input : [[1,3],[2,6],[8,10],[15,18]]
 *    Output: [[1,6],[8,10],[15,18]]
 *  EXAMPLE 2
 *    Input : [[1,4],[4,5]]
 *    Output: [[1,5]]            (touching intervals count as overlapping)
 *
 *  CONSTRAINTS
 *    1 <= intervals.length <= 10^4
 *    0 <= start_i <= end_i <= 10^4
 *
 *  TARGET : O(n log n) time, O(n) space for the output
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> merge(std::vector<std::vector<int>>& intervals) {
        // TODO 1: sort intervals by their start value.
        std::sort( intervals.begin(), intervals.end(),  
                   [](const std::vector<int>& a, const std::vector<int>& b){
                          return a[0] < b[0];
                   }
        );
        // TODO 2: walk the sorted array. If the current interval overlaps the
        //         last interval in the result, extend that interval's end.
        //         Otherwise push the current interval as a new entry.
        std::vector<std::vector<int>> merged;
        for (std::size_t i = 0; i < intervals.size(); i++){
            // Check overlap
            if ( merged.empty() || merged.back()[1] < intervals[i][0]) {
                merged.push_back( intervals[i] );
            }
            else {
                merged.back()[1] = std::max( merged.back()[1], intervals[i][1] );
            } 
        };
        
        return merged;
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    using Intervals = std::vector<std::vector<int>>;
    Solution s;

    Intervals a = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    check(s.merge(a) == Intervals{{1, 6}, {8, 10}, {15, 18}}, "example 1");

    Intervals b = {{1, 4}, {4, 5}};
    check(s.merge(b) == Intervals{{1, 5}}, "touching intervals");

    Intervals c = {{5, 7}, {1, 2}, {2, 3}};
    check(s.merge(c) == Intervals{{1, 3}, {5, 7}}, "unsorted input");

    Intervals d = {{1, 10}, {2, 3}, {4, 5}};
    check(s.merge(d) == Intervals{{1, 10}}, "fully contained intervals");
    return 0;
}
