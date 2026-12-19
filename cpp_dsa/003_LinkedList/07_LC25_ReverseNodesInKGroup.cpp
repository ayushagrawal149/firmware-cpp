/*
 * =============================================================================
 *  003_LinkedList / Problem 07 : Reverse Nodes in k-Group
 *  Source : LeetCode 25 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given the head of a linked list, reverse the nodes of the list k at a
 *  time, and return the modified list.
 *
 *  k is a positive integer and is less than or equal to the length of the
 *  list. If the number of nodes is not a multiple of k then the left-out
 *  nodes at the end should remain as they are.
 *
 *  You may not alter the values in the list's nodes; only the nodes
 *  themselves may be changed.
 *
 *  Use the LeetCode definitions:
 *      struct ListNode {
 *          int val; ListNode* next;
 *          ListNode(int x) : val(x), next(nullptr) {}
 *      };
 *      class Solution { public: ListNode* reverseKGroup(ListNode* head, int k); };
 *
 *  EXAMPLE 1   Input: head = [1,2,3,4,5], k = 2    Output: [2,1,4,3,5]
 *  EXAMPLE 2   Input: head = [1,2,3,4,5], k = 3    Output: [3,2,1,4,5]
 *
 *  CONSTRAINTS
 *    The number of nodes in the list is n.
 *    1 <= k <= n <= 5000
 *    0 <= Node.val <= 1000
 *
 *  FOLLOW-UP : Can you solve the problem in O(1) extra memory space
 *              (i.e. iteratively, without recursion)?
 * =============================================================================
 */
