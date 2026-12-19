/*
 * =============================================================================
 *  004_Stack / Problem 04 : Physical Maze Explorer (Iterative DFS)
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A small robot explores an unknown grid maze with depth-first search. It is
 *  a PHYSICAL robot: every step forward is a drive move, and when it hits a
 *  dead end it must DRIVE BACK one cell at a time to the last cell that still
 *  has an untried direction.
 *
 *  The firmware has a 2 KB call stack, so recursion is forbidden - use an
 *  explicit stack.
 *
 *  Grid chars: 'S' start, 'G' goal, '.' free, '#' wall.
 *  Neighbour order is fixed: North (row-1), East (col+1), South, West.
 *  The robot never re-enters a visited cell.
 *
 *  Report:
 *    found        : whether G was reached
 *    path         : cells from S to G along the final DFS stack
 *    cellsVisited : number of distinct cells entered (including S and G)
 *    movesDriven  : forward moves + backtrack moves until G is reached
 *
 *  EXAMPLE
 *      S . #
 *      . # .
 *      . . G
 *    S(0,0) -> E to (0,1) -> dead end, drive back to (0,0)
 *           -> S to (1,0) -> (2,0) -> (2,1) -> (2,2) = G
 *    path = (0,0) (1,0) (2,0) (2,1) (2,2)
 *    cellsVisited = 6, movesDriven = 1 + 1 + 4 = 6
 *
 *  CONSTRAINTS
 *    up to 1000 x 1000 cells, exactly one 'S' and at most one 'G'
 *
 *  TARGET : O(R * C) time and memory
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Cell { int row; int col; };   (+ operator== for tests)
//
//  2. struct ExplorationResult {
//       bool found; std::vector<Cell> path;
//       std::size_t cellsVisited; std::size_t movesDriven;
//     };
//
//  3. class Maze           - owns the grid, validates it (rectangular, one S),
//                            exposes start(), isFree(cell), isGoal(cell),
//                            inBounds(cell)
//     class MazeExplorer   - explicit DFS over a Maze
//       ExplorationResult explore(const Maze& maze) const;
//
//  4. The key to counting backtrack moves: push FRAMES, not just cells.
//       struct Frame { Cell cell; int nextDir; };   // nextDir in 0..4
//     Loop:
//       look at the top frame; if nextDir == 4 -> all directions tried:
//           pop it, and if the stack is not empty that pop is ONE drive-back move
//       else try direction nextDir++ ; if the neighbour is free and unvisited
//           -> mark visited, push a new frame, that is ONE forward move
//     When the goal is pushed, the stack (bottom -> top) IS the path.
//
//  5. Keep the direction table as two constexpr arrays:
//       dRow = {-1, 0, 1, 0}, dCol = {0, 1, 0, -1}
//
//  6. main(): the example, a maze with no G (found = false; the robot ends
//     back at S, so movesDriven is even), and a maze where S is boxed in.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Write your code below.
