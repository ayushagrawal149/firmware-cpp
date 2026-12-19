/*
 * =============================================================================
 *  006_Deque / Problem 09 : Bounded Jog History with Coalescing
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A CNC operator jogs axes with a handwheel, producing many tiny jog
 *  commands (axis, delta, timestamp). The controller keeps an undo history
 *  that must stay small and must undo a whole handwheel "burst" at once.
 *
 *  Design a JogHistory class:
 *    jog(axis, delta, tMs)
 *        Apply the jog to the machine position. If the most recently APPLIED
 *        history entry is on the same axis and its last jog was at most
 *        `coalesceMs` ago, merge into it (add the delta). Otherwise create a
 *        new entry. Any redo entries are discarded. If the history exceeds
 *        `capacity`, drop the OLDEST entry (it can no longer be undone).
 *        Never coalesce with an entry right after an undo() or redo().
 *    undo() / redo()  apply the inverse / re-apply; false if nothing to do
 *    position(axis)   current machine position of that axis (starts at 0)
 *    entries()        the history, oldest first (for tests)
 *
 *  A deque is the natural container: new entries at the back, eviction at
 *  the front, and a cursor index for undo/redo.
 *
 *  EXAMPLE  (capacity 3, coalesceMs 200)
 *    jog(X,+1,0), jog(X,+1,100)          -> entries [X+2]
 *    jog(Y,+5,150)                       -> [X+2, Y+5]
 *    jog(X,+1,500)                       -> [X+2, Y+5, X+1]   X=3 Y=5
 *    undo -> X=2,  undo -> Y=0,  redo -> Y=5
 *    jog(Z,+2,900)                       -> [X+2, Y+5, Z+2]   (X+1 discarded)
 *    jog(Z,+1,1000)                      -> [X+2, Y+5, Z+3]
 *    jog(X,-1,2000)                      -> [Y+5, Z+3, X-1]   (X+2 dropped)
 *    position: X=1 Y=5 Z=3
 *    undo x3 -> X=2 Y=0 Z=0;  4th undo -> false
 *
 *  TARGET : O(1) amortised for every operation
 * =============================================================================
 */
