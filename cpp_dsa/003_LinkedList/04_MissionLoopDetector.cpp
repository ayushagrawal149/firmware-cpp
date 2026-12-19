/*
 * =============================================================================
 *  003_LinkedList / Problem 04 : Corrupted Mission Loop Detector (Floyd)
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A rover's mission is stored on flash as a singly linked chain of
 *  waypoints. After a bad flash write, the `next` link of one waypoint may
 *  point BACK to an earlier waypoint, so the rover would circle forever.
 *
 *  Before the mission is armed, the controller must:
 *    1. detect whether the chain contains a loop,
 *    2. report the waypoint where the loop starts and the loop length,
 *    3. repair the chain by cutting the link that closes the loop
 *       (the last node in the loop gets next = nullptr).
 *  All of this with O(1) extra memory - no visited set (flash-constrained MCU).
 *
 *  EXAMPLES
 *    1 -> 2 -> 3 -> 4 -> 5 -> (back to 3)
 *      hasLoop = true, loop start = 3, loop length = 3
 *      after repair: 1 2 3 4 5
 *    1 -> 2 -> 3 -> (back to 1)   loop start = 1, length = 3
 *    1 -> (back to 1)             loop start = 1, length = 1
 *    1 -> 2 -> 3                  hasLoop = false, repair does nothing
 *
 *  TARGET : O(n) time, O(1) extra space
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct MissionNode { int waypointId; MissionNode* next = nullptr; };
//
//  2. Ownership trick: a looped list cannot be freed by walking `next`
//     (you would loop forever or double-free). Make the list class own its
//     nodes in a std::vector<std::unique_ptr<MissionNode>> and use the raw
//     `next` pointers only for the chain.
//       class Mission {
//       public:
//         MissionNode* add(int waypointId);              // appends to the chain
//         void corruptLink(int fromId, int toId);        // test helper
//         MissionNode* head() const;
//         std::vector<int> toVector(std::size_t limit) const;  // safe print
//       private:
//         std::vector<std::unique_ptr<MissionNode>> storage_;
//         MissionNode* head_ = nullptr;
//         MissionNode* tail_ = nullptr;
//       };
//
//  3. struct LoopInfo { bool hasLoop; int startId; std::size_t length; };
//
//  4. class LoopDetector with static functions:
//       static LoopInfo analyze(MissionNode* head);
//       static bool repair(MissionNode* head);   // true if a loop was cut
//
//  5. Floyd's algorithm:
//       phase 1: slow += 1, fast += 2 until they meet (or fast hits nullptr)
//       phase 2: reset one pointer to head, move both by 1; they meet at the
//                loop start
//       phase 3: walk around the loop once from the start to get its length
//                and to find the node whose next is the start (cut there)
//
//  6. Prove to yourself WHY phase 2 works (distance head->start equals
//     distance meeting point->start modulo the loop length).
//
//  7. main(): test all four examples; after repair(), toVector must return
//     the full list and analyze() must report no loop.
// ----------------------------------------------------------------------------

#include <iostream>
#include <memory>
#include <vector>

// Write your code below.
