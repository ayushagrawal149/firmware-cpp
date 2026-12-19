/*
 * =============================================================================
 *  012_Graph / Problem 05 : Motion State-Machine Safety Analyzer (DFS)
 *  Source : Motion Control / Functional Safety (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motion controller's state machine is a DIRECTED graph: states are nodes,
 *  allowed transitions are edges. A safety review requires three checks:
 *
 *    1. unreachableStates(start)
 *         states that can never be entered from `start` -> dead code
 *    2. statesThatCannotReach(target)
 *         every state must be able to reach SAFE_STOP; list the ones that
 *         cannot (a state can trivially reach itself)
 *    3. findCycleAvoiding(state)
 *         a cycle of transitions that never passes through `state` (IDLE).
 *         Such a loop could keep the machine busy forever without returning
 *         to IDLE (livelock). Return one such cycle as a list of states
 *         (first state repeated at the end), or an empty list.
 *  All results sorted where they are sets.
 *
 *  EXAMPLE
 *    INIT -> IDLE
 *    IDLE -> HOMING     HOMING -> IDLE
 *    IDLE -> MOVING     MOVING -> PAUSED    PAUSED -> MOVING    MOVING -> IDLE
 *    IDLE -> TEST       TEST -> TEST2       TEST2 -> TEST
 *    DIAG -> IDLE
 *    IDLE, HOMING, MOVING, PAUSED -> SAFE_STOP
 *
 *    unreachableStates(INIT)          = [DIAG]
 *    statesThatCannotReach(SAFE_STOP) = [TEST, TEST2]
 *    findCycleAvoiding(IDLE)          = e.g. [MOVING, PAUSED, MOVING]
 *                                       (or the TEST <-> TEST2 loop)
 *    after removing PAUSED -> MOVING and TEST2 -> TEST:
 *    findCycleAvoiding(IDLE)          = []
 *
 *  TARGET : O(V + E) per check
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class StateGraph
//       public:
//         void addTransition(const std::string& from, const std::string& to);
//         bool removeTransition(const std::string& from, const std::string& to);
//         std::vector<std::string> states() const;            // sorted
//         const std::vector<int>& successors(int id) const;
//         StateGraph reversed() const;                        // edges flipped
//         int id(const std::string&) const;  const std::string& name(int) const;
//       private:
//         std::map<std::string, int> ids_;  std::vector<std::string> names_;
//         std::vector<std::vector<int>> out_;
//
//     class SafetyAnalyzer { explicit SafetyAnalyzer(const StateGraph&); ... }
//
//  2. Check 1: one DFS from `start`; report every state not visited.
//
//  3. Check 2: run ONE DFS from `target` on the REVERSED graph. Every state
//     it visits can reach target in the original graph. (Doing one DFS per
//     state would be O(V * (V + E)).)
//
//  4. Check 3: DFS with three colours - White (unvisited), Gray (on the
//     current DFS path), Black (finished). Skip the avoided state entirely.
//     An edge u -> v with v Gray is a BACK EDGE = cycle. Keep a parent[]
//     array (or the explicit path stack) to read the cycle off:
//     v, ..., u, v.
//
//  5. Why can't you detect a directed cycle with just a visited[] flag like
//     in an undirected graph? Find a 3-node example where that gives a
//     false positive.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Write your code below.
