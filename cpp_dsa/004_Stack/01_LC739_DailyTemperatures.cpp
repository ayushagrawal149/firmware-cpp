/*
 * =============================================================================
 *  004_Stack / Problem 01 : Daily Temperatures
 *  Source : LeetCode 739 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an array of integers temperatures representing the daily
 *  temperatures, return an array answer such that answer[i] is the number of
 *  days you have to wait after the i-th day to get a warmer temperature. If
 *  there is no future day for which this is possible, keep answer[i] == 0.
 *
 *  Motion angle: replace "temperature" with "motor winding temperature
 *  samples" and you get "how many samples until the next hotter reading",
 *  the core of the MONOTONIC STACK pattern you will reuse in this folder.
 *
 *  EXAMPLE 1   Input: [73,74,75,71,69,72,76,73]   Output: [1,1,4,2,1,1,0,0]
 *  EXAMPLE 2   Input: [30,40,50,60]               Output: [1,1,1,0]
 *  EXAMPLE 3   Input: [30,60,90]                  Output: [1,1,0]
 *
 *  CONSTRAINTS
 *    1 <= temperatures.length <= 10^5
 *    30 <= temperatures[i] <= 100
 *
 *  TARGET : O(n) time - every index is pushed and popped at most once
 * =============================================================================
 */

#include <iostream>
#include <stack>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<int> dailyTemperatures(std::vector<int>& temperatures) {
        std::vector<int> answer(temperatures.size(), 0);
        std::stack<int> pending;   // indices still waiting for a warmer day,
                                   // temperatures strictly decreasing bottom->top
        // TODO: for each index i
        //         while pending is not empty and temperatures[i] is warmer than
        //         the temperature at pending.top(): resolve that index
        //         push i
        (void)pending;
        return answer;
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
    std::vector<int> a = {73, 74, 75, 71, 69, 72, 76, 73};
    check(s.dailyTemperatures(a) == std::vector<int>{1, 1, 4, 2, 1, 1, 0, 0}, "example 1");
    std::vector<int> b = {30, 40, 50, 60};
    check(s.dailyTemperatures(b) == std::vector<int>{1, 1, 1, 0}, "increasing");
    std::vector<int> c = {30, 60, 90};
    check(s.dailyTemperatures(c) == std::vector<int>{1, 1, 0}, "example 3");
    std::vector<int> d = {90, 80, 70};
    check(s.dailyTemperatures(d) == std::vector<int>{0, 0, 0}, "decreasing");
    std::vector<int> e = {50, 50, 60};
    check(s.dailyTemperatures(e) == std::vector<int>{2, 1, 0}, "equal is not warmer");
    return 0;
}
