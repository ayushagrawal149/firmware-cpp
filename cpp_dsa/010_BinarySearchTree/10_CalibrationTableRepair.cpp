/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 10 : Corrupted Calibration Table Repair
 *  Source : Motion Control firmware (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A joint-torque sensor's calibration table is stored as a BST keyed by the
 *  raw ADC reading; each node carries the calibrated torque. A firmware bug
 *  swapped exactly TWO entries (key AND payload moved together) so the tree
 *  is no longer a valid BST, and lookups return wrong torques.
 *
 *  Design a CalibrationTable class that can:
 *    - build itself from (rawReading, torque) pairs in the given insertion order
 *    - corruptSwap(rawA, rawB) - test helper that swaps two entries in place
 *    - repair(): find the two misplaced entries and swap them back WITHOUT
 *      changing the tree's shape
 *    - isValid(), lookup(raw), inorderKeys()
 *
 *  An in-order traversal of a BST is sorted. After one swap, the in-order
 *  sequence has either ONE adjacent inversion (the swapped nodes are
 *  neighbours in order) or TWO inversions - the first element of the first
 *  inversion and the second element of the last inversion are the culprits.
 *
 *  EXAMPLES  (keys only, LeetCode level-order notation)
 *    [1,3,null,null,2]     -> repaired to [3,1,null,null,2]
 *    [3,1,4,null,null,2]   -> repaired to [2,1,4,null,null,3]
 *  (Keys-only version: LeetCode 99, Recover Binary Search Tree.)
 *
 *  TARGET : O(n) time with O(h) memory (recursive or stack in-order).
 *  FOLLOW-UP : O(1) extra memory using a Morris traversal (temporarily
 *              threads right pointers - restore them!). The controller has
 *              no spare RAM for a stack.
 * =============================================================================
 */
