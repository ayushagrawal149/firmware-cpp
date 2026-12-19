/*
 * =============================================================================
 *  008_HashTable / Problem 10 : Multi-Robot Path Conflict Detector
 *  Source : Motion Planning / Multi-Agent Path Finding (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A warehouse fleet manager plans a path for every robot on a grid. A plan
 *  is the list of cells a robot occupies at times t = 0, 1, 2, ... After its
 *  last step a robot STAYS at its final cell forever.
 *
 *  Before the plans are released, detect conflicts:
 *    VERTEX conflict : two robots in the same cell at the same time t
 *    EDGE conflict   : two robots swap cells between t and t + 1
 *                      (robot a: u -> v, robot b: v -> u)
 *
 *  Design a ConflictDetector class:
 *    firstConflict(plans) -> the conflict with the smallest time
 *        tie-breaks: vertex before edge at the same t, then smallest robot
 *        pair (a < b, compared lexicographically)
 *        For an edge conflict between t and t + 1, report time t.
 *    allConflicts(plans)  -> every conflict, sorted the same way
 *
 *  Use hash maps keyed by (cell, t) and by (from, to, t) - write the hash
 *  functors yourself. Checking every pair of robots at every step is
 *  O(R^2 * T) and is not acceptable.
 *
 *  EXAMPLES
 *    R0: (0,0) (0,1) (0,2)     R1: (0,2) (0,1) (0,0)
 *        -> vertex conflict, robots 0 & 1, cell (0,1), t = 1
 *    R0: (0,0) (0,1)           R1: (0,1) (0,0)
 *        -> edge conflict, robots 0 & 1, t = 0
 *    R0: (1,0) (1,1)           (stays at (1,1) from t = 1 on)
 *    R1: (3,1) (2,1) (2,2) (1,2) (1,1)
 *        -> vertex conflict at (1,1), t = 4  (R0 is parked there)
 *
 *  TARGET : O(total plan length + horizon * robots) time
 * =============================================================================
 */
