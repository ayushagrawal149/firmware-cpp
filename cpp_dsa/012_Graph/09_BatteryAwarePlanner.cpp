/*
 * =============================================================================
 *  012_Graph / Problem 09 : Battery-Aware Shortest Path (BFS on State Space)
 *  Source : Motion Planning (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A small delivery robot drives on a grid. Each 4-directional move uses one
 *  unit of battery. Its battery capacity is B and it starts FULL. Driving
 *  onto a charging cell 'C' instantly refills the battery to B. The robot
 *  can only make a move if it has at least 1 unit left (arriving with 0 is
 *  fine).
 *
 *  Grid: 'S' start, 'G' goal, '.' free, '#' wall, 'C' charger.
 *  Return the minimum number of moves from S to G, or -1.
 *
 *  The position alone is NOT a valid BFS node: reaching the same cell with
 *  more battery can be strictly better. The graph node is the STATE
 *  (row, col, battery). Design a BatteryAwarePlanner class that builds this
 *  implicit graph and runs BFS on it, and also returns the path of cells.
 *
 *  EXAMPLE
 *      S . . # G
 *      . # . # .
 *      . # C . .
 *
 *    B = 4 -> 8 moves:
 *      (0,0)(0,1)(0,2)(1,2)(2,2)=C [arrives with 0, refilled to 4]
 *      (2,3)(2,4)(1,4)(0,4)=G      [arrives with 0]
 *    B = 3 -> -1   (the charger is 4 moves away; nothing else leads to G)
 *    B = 8 -> 8
 *
 *  CONSTRAINTS
 *    up to 100 x 100 cells, 1 <= B <= 100
 *
 *  TARGET : O(R * C * (B + 1)) states, each with 4 edges.
 *  FOLLOW-UP : dominance pruning - if a cell was already reached with
 *              battery b' >= b in no more moves, the new state (cell, b)
 *              is useless. How much does that save?
 * =============================================================================
 */
