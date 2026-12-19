/*
 * =============================================================================
 *  008_HashTable / Problem 05 : Planner Oscillation Detector
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A local planner sometimes gets stuck oscillating: the robot moves A -> B ->
 *  A -> B ... between grid cells forever. The supervisor watches the stream
 *  of cells (one per control cycle) and must flag an oscillation as soon as
 *  it is certain.
 *
 *  Definition: a CYCLE is a sequence of p DISTINCT cells, 2 <= p <= maxPeriod.
 *  An OSCILLATION is detected at step i when the last R * p cells (ending at
 *  step i) are R back-to-back repetitions of the same cycle.
 *
 *  Implement OscillationDetector(maxPeriod, repetitions R):
 *    push(cell) -> std::optional<Oscillation>{ period, step } the first time
 *                  an oscillation is detected (steps are 0-based); nullopt
 *                  otherwise. Keep reporting on every further step that still
 *                  satisfies the definition.
 *    reset()
 *
 *  EXAMPLES  (maxPeriod 4, R = 3)
 *    A B A B A B         -> detected at step 5, period 2
 *    A B C A B C A B C   -> detected at step 8, period 3
 *    A B C D E F         -> never
 *    A A A A             -> never (period 1 is not a cycle: the robot is
 *                           simply standing still)
 *
 *  TARGET : O(1) average per push, O(distinct cells seen) memory
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Cell { int x, y; bool operator==(const Cell&) const; };
//     struct CellHash { std::size_t operator()(const Cell&) const noexcept; };
//     struct Oscillation { int period; std::size_t step; };
//
//  2. class OscillationDetector
//       private:
//         std::unordered_map<Cell, std::size_t, CellHash> lastSeen_;
//         std::size_t step_ = 0;
//         int currentGap_ = 0;          // the gap of the current streak
//         std::size_t streak_ = 0;      // consecutive steps with that gap
//         int maxPeriod_, repetitions_;
//       public:
//         OscillationDetector(int maxPeriod, int repetitions);
//         std::optional<Oscillation> push(const Cell& c);
//         void reset();
//
//  3. Key observation: in a perfect repetition of a p-cycle of distinct
//     cells, from the second cycle on EVERY cell was last seen exactly p
//     steps ago. So per push compute gap = step - lastSeen[c] (or "no gap"
//     if c is new). If gap == currentGap_ the streak grows, otherwise the
//     streak restarts with the new gap.
//
//  4. With R repetitions of a p-cycle, the streak length is (R - 1) * p.
//     Report when gap is in [2, maxPeriod] and streak_ >= (R - 1) * gap.
//
//  5. Why do the cells of a cycle have to be DISTINCT for hint 3 to hold?
//     Try A B A C A B A C by hand.
//
//  6. main(): the four examples, a cycle that breaks after 2 repetitions,
//     and a long random walk that should never trigger.
// ----------------------------------------------------------------------------

#include <iostream>
#include <optional>
#include <unordered_map>

// Write your code below.
