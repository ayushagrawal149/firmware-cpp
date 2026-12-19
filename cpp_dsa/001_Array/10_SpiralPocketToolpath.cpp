/*
 * =============================================================================
 *  001_Array / Problem 10 : Spiral Pocket-Clearing Toolpath (CNC)
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A CNC mill clears a rectangular pocket discretised into an R x C grid.
 *  grid[r][c] == 0 means material to remove, grid[r][c] == 1 means an ISLAND
 *  that must be left standing.
 *
 *  The tool follows an inward spiral starting at (0,0):
 *    - CLOCKWISE  : right along the top row, down the right column,
 *                   left along the bottom row, up the left column, repeat.
 *    - COUNTER_CLOCKWISE : down the left column first, then right, up, left.
 *
 *  Island cells are skipped. Each maximal run of skipped island cells that is
 *  FOLLOWED by at least one more cut cell costs one RETRACT (lift, rapid,
 *  plunge). Islands at the very end of the spiral cost nothing.
 *
 *  Design a SpiralToolpathGenerator class that returns:
 *    - the ordered list of (row, col) cells actually cut,
 *    - the number of retracts.
 *  Direction is chosen with an enum passed to the constructor.
 *  Reject a non-rectangular grid by throwing std::invalid_argument.
 *
 *  EXAMPLE (3 x 4, island at (1,1), CLOCKWISE)
 *    spiral order: (0,0)(0,1)(0,2)(0,3)(1,3)(2,3)(2,2)(2,1)(2,0)(1,0)(1,1)(1,2)
 *    cut order   : same without (1,1)  -> 11 cells
 *    retracts    : 1  ((1,1) is skipped and (1,2) follows)
 *
 *  CONSTRAINTS
 *    1 <= R, C <= 1000
 *
 *  TARGET : O(R * C) time, O(1) extra space besides the output
 * =============================================================================
 */
