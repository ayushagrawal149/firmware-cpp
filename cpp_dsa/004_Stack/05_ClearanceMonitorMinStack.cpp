/*
 * =============================================================================
 *  004_Stack / Problem 05 : Nested-Approach Clearance Monitor (Min Stack)
 *  Source : Motion Planning / Safety (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A pick-and-place robot executes nested approach moves: approach the shelf,
 *  then the bin, then the part. Each active move reports its minimum
 *  clearance to obstacles (metres). Moves finish in LIFO order.
 *
 *  The safety layer must know, at any instant, the smallest clearance among
 *  ALL active moves and which move it belongs to - in O(1), because it runs
 *  inside the 1 kHz safety loop.
 *
 *  Implement ClearanceMonitor:
 *    push(moveId, clearance)
 *    pop()                       throw std::logic_error when empty
 *    top()                       the most recent move (id, clearance)
 *    minClearance()              smallest clearance among active moves
 *    minMoveId()                 id of the move that owns that clearance
 *                                (on ties: the OLDEST such move)
 *    isSafe(threshold)           minClearance() >= threshold (true if empty)
 *    size()
 *
 *  EXAMPLE
 *    push(A, 5.0)  push(B, 3.0)  push(C, 4.0)    min = 3.0 (B)
 *    push(D, 3.0)                                min = 3.0 (B - oldest tie)
 *    pop() -> D    min = 3.0 (B)
 *    pop() -> C    min = 3.0 (B)
 *    pop() -> B    min = 5.0 (A)
 *
 *  TARGET : O(1) for every operation. Then build a second version whose
 *           auxiliary stack only grows when a NEW minimum arrives.
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct ActiveMove { std::string id; double clearance; };
//
//  2. Define an abstract interface so both versions are tested by the same
//     test function:
//       class IClearanceMonitor {
//       public:
//         virtual ~IClearanceMonitor() = default;
//         virtual void push(const std::string& id, double clearance) = 0;
//         virtual void pop() = 0;
//         virtual const ActiveMove& top() const = 0;
//         virtual double minClearance() const = 0;
//         virtual const std::string& minMoveId() const = 0;
//         virtual std::size_t size() const = 0;
//         bool isSafe(double threshold) const;   // non-virtual, uses the above
//       };
//
//  3. Version 1 (PairStackMonitor): one std::vector<Entry> where
//       struct Entry { ActiveMove move; std::size_t minIndex; };
//     minIndex points at the entry holding the minimum at the time of the push.
//     Use "<" (not "<=") when deciding whether the new move is a new minimum,
//     so ties keep the OLDEST move.
//
//  4. Version 2 (LeanMonitor): a main stack + a min stack of INDICES that is
//     pushed only when clearance < current min. On pop, if the popped index
//     equals minStack.top(), pop the min stack too.
//
//  5. void runTests(IClearanceMonitor& m) - write it once, call it with both.
//
//  6. Edge cases: pop/top/min on an empty monitor must throw std::logic_error.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Write your code below.
