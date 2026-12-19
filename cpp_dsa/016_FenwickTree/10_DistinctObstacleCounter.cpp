/*
 * =============================================================================
 *  016_FenwickTree / Problem 10 : Distinct Tracked Obstacles in a Frame Range
 *  Source : Motion Planning / Perception (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A perception log records, for every camera frame 0 .. n-1, the track id
 *  of the closest obstacle in front of the vehicle. Analysts ask many
 *  questions of the form:
 *      distinct(l, r) = how many DIFFERENT track ids appear in frames l..r
 *  (e.g. "how many different obstacles did we follow during this lane
 *   change?").
 *
 *  Design a DistinctObstacleCounter class that answers Q offline queries
 *  in O((n + Q) log n):
 *    - sort the queries by their right end r
 *    - sweep frames from left to right; for frame i with id x:
 *        if x was last seen at frame p, add(p, -1)   (forget the OLD position)
 *        add(i, +1) and remember last[x] = i
 *      so at any moment only the LATEST occurrence of each id is counted
 *    - when the sweep reaches a query's r, its answer is the Fenwick range
 *      sum over [l, r]
 *    - return answers in the original query order
 *  Explain in a comment why counting only the latest occurrence gives the
 *  right answer for every query whose right end is the current frame.
 *
 *  EXAMPLE
 *    ids per frame = [1, 1, 2, 1, 3]
 *    distinct(0, 4) = 3       distinct(1, 3) = 2       distinct(2, 4) = 3
 *    distinct(0, 1) = 1       distinct(3, 3) = 1
 *  (Classic name: SPOJ DQUERY.)
 *
 *  CONSTRAINTS
 *    n up to 3 * 10^5 frames, Q up to 2 * 10^5, track ids up to 10^9
 *    (use a hash map for last[])
 *
 *  TARGET : O((n + Q) log n)
 * =============================================================================
 */
