/*
 * =============================================================================
 *  015_SegmentTree / Problem 10 : Lidar Sector Proximity Counts (Merge Sort Tree)
 *  Source : Motion Planning / Collision Checking (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A 2D lidar returns one range (metres) per beam, beams indexed by angle
 *  0 .. n-1. The collision checker asks many SECTOR questions on the same
 *  scan:
 *    countCloser(l, r, d)   how many beams l..r returned a range STRICTLY
 *                           less than d (obstacles inside the danger radius
 *                           of that sector)
 *    kthClosest(l, r, k)    the k-th smallest range among beams l..r
 *                           (k = 1 is the nearest obstacle in the sector)
 *  The scan does not change between queries (static data, many queries).
 *
 *  Design a MergeSortTree class: a segment tree where every node stores the
 *  SORTED list of the ranges in its interval (exactly the intermediate
 *  arrays of merge sort). countCloser visits O(log n) nodes and binary-
 *  searches each with std::lower_bound -> O(log^2 n). kthClosest binary-
 *  searches over the answer VALUE using countCloser.
 *
 *  EXAMPLE
 *    ranges = [5.0, 1.2, 3.3, 0.8, 7.1, 2.2, 0.5, 4.4]
 *    countCloser(1, 5, 3.0) = 3       (1.2, 0.8, 2.2)
 *    countCloser(0, 7, 1.0) = 2       (0.8, 0.5)
 *    countCloser(4, 4, 7.1) = 0       (strictly less)
 *    kthClosest(0, 7, 1)    = 0.5
 *    kthClosest(1, 5, 2)    = 1.2     (sorted: 0.8 1.2 2.2 3.3 7.1)
 *
 *  CONSTRAINTS
 *    n up to 10^5 beams, up to 10^5 queries per scan
 *
 *  TARGET : O(n log n) build and memory; countCloser O(log^2 n);
 *           kthClosest O(log^3 n) (or O(log^2 n) if you binary-search over
 *           the root's sorted array of values instead of real numbers)
 * =============================================================================
 */
