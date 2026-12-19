/*
 * =============================================================================
 *  009_BinaryTree / Problem 08 : 2D k-d Tree for Nearest-Obstacle Queries
 *  Source : Motion Planning (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Sampling-based planners (RRT, PRM) and lidar processing constantly ask
 *  "which stored point is closest to this one?". A k-d tree is a binary
 *  tree that splits space alternately on x and y.
 *
 *  Design a KdTree2D class:
 *    build(points)      BALANCED build: at depth d split on axis d % 2 at the
 *                       median point (std::nth_element), recurse on both halves
 *    insert(point)      plain BST-style insert by the node's axis (may unbalance)
 *    nearest(q)         closest point to q (Euclidean). Prune a subtree when
 *                       the distance from q to the splitting line is greater
 *                       than the best distance found so far. Search the side
 *                       of the split that contains q FIRST.
 *    kNearest(q, k)     the k closest points, closest first
 *                       (keep a bounded max-heap of size k)
 *    radiusSearch(q, r) every point within distance r, any order
 *    lastVisited()      nodes visited by the last query (to prove pruning)
 *  Compare squared distances; never call sqrt inside the search.
 *
 *  EXAMPLE
 *    points = (2,3) (5,4) (9,6) (4,7) (8,1) (7,2)
 *    nearest((9,2))         -> (8,1)
 *    nearest((6,5))         -> (5,4)
 *    kNearest((6,5), 2)     -> (5,4), (4,7)    ((4,7) is sqrt(8) away,
 *                                               (7,2) is sqrt(10) away)
 *    radiusSearch((5,5), 2) -> (5,4)
 *
 *  CONSTRAINTS
 *    up to 10^6 points; queries far outnumber inserts
 *
 *  TARGET : O(n log n) build, about O(log n) per nearest query on random data
 *           (worst case O(n) - give an input that causes it)
 * =============================================================================
 */
