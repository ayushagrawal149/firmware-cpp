/*
 * =============================================================================
 *  002_String / Problem 06 : Grid-Robot Command String Optimizer
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A warehouse robot on a grid accepts a command string:
 *    F = forward one cell   B = backward one cell
 *    L = turn left 90 deg   R = turn right 90 deg
 *  The robot starts at (0,0) facing NORTH (+y). Operators produce sloppy
 *  programs, so implement:
 *
 *  1. execute(start): final pose (x, y, heading).
 *
 *  2. optimized(): a cleaned-up program with the same final pose built by
 *     these cancellation rules, applied repeatedly until nothing changes:
 *       - consecutive turns merge into their net rotation (mod 360):
 *           net 0 -> removed, +90 -> "L", -90 -> "R", 180 -> "LL"
 *       - consecutive F/B moves merge into their net count:
 *           net 0 -> removed, +n -> "F" * n, -n -> "B" * n
 *     Removing a group can make two groups of the same kind adjacent, which
 *     must then merge too:  "FLRB" -> "FB" -> "".
 *
 *  3. isBoundedWhenRepeated(): if the program is repeated forever, does the
 *     robot stay inside some bounded region? (LeetCode 1041 idea)
 *
 *  Invalid characters -> throw std::invalid_argument in the constructor.
 *
 *  EXAMPLES
 *    "FFBLRRRRFLLLLR".optimized() -> "FLFR"     final pose (-1, 1, NORTH)
 *    "FLRB".optimized()           -> ""         final pose ( 0, 0, NORTH)
 *    "FL"  -> isBoundedWhenRepeated = true
 *    "FF"  -> isBoundedWhenRepeated = false
 *
 *  TARGET : O(n) time for every operation
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. enum class Heading { North, East, South, West };
//     struct Pose { int x; int y; Heading heading; };
//
//  2. class RobotProgram
//       public:
//         explicit RobotProgram(std::string commands);   // validates
//         Pose execute(Pose start = {0, 0, Heading::North}) const;
//         std::string optimized() const;
//         bool isBoundedWhenRepeated() const;
//       private:
//         struct Token { enum class Kind { Move, Turn } kind; int amount; };
//         static Heading turnLeft(Heading h);
//         static Heading turnRight(Heading h);
//         std::string commands_;
//
//  3. optimized() is a STACK problem: push tokens onto a std::vector<Token>.
//     When the incoming token has the same Kind as the top, add the amounts
//     instead of pushing. Normalise Turn amounts mod 4. If the merged amount
//     becomes 0, pop - the newly exposed top may now merge with the next
//     incoming token, which is exactly the cascading rule.
//
//  4. Turning heading into a dx/dy: keep two small arrays indexed by
//     static_cast<int>(heading), e.g. dx = {0, 1, 0, -1}, dy = {1, 0, -1, 0}.
//
//  5. isBoundedWhenRepeated: after ONE pass the robot is bounded iff it is
//     back at the origin OR it is not facing North.
//
//  6. Verify your optimizer by asserting execute() gives the same pose for the
//     original and optimized program on several random strings.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Write your code below.
