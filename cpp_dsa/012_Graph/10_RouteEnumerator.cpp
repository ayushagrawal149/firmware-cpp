/*
 * =============================================================================
 *  012_Graph / Problem 10 : Alternative Route Enumerator (DFS Backtracking)
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A traffic manager for autonomous shuttles keeps a DIRECTED lane graph
 *  (lane segments 0 .. n-1, edge u -> v when v can follow u). When a lane is
 *  blocked, it wants every alternative route between two segments.
 *
 *  Design a RouteEnumerator class:
 *    addLane(u, v)
 *    allRoutes(src, dst, maxHops)
 *        every SIMPLE path (no segment repeated) from src to dst with at
 *        most maxHops edges, sorted lexicographically. DFS + backtracking:
 *        mark on the way in, unmark on the way out.
 *    countRoutesDag(src, dst)
 *        number of paths when the graph is a DAG, via DFS + MEMOISATION
 *        (paths(u) = sum of paths(v) over successors v). Throw if a cycle
 *        is found (the count would be infinite / ill-defined).
 *
 *  EXAMPLES
 *    lanes 0->1 0->2 1->3 2->3
 *      allRoutes(0, 3, 10)  = [0 1 3] [0 2 3]
 *      countRoutesDag(0, 3) = 2
 *    lanes 0->1 1->2 2->0 2->3                    (has a cycle)
 *      allRoutes(0, 3, 10)  = [0 1 2 3]
 *      countRoutesDag       -> throws
 *    a 10 x 10 grid DAG (each node -> right and down neighbour)
 *      countRoutesDag(top-left, bottom-right) = 48620   (C(18, 9))
 *      allRoutes would produce 48620 paths - measure how much slower
 *      enumeration is than counting, and explain why
 *  (allRoutes on a DAG is LeetCode 797, All Paths From Source to Target.)
 *
 *  TARGET : allRoutes is output-sensitive (exponential in the worst case);
 *           countRoutesDag O(V + E)
 * =============================================================================
 */
