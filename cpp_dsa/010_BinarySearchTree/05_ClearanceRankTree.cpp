/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 05 : Clearance Rank Tree (Order Statistics)
 *  Source : Motion Planning / Safety (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  While evaluating a candidate path, the planner collects the obstacle
 *  clearance (metres) at every sample. Using the plain minimum is too
 *  sensitive to a single noisy lidar point, so the safety rule uses a
 *  PERCENTILE: "the 5th-percentile clearance must exceed 0.3 m".
 *
 *  Samples are added and removed as the path is edited, so sorting each time
 *  is too slow. Build an ORDER-STATISTIC BST: every node stores the size of
 *  its subtree. Duplicates are allowed (store a count per node).
 *    insert(x)
 *    erase(x)              remove ONE copy; false if absent
 *    kth(k)                k-th smallest, 1-based; throw if k out of range
 *    rank(x)               number of stored values STRICTLY less than x
 *    countInRange(lo, hi)  values with lo <= v <= hi
 *    percentile(p)         kth(ceil(p / 100 * n)) for 0 < p <= 100
 *    size()
 *
 *  EXAMPLE
 *    insert 2.5, 0.8, 3.1, 0.8, 5.0, 1.2       sorted: 0.8 0.8 1.2 2.5 3.1 5.0
 *    kth(1) = 0.8   kth(3) = 1.2   kth(6) = 5.0
 *    rank(1.2) = 2  countInRange(1.0, 3.1) = 3   percentile(50) = 1.2
 *    erase(0.8)  -> sorted 0.8 1.2 2.5 3.1 5.0   kth(2) = 1.2
 *
 *  TARGET : O(h) per operation
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class OrderStatisticTree
//       private:
//         struct Node { double key; std::size_t count; std::size_t size;
//                       std::unique_ptr<Node> left, right; };
//         std::unique_ptr<Node> root_;
//         static std::size_t sizeOf(const Node* n);   // 0 for nullptr
//         static void pull(Node* n);  // size = count + sizeOf(left) + sizeOf(right)
//
//  2. kth(k) walk:  L = sizeOf(left)
//       k <= L              -> go left
//       k <= L + count      -> answer is this node
//       otherwise           -> k -= L + count, go right
//
//  3. rank(x) walk: when x > key, everything in the left subtree plus this
//     node's count is smaller -> add them and go right; when x <= key go left.
//
//  4. countInRange(lo, hi) = rank(nextafter(hi, +inf)) - rank(lo)
//     i.e. "less than or equal to hi" minus "less than lo". Or write a
//     rankLessEqual() helper - cleaner than nextafter.
//
//  5. erase: if count > 1 just decrement. Otherwise do the normal BST removal
//     (successor swap). Every node on the path must call pull() afterwards -
//     recursion with std::unique_ptr<Node>& makes that natural.
//
//  6. class ClearanceMonitor wraps the tree and offers
//     bool isPathSafe(double percentile, double minClearance) const;
// ----------------------------------------------------------------------------

#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>

// Write your code below.
