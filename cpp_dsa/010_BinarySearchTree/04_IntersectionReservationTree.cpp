/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 04 : Intersection Reservation Interval Tree
 *  Source : Motion Planning / Multi-Robot Traffic (Medium-Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Autonomous forklifts share a narrow intersection. Before entering, a
 *  forklift reserves a half-open time window [start, end). Two reservations
 *  conflict if their windows overlap: a.start < b.end && b.start < a.end.
 *
 *  Implement an INTERVAL TREE: a BST keyed by start time where every node
 *  also stores maxEnd = the largest end time in its subtree.
 *    reserve(robotId, start, end) -> bool   false if it overlaps anything
 *    cancel(robotId)              -> bool
 *    firstConflict(start, end)    -> the overlapping reservation with the
 *                                    smallest start, or nullopt
 *    nextFreeSlot(earliest, duration) -> smallest s >= earliest such that
 *                                    [s, s + duration) overlaps nothing
 *
 *  EXAMPLE
 *    reserve A [0,10)  B [15,20)  C [12,14)            -> all true
 *    reserve D [9,13)                                   -> false
 *    firstConflict(9, 13)  -> A
 *    nextFreeSlot(0, 2)    -> 10        ([10,12) is free)
 *    nextFreeSlot(0, 3)    -> 20        (gaps 10-12 and 14-15 are too short)
 *    cancel(C); nextFreeSlot(0, 3) -> 10
 *
 *  TARGET : O(h) reserve/cancel, O(h) firstConflict thanks to maxEnd pruning,
 *           nextFreeSlot O(h + k) where k = reservations inspected
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Reservation { std::string robot; long start, end; };
//
//  2. class IntervalTree
//       private:
//         struct Node { Reservation r; long maxEnd;
//                       std::unique_ptr<Node> left, right; };
//         std::unique_ptr<Node> root_;
//         static void update(Node* n);           // recompute maxEnd from children
//         void insert(std::unique_ptr<Node>& n, const Reservation& r);
//         bool erase(std::unique_ptr<Node>& n, long start);
//         const Node* firstOverlap(const Node* n, long s, long e) const;
//       public:
//         bool overlapsAny(long s, long e) const;
//         std::optional<Reservation> firstConflict(long s, long e) const;
//         void insert(const Reservation& r);
//         bool erase(long start);
//         std::vector<Reservation> inOrder() const;
//
//     class IntersectionManager    - the public API from the description
//       private:
//         IntervalTree tree_;
//         std::unordered_map<std::string, long> startOf_;   // robot -> start key
//
//  3. Starts are unique once overlaps are rejected, so start is a valid BST key.
//
//  4. After every insert/erase, recompute maxEnd on the way back UP the
//     recursion (update(n) after the recursive call returns).
//
//  5. firstOverlap pruning: if n->left exists and n->left->maxEnd > s, an
//     overlap with a SMALLER start may exist on the left - search there
//     first. Otherwise check n itself, then the right subtree (only if
//     n->r.start < e; every key to the right is larger still).
//
//  6. nextFreeSlot: walk reservations in start order (in-order) and keep a
//     candidate s = earliest; whenever [s, s+duration) overlaps the current
//     reservation, move s to its end. Stop at the first gap that fits.
//
//  7. main(): the example; reserve back-to-back windows [0,5) [5,10) (no
//     overlap with half-open intervals); cancel an unknown robot.
// ----------------------------------------------------------------------------

#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
