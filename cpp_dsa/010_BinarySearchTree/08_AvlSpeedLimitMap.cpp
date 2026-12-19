/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 08 : AVL Speed-Limit Map
 *  Source : Motion Planning (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  An autonomous vehicle's route is divided into speed ZONES. A zone starts
 *  at road position s (metres) and lasts until the next zone starts. Map
 *  updates arrive mostly in INCREASING s order - the worst case for a plain
 *  BST, which degenerates into a linked list.
 *
 *  Design a self-balancing AVL tree AvlSpeedLimitMap:
 *    setZone(s, limitKph)     insert, or update an existing zone start
 *    removeZone(s)            false if absent
 *    limitAt(s)               limit of the zone containing s, i.e. the value
 *                             at the FLOOR key; nullopt before the first zone
 *    height()                 empty tree = 0, single node = 1
 *    isBalanced()             check |height(left) - height(right)| <= 1 at
 *                             EVERY node and that the BST order holds
 *                             (use it in tests after every operation)
 *  Implement the four rebalancing cases (LL, RR, LR, RL) for BOTH insert and
 *  erase. Store the height in each node and update it bottom-up.
 *
 *  EXAMPLE
 *    setZone(0, 50) setZone(100, 30) setZone(250, 60)
 *    limitAt(120) = 30    limitAt(0) = 50    limitAt(-5) = none
 *    limitAt(1000) = 60
 *    insert keys 1..1000 in increasing order -> height() <= 14 and
 *    isBalanced() stays true (a plain BST would reach height 1000)
 *    remove every even key -> still balanced
 *
 *  TARGET : O(log n) per operation, guaranteed
 * =============================================================================
 */
