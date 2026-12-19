/*
 * =============================================================================
 *  011_Heap / Problem 05 : Motion Request Arbiter
 *  Source : Motion Control / Safety (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Several sources send motion requests to one robot:
 *      EStop  >  Safety  >  Teleop  >  Autonomous       (highest first)
 *  The arbiter decides which request is executed next.
 *
 *  Rules
 *    - Higher priority class always wins.
 *    - Within the same class, the EARLIER submitted request wins (FIFO).
 *    - Every request has an expiry time. When it reaches the front and has
 *      expired (expiry <= now), it is discarded and counted, never executed.
 *    - EStop requests never expire.
 *    - shouldPreempt(currentClass): true if a pending, non-expired request
 *      has a strictly higher class than the one currently executing.
 *
 *  API
 *    submit(request)                    request = {name, class, expiresAt}
 *    next(now) -> optional<request>     pop the winner (skipping expired)
 *    shouldPreempt(currentClass, now)
 *    pending(), expiredCount()
 *
 *  EXAMPLE
 *    submit A1 (Autonomous, expires 100)   submit T1 (Teleop, 100)
 *    submit A2 (Autonomous, 100)           submit S1 (Safety, expires 5)
 *    next(10) -> T1         (S1 expired and is discarded, expiredCount 1)
 *    shouldPreempt(Autonomous, 10) -> false (only autonomous left... and
 *                                            equal class never preempts)
 *    submit E1 (EStop)
 *    shouldPreempt(Teleop, 11) -> true
 *    next(11) -> E1;  next(11) -> A1;  next(11) -> A2;  next(11) -> nullopt
 *
 *  TARGET : O(log n) submit/next; shouldPreempt O(log n) amortised
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. enum class Priority { EStop = 0, Safety = 1, Teleop = 2, Autonomous = 3 };
//     (lower number = more important; write it down in a comment!)
//
//     struct MotionRequest { std::string name; Priority priority; long expiresAt; };
//
//  2. The heap needs a SEQUENCE number for FIFO within a class:
//       struct Entry { MotionRequest req; std::uint64_t seq; };
//
//  3. A comparator object for std::priority_queue. Remember: priority_queue
//     puts the element for which comp says "not less than anything" on top,
//     i.e. comp(a, b) == true means "a has LOWER priority than b".
//       struct EntryLess {
//         bool operator()(const Entry& a, const Entry& b) const {
//           // a is "less" if its class is less important, or same class and
//           // it was submitted later
//         }
//       };
//
//  4. class MotionArbiter
//       public:
//         void submit(MotionRequest r);
//         std::optional<MotionRequest> next(long now);
//         bool shouldPreempt(Priority current, long now);
//         std::size_t pending() const;
//         std::size_t expiredCount() const;
//       private:
//         void dropExpiredTop(long now);   // used by next AND shouldPreempt
//         std::priority_queue<Entry, std::vector<Entry>, EntryLess> heap_;
//         std::uint64_t nextSeq_ = 0;
//         std::size_t expired_ = 0;
//
//  5. Why does dropping only expired requests that reach the TOP give the
//     right answer for shouldPreempt? (An expired request deeper in the heap
//     can never be the top while a valid higher one exists above it... or can
//     it? Think about it, then write a test.)
// ----------------------------------------------------------------------------

#include <cstdint>
#include <iostream>
#include <optional>
#include <queue>
#include <string>
#include <vector>

// Write your code below.
