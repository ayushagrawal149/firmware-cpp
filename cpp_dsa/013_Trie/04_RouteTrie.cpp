/*
 * =============================================================================
 *  013_Trie / Problem 04 : Shared-Route Trie for Fleet Traffic
 *  Source : Motion Planning / Fleet Management (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Every active robot route is a sequence of waypoint ids, always starting at
 *  the depot. Routes that share a long common PREFIX can be platooned (robots
 *  drive the shared part in a convoy). A trie whose edges are waypoint ids
 *  (not characters!) answers these questions quickly.
 *
 *  Implement RouteTrie:
 *    insert(route)                the same route may be inserted several times
 *    erase(route)                 remove ONE copy; false if absent
 *    countThrough(prefix)         how many routes start with prefix
 *    routesWithPrefix(prefix)     all stored routes starting with prefix,
 *                                 lexicographic order, duplicates repeated
 *    longestSharedPrefix()        the longest prefix shared by at least TWO
 *                                 routes (the best platooning candidate);
 *                                 ties: lexicographically smallest; empty if none
 *
 *  EXAMPLE
 *    insert [1,2,3,4]  [1,2,3,7]  [1,2,5]  [9,8]
 *    countThrough([1,2])     = 3
 *    countThrough([1,2,3])   = 2
 *    countThrough([4])       = 0
 *    routesWithPrefix([1,2,3]) = [1,2,3,4] [1,2,3,7]
 *    longestSharedPrefix()   = [1,2,3]
 *    erase([1,2,3,4]);  longestSharedPrefix() = [1,2]
 *
 *  TARGET : insert/erase/countThrough O(L log b) with b = branching factor
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. using Route = std::vector<int>;
//
//  2. class RouteTrie
//       private:
//         struct Node {
//           std::map<int, std::unique_ptr<Node>> children;   // sorted ids
//           std::size_t passCount = 0;  // routes passing through (or ending at) this node
//           std::size_t endCount  = 0;  // routes ending exactly here
//         };
//         std::unique_ptr<Node> root_;
//         const Node* find(const Route& prefix) const;
//         void collect(const Node*, Route& path, std::vector<Route>& out) const;
//       public:
//         void insert(const Route&);
//         bool erase(const Route&);
//         std::size_t countThrough(const Route&) const;
//         std::vector<Route> routesWithPrefix(const Route&) const;
//         Route longestSharedPrefix() const;
//
//  3. passCount makes countThrough O(L): find the prefix node, return its
//     passCount. Increment passCount on every node along the path in
//     insert(), decrement in erase().
//
//  4. erase(): first check the route exists (endCount > 0 at its last node),
//     THEN decrement along the path. Delete child nodes whose passCount
//     drops to 0 so memory does not grow forever.
//
//  5. longestSharedPrefix(): DFS that only descends into children with
//     passCount >= 2; the deepest such node wins. Because std::map visits
//     children in increasing order, replace the best only on a STRICTLY
//     deeper node -> lexicographically smallest on ties.
//
//  6. Should the root's passCount count all routes? Decide, and make
//     countThrough({}) (empty prefix) consistent with it.
// ----------------------------------------------------------------------------

#include <iostream>
#include <map>
#include <memory>
#include <vector>

// Write your code below.
