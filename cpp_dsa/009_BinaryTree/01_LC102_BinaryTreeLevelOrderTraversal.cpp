/*
 * =============================================================================
 *  009_BinaryTree / Problem 01 : Binary Tree Level Order Traversal
 *  Source : LeetCode 102 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given the root of a binary tree, return the level order traversal of its
 *  nodes' values (i.e. from left to right, level by level).
 *
 *  This is BFS on a tree - the same pattern as BFS on a graph, minus the
 *  visited set (a tree has no cycles).
 *
 *  EXAMPLE 1
 *    Input : root = [3,9,20,null,null,15,7]
 *                3
 *               / \
 *              9  20
 *                /  \
 *               15   7
 *    Output: [[3],[9,20],[15,7]]
 *  EXAMPLE 2   Input: root = [1]   Output: [[1]]
 *  EXAMPLE 3   Input: root = []    Output: []
 *
 *  CONSTRAINTS
 *    0 <= number of nodes <= 2000, -1000 <= Node.val <= 1000
 *
 *  TARGET : O(n) time, O(width) queue memory.
 *  FOLLOW-UP : write the DFS version (pass the depth down) and compare.
 * =============================================================================
 */

#include <iostream>
#include <optional>
#include <queue>
#include <string>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    std::vector<std::vector<int>> levelOrder(TreeNode* root) {
        std::vector<std::vector<int>> levels;
        std::queue<TreeNode*> q;
        // TODO: push root (if any); while the queue is not empty:
        //         n = q.size()  <- the number of nodes on THIS level
        //         pop exactly n nodes, record their values, push their children
        (void)root;
        (void)q;
        return levels;
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

// Builds a tree from LeetCode's level-order notation (nullopt = null).
static TreeNode* buildTree(const std::vector<std::optional<int>>& values) {
    if (values.empty() || !values[0]) return nullptr;
    TreeNode* root = new TreeNode(*values[0]);
    std::queue<TreeNode*> q;
    q.push(root);
    std::size_t i = 1;
    while (!q.empty() && i < values.size()) {
        TreeNode* node = q.front();
        q.pop();
        if (i < values.size() && values[i]) { node->left = new TreeNode(*values[i]); q.push(node->left); }
        ++i;
        if (i < values.size() && values[i]) { node->right = new TreeNode(*values[i]); q.push(node->right); }
        ++i;
    }
    return root;
}

static void freeTree(TreeNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

int main() {
    using Levels = std::vector<std::vector<int>>;
    Solution s;

    TreeNode* a = buildTree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    check(s.levelOrder(a) == Levels{{3}, {9, 20}, {15, 7}}, "example 1");
    freeTree(a);

    TreeNode* b = buildTree({1});
    check(s.levelOrder(b) == Levels{{1}}, "single node");
    freeTree(b);

    check(s.levelOrder(nullptr).empty(), "empty tree");

    TreeNode* c = buildTree({1, 2, std::nullopt, 3, std::nullopt, 4});
    check(s.levelOrder(c) == Levels{{1}, {2}, {3}, {4}}, "left-leaning chain");
    freeTree(c);
    return 0;
}
