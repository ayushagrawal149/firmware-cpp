/*
 * =============================================================================
 *  001_Array / Problem 08 : Uniform Arc-Length Path Resampler
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A global planner returns a 2D path as a polyline (array of points) with
 *  very uneven spacing. The path-tracking controller needs the same path
 *  resampled so that consecutive points are exactly `ds` metres apart along
 *  the path (arc length).
 *
 *  Design a PathResampler class (and a Point2D type) that:
 *    - returns points at arc lengths 0, ds, 2ds, ... that lie ON the original
 *      polyline (linear interpolation inside the segment containing them),
 *    - always includes the final path point, even if the remaining distance
 *      is shorter than ds,
 *    - also exposes the cumulative arc-length array of the INPUT path,
 *    - correctly skips zero-length segments (duplicate consecutive points),
 *    - returns the single point for a one-point path, and throws for an empty
 *      path or ds <= 0.
 *
 *  EXAMPLE
 *    path = (0,0) -> (3,0) -> (3,4),   ds = 2.0       (total length 7)
 *    output = (0,0), (2,0), (3,1), (3,3), (3,4)
 *    cumulative arc length of input = [0, 3, 7]
 *
 *  CONSTRAINTS
 *    1 <= path size <= 10^5, coordinates fit in double
 *
 *  TARGET : O(n + m) time where m is the number of output points
 *           (walk the input once; do NOT binary-search for every output point)
 * =============================================================================
 */
