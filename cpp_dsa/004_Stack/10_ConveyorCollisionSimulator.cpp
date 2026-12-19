/*
 * =============================================================================
 *  004_Stack / Problem 10 : Single-Track Shuttle Collision Simulator
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Shuttles run on a single straight track in an automated warehouse. They
 *  are listed from left to right. Each has an id, a mass and a direction
 *  (+1 = moving right, -1 = moving left). All shuttles move at the same speed.
 *
 *  When a right-moving shuttle meets a left-moving one, the heavier one
 *  pushes the lighter one off the track (it is removed); if both masses are
 *  equal, both are removed. Shuttles moving in the same direction never meet,
 *  and a left-mover to the LEFT of a right-mover never meets it.
 *
 *  Design a ShuttleTrackSimulator class that returns:
 *    1. the surviving shuttles, left to right
 *    2. the collision log, in the order your algorithm resolves them:
 *       (rightMoverId, leftMoverId, survivorId or "none")
 *    3. the total mass pushed off the track
 *
 *  EXAMPLES  (written as signed mass: +right, -left; ids are positions 0..n-1)
 *    [5, 10, -5]      -> survivors [5, 10]      1 collision, mass removed 5
 *    [8, -8]          -> survivors []           1 collision, mass removed 16
 *    [10, 2, -5]      -> survivors [10]         2 collisions (2 vs -5, then
 *                                               10 vs -5), mass removed 7
 *    [-2, -1, 1, 2]   -> survivors [-2,-1,1,2]  0 collisions
 *
 *  CONSTRAINTS
 *    2 <= n <= 10^4, 1 <= mass <= 1000
 *
 *  TARGET : O(n) time with a stack of right-moving survivors
 *           (this is LeetCode 735's idea - here with ids, logging and mass)
 * =============================================================================
 */
