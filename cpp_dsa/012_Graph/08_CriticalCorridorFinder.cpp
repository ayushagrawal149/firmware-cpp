/*
 * =============================================================================
 *  012_Graph / Problem 08 : Critical Corridors and Junctions (Tarjan)
 *  Source : Motion Planning / Facility Robustness (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A warehouse roadmap is an undirected graph of junctions and corridors.
 *  Operations wants to know which single failure would cut the fleet apart:
 *    - BRIDGES: corridors whose closure disconnects the graph
 *    - ARTICULATION POINTS: junctions whose closure disconnects the graph
 *
 *  Design a CriticalCorridorFinder class built from (n, corridors) that
 *  returns both lists:
 *    bridges            each as (min id, max id), sorted
 *    articulationPoints sorted
 *  The graph may be disconnected; analyse every component.
 *
 *  Use ONE DFS with Tarjan's low-link values:
 *    disc[u] = DFS discovery time
 *    low[u]  = smallest disc reachable from u's subtree using at most one
 *              back edge
 *    tree edge u - v is a bridge                  iff low[v] >  disc[u]
 *    non-root u is an articulation point          iff some child v has
 *                                                     low[v] >= disc[u]
 *    the DFS root is an articulation point        iff it has >= 2 DFS children
 *  Be careful with the edge back to the parent (skip it once - and think
 *  about what happens with PARALLEL corridors between the same junctions).
 *
 *  EXAMPLE
 *    n = 7, corridors: 0-1 1-2 2-0 1-3 3-4 4-5 5-3 5-6
 *
 *        0 --- 1 --- 3 --- 4
 *         \   /       \   /
 *           2           5 --- 6
 *
 *    bridges            = (1,3) (5,6)
 *    articulationPoints = 1 3 5
 *  (Bridges alone are LeetCode 1192, Critical Connections in a Network.)
 *
 *  CONSTRAINTS
 *    up to 10^5 junctions and corridors - write the DFS ITERATIVELY or make
 *    sure your recursion depth is acceptable.
 *
 *  TARGET : O(V + E)
 * =============================================================================
 */
