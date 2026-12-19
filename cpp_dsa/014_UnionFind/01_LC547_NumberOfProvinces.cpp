/*
 * =============================================================================
 *  014_UnionFind / Problem 01 : Number of Provinces
 *  Source : LeetCode 547 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  There are n cities. Some of them are connected, while some are not. If
 *  city a is connected directly with city b, and city b is connected directly
 *  with city c, then city a is connected indirectly with city c.
 *
 *  A province is a group of directly or indirectly connected cities and no
 *  other cities outside of the group.
 *
 *  You are given an n x n matrix isConnected where isConnected[i][j] = 1 if
 *  the i-th city and the j-th city are directly connected, and 0 otherwise.
 *  Return the total number of provinces.
 *
 *  This problem can be solved with DFS/BFS too (see 012_Graph). Here, build
 *  the classic DISJOINT SET UNION (union-find) with BOTH optimisations:
 *    - path compression in find()
 *    - union by size in unite()
 *  You will reuse this class in every problem of this folder - write it
 *  until you can do it from memory in 3 minutes.
 *
 *  EXAMPLE 1   Input: [[1,1,0],[1,1,0],[0,0,1]]   Output: 2
 *  EXAMPLE 2   Input: [[1,0,0],[0,1,0],[0,0,1]]   Output: 3
 *
 *  CONSTRAINTS
 *    1 <= n <= 200, isConnected[i][i] == 1, the matrix is symmetric
 *
 *  TARGET : O(n^2 * alpha(n)) - alpha is the inverse Ackermann function,
 *           effectively a constant <= 4
 * =============================================================================
 */

#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

class DisjointSet {
public:
    explicit DisjointSet(int n) : parent_(n), size_(n, 1), components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);   // everyone is their own root
    }

    int find(int x) {
        // TODO: path compression - point x (and ideally every node on the
        //       path) directly at the root
        return x;   // placeholder (safe index) - replace with the real find
    }

    // Returns true if a and b were in different sets (a merge happened).
    bool unite(int a, int b) {
        // TODO: find both roots; same root -> false;
        //       attach the SMALLER tree under the larger; update size_ and
        //       components_
        (void)a;
        (void)b;
        return false;
    }

    bool connected(int a, int b) { return find(a) == find(b); }
    int components() const { return components_; }
    int sizeOf(int x) { return size_[find(x)]; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;   // only meaningful at roots
    int components_;
};

class Solution {
public:
    int findCircleNum(std::vector<std::vector<int>>& isConnected) {
        // TODO: one DisjointSet of n cities; unite(i, j) for every 1 above
        //       the diagonal; return components()
        (void)isConnected;
        return -1;
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    Solution s;
    std::vector<std::vector<int>> a = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}};
    check(s.findCircleNum(a) == 2, "example 1");
    std::vector<std::vector<int>> b = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    check(s.findCircleNum(b) == 3, "example 2");
    std::vector<std::vector<int>> c = {{1, 0, 0, 1}, {0, 1, 1, 0}, {0, 1, 1, 1}, {1, 0, 1, 1}};
    check(s.findCircleNum(c) == 1, "indirect connection");

    DisjointSet ds(6);
    check(ds.unite(0, 1) && ds.unite(2, 3) && ds.unite(1, 3), "unite returns true on merge");
    check(!ds.unite(0, 2), "unite returns false inside one set");
    check(ds.connected(0, 3) && !ds.connected(0, 4), "connected");
    check(ds.components() == 3 && ds.sizeOf(2) == 4, "components and sizes");

    DisjointSet chain(100000);
    for (int i = 1; i < 100000; ++i) chain.unite(i - 1, i);
    check(chain.components() == 1 && chain.connected(0, 99999), "long chain stays fast");
    return 0;
}
