/*
 * =============================================================================
 *  012_Graph / Problem 06 : Two-Lane Charging Assignment (Bipartite Check)
 *  Source : Motion Planning / Fleet Operations (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A depot has TWO charging lanes. Some pairs of robots CONFLICT (their
 *  approach paths cross at the same time), and conflicting robots must be
 *  placed in different lanes. Robots are numbered 0 .. n-1.
 *
 *  This is graph 2-colouring: robots are nodes, conflicts are edges. It is
 *  possible exactly when the graph is BIPARTITE, i.e. has no ODD cycle.
 *
 *  Implement LaneAssigner::assign(n, conflicts):
 *    - success: lane (0 or 1) for every robot. Inside each connected
 *      component, the robot with the smallest id gets lane 0. Robots without
 *      conflicts get lane 0.
 *    - failure: an ODD CYCLE as proof, listed as robot ids along the cycle
 *      (first id not repeated), so the operator sees why it is impossible.
 *
 *  EXAMPLES
 *    n = 5, conflicts 0-1, 1-2, 2-3, 3-0      -> lanes [0, 1, 0, 1, 0]
 *    add 0-2                                   -> impossible, odd cycle e.g.
 *                                                 [0, 1, 2]
 *    n = 3, no conflicts                       -> lanes [0, 0, 0]
 *    n = 1, conflict 0-0 (self loop)           -> impossible, cycle [0]
 *
 *  TARGET : O(V + E) using BFS colouring
 *           (the yes/no part is LeetCode 785, Is Graph Bipartite?)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct LaneResult {
//       bool possible;
//       std::vector<int> lanes;        // when possible
//       std::vector<int> oddCycle;     // when not
//     };
//
//  2. class LaneAssigner
//       public:
//         LaneResult assign(int n, const std::vector<std::pair<int,int>>& conflicts) const;
//       private:
//         static std::vector<std::vector<int>> buildAdjacency(int n, ...);
//         static std::vector<int> extractOddCycle(int u, int v,
//                                                 const std::vector<int>& parent,
//                                                 const std::vector<int>& depth);
//
//  3. BFS from every uncoloured robot in increasing id order (so the smallest
//     id of each component starts with lane 0). Colour neighbour = 1 - colour.
//     Keep parent[] and depth[] from the BFS tree.
//
//  4. A conflict edge u - v with colour[u] == colour[v] closes an odd cycle.
//     Rebuild it: walk u and v up the BFS tree (using parent[] and depth[])
//     until they meet at their lowest common ancestor w. Cycle =
//     u ... w ... v (u's chain, then v's chain reversed). Since u and v have
//     the same depth parity, that cycle length is odd - prove it.
//
//  5. Validate every robot id in conflicts (0 <= id < n), throw otherwise.
//
//  6. main(): the examples, plus a check helper that verifies an odd cycle
//     really is a cycle in the conflict graph and has odd length.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

// Write your code below.
