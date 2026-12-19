/*
 * =============================================================================
 *  014_UnionFind / Problem 07 : Min Cost to Connect All Points
 *  Source : LeetCode 1584 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  You are given an array points representing integer coordinates of some
 *  points on a 2D plane, where points[i] = [x_i, y_i].
 *
 *  The cost of connecting two points [x_i, y_i] and [x_j, y_j] is the
 *  Manhattan distance between them: |x_i - x_j| + |y_i - y_j|.
 *
 *  Return the minimum cost to make all points connected. All points are
 *  connected if there is exactly one simple path between any two points.
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int minCostConnectPoints(std::vector<std::vector<int>>& points); };
 *
 *  (Motion angle: the cheapest network of guide-wires / magnetic tape linking
 *   all AGV stations on a factory floor is a minimum spanning tree.)
 *
 *  EXAMPLE 1
 *    Input : points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
 *    Output: 20
 *  EXAMPLE 2
 *    Input : points = [[3,12],[-2,5],[-4,1]]
 *    Output: 18
 *
 *  CONSTRAINTS
 *    1 <= points.length <= 1000
 *    -10^6 <= x_i, y_i <= 10^6
 *    All pairs (x_i, y_i) are distinct.
 *
 *  TARGET : Kruskal's algorithm with your union-find: build all n(n-1)/2
 *           edges, sort by cost, unite until n-1 edges are taken -
 *           O(n^2 log n). Then compare with Prim's algorithm on the dense
 *           graph in O(n^2) without a heap, and explain when each wins.
 * =============================================================================
 */
