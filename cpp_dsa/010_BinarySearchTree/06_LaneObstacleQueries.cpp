/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 06 : Lane Obstacle Proximity Queries
 *  Source : Motion Planning (Medium-Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  An autonomous shuttle runs on a fixed lane. Obstacles detected on the lane
 *  are stored by their longitudinal position s (metres) in a BST. The speed
 *  planner needs:
 *    closest(s)        obstacle position closest to s
 *                      (on a tie, the smaller position)
 *    kClosest(s, k)    the k obstacle positions closest to s, ordered by
 *                      distance, ties by smaller position
 *    largestGap()      the largest free gap between two consecutive obstacles
 *                      (returned as {from, to})
 *  plus insert(s) and erase(s). Positions are unique.
 *
 *  EXAMPLE
 *    obstacles: 10, 4, 15, 2, 7, 12, 20
 *    closest(8)       = 7
 *    closest(13.5)    = 12        (tie between 12 and 15)
 *    kClosest(11, 3)  = [10, 12, 7]   (10 and 12 are 1 m away; 7 and 15 are
 *                                      4 m away, tie -> 7)
 *    largestGap()     = {15, 20}
 *  (closest is LeetCode 270, kClosest is LeetCode 272 - Hard.)
 *
 *  TARGET : closest O(h); kClosest O(h + k) - NOT O(n) and NOT a full sort;
 *           largestGap O(n)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class LaneObstacleIndex
//       private:
//         struct Node { double s; std::unique_ptr<Node> left, right; };
//         std::unique_ptr<Node> root_;
//       public:
//         void insert(double s);
//         bool erase(double s);
//         std::optional<double> closest(double s) const;
//         std::vector<double> kClosest(double s, std::size_t k) const;
//         std::optional<std::pair<double, double>> largestGap() const;
//
//  2. closest: walk from the root like a search for s, comparing every node
//     on the path with the best so far - the answer is always on that path.
//
//  3. kClosest in O(h + k): build two stacks while searching for s:
//       pred - nodes with key <= s  (their tops give predecessors in
//              DECREASING order)
//       succ - nodes with key >  s  (tops give successors in INCREASING order)
//     Then merge like two sorted lists k times. Advancing pred: pop node,
//     push the RIGHT spine of its LEFT child. Advancing succ: pop node, push
//     the LEFT spine of its RIGHT child. Write those two helpers.
//
//  4. largestGap: in-order traversal keeping the previous key - an iterative
//     in-order with an explicit stack avoids deep recursion.
//
//  5. main(): the example, an empty index (nullopt), k larger than the
//     number of obstacles (return all of them, still ordered).
// ----------------------------------------------------------------------------

#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <stack>
#include <utility>
#include <vector>

// Write your code below.
