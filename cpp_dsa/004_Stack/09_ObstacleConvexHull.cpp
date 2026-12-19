/*
 * =============================================================================
 *  004_Stack / Problem 09 : Obstacle Convex Hull for Collision Checking
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Lidar returns from one obstacle form a 2D point cloud. Planners rarely
 *  collision-check against raw points; they wrap each obstacle in its CONVEX
 *  HULL, a small polygon that is cheap to test.
 *
 *  Design an ObstacleHull class:
 *    - built from a vector of points (duplicates allowed)
 *    - vertices(): hull in counter-clockwise order, starting from the
 *      lowest-x point (lowest y on ties), WITHOUT collinear points on edges
 *    - area()
 *    - contains(p): true if p is inside OR on the boundary (touching an
 *      obstacle counts as a collision)
 *    - handles degenerate input: 1 point, 2 points, all points collinear
 *      (the "hull" is then a point or a segment; area 0)
 *
 *  Use Andrew's monotone chain: sort the points, then build the lower and
 *  upper hulls with a stack, popping while the last turn is not a strict
 *  left turn (cross product <= 0).
 *
 *  EXAMPLE
 *    points   = (0,0) (2,0) (1,1) (2,2) (0,2) (1,0)
 *    vertices = (0,0) (2,0) (2,2) (0,2)       (1,0) is collinear -> dropped
 *    area     = 4
 *    contains((1,1)) = true    contains((2,1)) = true (edge)
 *    contains((3,1)) = false
 *
 *  CONSTRAINTS
 *    1 <= points <= 10^5, integer coordinates up to 10^6 in magnitude
 *    (use 64-bit integers for cross products to avoid overflow)
 *
 *  TARGET : O(n log n) to build, O(log h) for contains() (binary search over
 *           the fan of triangles from vertex 0). An O(h) contains() is an
 *           acceptable first version.
 * =============================================================================
 */
