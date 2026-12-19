/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 01 : Validate Binary Search Tree
 *  Source : LeetCode 98 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given the root of a binary tree, determine if it is a valid binary search
 *  tree (BST). A valid BST is defined as follows:
 *    - The left subtree of a node contains only nodes with keys STRICTLY
 *      LESS than the node's key.
 *    - The right subtree of a node contains only nodes with keys STRICTLY
 *      GREATER than the node's key.
 *    - Both the left and right subtrees must also be binary search trees.
 *
 *  The classic mistake: only comparing each node with its direct children.
 *  [5,4,6,null,null,3,7] passes that check but is NOT a BST (3 sits in the
 *  right subtree of 5).
 *
 *  EXAMPLE 1   Input: root = [2,1,3]                  Output: true
 *  EXAMPLE 2   Input: root = [5,1,4,null,null,3,6]    Output: false
 *
 *  CONSTRAINTS
 *    1 <= number of nodes <= 10^4
 *    -2^31 <= Node.val <= 2^31 - 1      (so INT_MIN / INT_MAX are valid keys!)
 *
 *  TARGET : O(n) time, O(h) recursion. Pass down an open interval
 *           (lower, upper) using long long or nullable bounds.
 * =============================================================================
 */

#include <climits>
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
    bool isValidBST(TreeNode* root) { return valid(root, LLONG_MIN, LLONG_MAX); }

private:
    // Every key in this subtree must lie strictly inside (lower, upper).
    bool valid(TreeNode* node, long long lower, long long upper) {
        // TODO: empty subtree is valid; check node->val against the bounds;
        //       recurse left with upper = val, right with lower = val
        (void)node;
        (void)lower;
        (void)upper;
        return false;
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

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

static bool run(const std::vector<std::optional<int>>& values) {
    TreeNode* root = buildTree(values);
    bool result = Solution().isValidBST(root);
    freeTree(root);
    return result;
}

int main() {
    const auto null = std::nullopt;
    check(run({2, 1, 3}), "example 1");
    check(!run({5, 1, 4, null, null, 3, 6}), "example 2");
    check(!run({5, 4, 6, null, null, 3, 7}), "grandchild violates ancestor bound");
    check(run({INT_MAX}), "INT_MAX key");
    check(run({INT_MIN, null, INT_MAX}), "INT_MIN and INT_MAX keys");
    check(!run({1, 1}), "duplicates are not allowed");
    check(run({8, 4, 12, 2, 6, 10, 14}), "perfect BST");
    return 0;
}
