/*
 * =============================================================================
 *  009_BinaryTree / Problem 06 : Maximum-Energy Route in a Route Tree
 *  Source : Motion Planning / Energy (Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A mountain trail network for an electric utility robot is a binary tree of
 *  waypoints. Each waypoint has a net energy value (kWh): positive where the
 *  robot regenerates (downhill), negative where it consumes (uphill or rough).
 *
 *  A ROUTE is any path between two waypoints following tree edges, visiting
 *  each waypoint at most once (it may go up through a parent and back down
 *  the other side). It may be a single waypoint. A route does NOT have to
 *  pass through the root.
 *
 *  Find the route with the MAXIMUM total energy. Return the total and the
 *  waypoint values along the route in order (any one of the best routes).
 *
 *  EXAMPLES  (LeetCode level-order notation)
 *    [-10, 9, 20, null, null, 15, 7]   -> 42   route 15 20 7
 *    [1, 2, 3]                         -> 6    route 2 1 3
 *    [-3]                              -> -3   route -3
 *    [-2, -1]                          -> -1   route -1
 *  (The total alone is LeetCode 124, Binary Tree Maximum Path Sum.)
 *
 *  CONSTRAINTS
 *    1 <= nodes <= 3 * 10^4, -1000 <= value <= 1000
 *
 *  TARGET : O(n) time, O(height) recursion
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Waypoint { int energy; std::unique_ptr<Waypoint> left, right; };
//
//  2. struct RouteResult { long total; std::vector<int> route; };
//
//  3. class RouteTreeAnalyzer
//       public:
//         explicit RouteTreeAnalyzer(const Waypoint* root);
//         RouteResult bestRoute();
//       private:
//         long gain(const Waypoint* node);   // recursive helper
//         const Waypoint* root_;
//         long best_;
//         const Waypoint* bestTop_;          // the "peak" node of the best route
//
//  4. gain(node) = best total of a DOWNWARD chain starting at node:
//       l = max(0, gain(left)),  r = max(0, gain(right))
//       candidate route through node = node + l + r  -> update best_
//       return node + max(l, r)        (a chain can only continue one way)
//     The max(0, ...) is "don't take a branch that loses energy".
//
//  5. Rebuilding the route: remember bestTop_ when you update best_. Then
//     re-walk from bestTop_: follow the better child chain on the left while
//     its gain is > 0, and the same on the right; route = reversed(left chain)
//     + top + right chain. Cache gains in an unordered_map<const Waypoint*, long>
//     during the first pass so the rebuild is O(route length).
//
//  6. Write a builder from LeetCode level-order notation
//     (std::vector<std::optional<int>>) for the tests.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

// Write your code below.
