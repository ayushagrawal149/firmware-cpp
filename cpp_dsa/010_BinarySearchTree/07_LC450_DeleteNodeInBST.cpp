/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 07 : Delete Node in a BST
 *  Source : LeetCode 450 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given a root node reference of a BST and a key, delete the node with the
 *  given key in the BST. Return the root node reference (possibly updated)
 *  of the BST.
 *
 *  Basically, the deletion can be divided into two stages:
 *    1. Search for a node to remove.
 *    2. If the node is found, delete the node.
 *
 *  Use the LeetCode definitions:
 *      struct TreeNode { int val; TreeNode* left; TreeNode* right; ... };
 *      class Solution { public: TreeNode* deleteNode(TreeNode* root, int key); };
 *
 *  EXAMPLE 1
 *    Input : root = [5,3,6,2,4,null,7], key = 3
 *    Output: [5,4,6,2,null,null,7]
 *    (Another valid answer is [5,2,6,null,4,null,7].)
 *  EXAMPLE 2
 *    Input : root = [5,3,6,2,4,null,7], key = 0
 *    Output: [5,3,6,2,4,null,7]       (key not in the tree)
 *  EXAMPLE 3
 *    Input : root = [], key = 0
 *    Output: []
 *
 *  CONSTRAINTS
 *    0 <= number of nodes <= 10^4
 *    -10^5 <= Node.val <= 10^5, each node has a unique value
 *    root is a valid BST, -10^5 <= key <= 10^5
 *
 *  TARGET : O(h) time. Free the deleted node (no leaks), and handle all three
 *           cases: leaf, one child, two children. Verify the result with your
 *           solution to 01_LC98_ValidateBST.
 * =============================================================================
 */
