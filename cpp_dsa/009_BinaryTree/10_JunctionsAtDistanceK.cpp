/*
 * =============================================================================
 *  009_BinaryTree / Problem 10 : Warehouse Junctions at Distance K
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  The aisles of an automated warehouse form a binary tree of junctions
 *  (each junction id is unique). A robot is broken down at junction
 *  `target`. The fleet manager wants to:
 *    1. atDistance(target, K): every junction exactly K aisle segments away
 *       from target (to re-route robots that would arrive there next),
 *    2. withinDistance(target, K): every junction at distance <= K,
 *       excluding target itself (the keep-out zone around the breakdown).
 *  Both sorted ascending.
 *
 *  A tree node only knows its children, but the answer also lies ABOVE the
 *  target and in sibling subtrees. Turn the tree into an undirected graph
 *  (record each node's parent in one DFS), then BFS from the target.
 *
 *  EXAMPLE  (LeetCode level-order notation)
 *    tree = [3,5,1,6,2,0,8,null,null,7,4]
 *                 3
 *               /   \
 *              5     1
 *             / \   / \
 *            6   2 0   8
 *               / \
 *              7   4
 *    atDistance(5, 2)     -> [1, 4, 7]
 *    withinDistance(5, 1) -> [2, 3, 6]
 *    atDistance(5, 0)     -> [5]
 *    atDistance(7, 10)    -> []
 *  (atDistance is LeetCode 863.)
 *
 *  CONSTRAINTS
 *    1 <= nodes <= 500, 0 <= K <= 1000; target exists in the tree
 *
 *  TARGET : O(n) per query
 * =============================================================================
 */
