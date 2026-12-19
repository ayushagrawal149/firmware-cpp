/*
 * =============================================================================
 *  006_Deque / Problem 05 : Range-Limited Waypoint Hop Planner
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  An inspection drone flies along a corridor of n waypoints, 0 .. n-1. Each
 *  waypoint has a score: positive = useful inspection data, negative = cost
 *  of landing there (wind, rough surface). The drone starts ON waypoint 0
 *  and must finish ON waypoint n-1. With its battery it can hop forward at
 *  most k waypoints at a time (from i to any of i+1 .. i+k). Some waypoints
 *  are FORBIDDEN (no landing allowed).
 *
 *  Maximise the total score of the waypoints it lands on (including 0 and
 *  n-1). Return the best score and the list of waypoints, or std::nullopt
 *  if n-1 cannot be reached.
 *
 *  When several paths share the best score, any one of them is accepted.
 *
 *  EXAMPLES
 *    scores = [1,-1,-2,4,-7,3], k = 2               -> 7   path 0 1 3 5
 *    scores = [10,-5,-2,4,0,3], k = 3               -> 17  path 0 3 5
 *                                                          (or 0 3 4 5)
 *    scores = [1,-1,-2,4,-7,3], k = 2, forbid {3}   -> -5  path 0 2 4 5
 *    scores = [1, 2, 3],        k = 1, forbid {1}   -> nullopt
 *  (Without forbidden waypoints this is LeetCode 1696, Jump Game VI.)
 *
 *  CONSTRAINTS
 *    1 <= n, k <= 10^5, |score| <= 10^4, waypoint 0 and n-1 never forbidden
 *
 *  TARGET : O(n) time. The naive DP is O(n * k) - too slow for n = k = 10^5.
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct HopPlan { long long score; std::vector<int> path; };
//
//  2. class WaypointHopPlanner
//       public:
//         WaypointHopPlanner(std::vector<int> scores, int maxHop,
//                            std::unordered_set<int> forbidden = {});
//         std::optional<HopPlan> plan() const;
//       private:
//         std::vector<int> scores_;
//         int maxHop_;
//         std::unordered_set<int> forbidden_;
//
//  3. DP: best[i] = scores[i] + max(best[j]) for j in [i-k, i-1],
//     best[0] = scores[0]. Keep parent[i] = the j that gave the max so you
//     can rebuild the path by walking parent[] back from n-1.
//
//  4. The max over the last k entries is a SLIDING WINDOW MAXIMUM (problem 01):
//     a deque of indices with best[] decreasing front -> back.
//       - pop_front indices < i - k
//       - best[i] = scores[i] + best[front]
//       - pop_back while best[back] <= best[i]; push_back(i)
//
//  5. Forbidden waypoints: never compute a best[] for them and never push
//     them into the deque. If the deque is empty when you reach i, i is
//     unreachable - do not push it either.
//
//  6. Overflow check before choosing the type: the worst total is
//     10^5 * 10^4 = 10^9, which still fits in a 32-bit int (max ~2.1 * 10^9).
//     long long is the safe habit anyway - always do this arithmetic first.
//
//  7. main(): all four examples. For example 2 check the score and that the
//     path is valid (starts at 0, ends at n-1, hops <= k, no forbidden
//     waypoint, scores add up) rather than one exact path.
// ----------------------------------------------------------------------------

#include <deque>
#include <iostream>
#include <optional>
#include <unordered_set>
#include <vector>

// Write your code below.
