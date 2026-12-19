/*
 * =============================================================================
 *  005_Queue / Problem 08 : Discrete Joint-Space Planner (BFS on States)
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A 4-joint robot arm is commanded in discrete joint positions 0..9 per
 *  joint, written as a 4-digit string, e.g. "0371". One MOVE changes exactly
 *  one joint by +1 or -1 step.
 *    - CONTINUOUS joints wrap around (9 -> 0 and 0 -> 9).
 *    - LIMITED joints do not wrap (0 and 9 are hard stops).
 *  Some configurations are FORBIDDEN (self-collision). The arm may never
 *  pass through them; if the start itself is forbidden the answer is -1.
 *
 *  Design a JointSpacePlanner class:
 *    constructor(forbidden configs, per-joint continuous flags)
 *    minMoves(start, target)  -> minimum number of moves, or -1
 *    plan(start, target)      -> the sequence of configurations
 *                                (start ... target), or empty if impossible
 *
 *  Treat each configuration as a GRAPH NODE and run BFS. Encode a
 *  configuration as an int 0..9999 so visited/parent can be flat arrays
 *  instead of hash sets of strings.
 *
 *  EXAMPLES (all joints continuous)
 *    forbidden = {"0201","0101","0102","1212","2002"}
 *    minMoves("0000", "0202") = 6          (this is LeetCode 752)
 *
 *    forbidden = {"8887","8889","8878","8898","8788","8988","7888","9888"}
 *    minMoves("0000", "8888") = -1         (target boxed in)
 *
 *    no forbidden configs
 *    minMoves("0000", "0009") = 1          (joint 3 wraps 0 -> 9)
 *    same, but joint 3 is LIMITED -> 9
 *
 *  TARGET : O(10^4 * 8) time, O(10^4) memory.
 *  FOLLOW-UP : bidirectional BFS - how much does it cut the explored states?
 * =============================================================================
 */
