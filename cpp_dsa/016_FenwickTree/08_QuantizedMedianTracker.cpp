/*
 * =============================================================================
 *  016_FenwickTree / Problem 08 : Encoder Median Filter over a Quantised Domain
 *  Source : Motion Control (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  An absolute encoder produces integer readings in a KNOWN, bounded domain
 *  0 .. V-1 (for example V = 65536 for a 16-bit encoder). EMI spikes create
 *  outliers, so the controller uses a sliding MEDIAN over the last W
 *  readings. Two heaps work (011_Heap/04), but when the value domain is
 *  bounded a Fenwick tree over VALUES is simpler and has no lazy deletion:
 *
 *    count[v] = how many readings in the window equal v
 *    insert v  -> add(v, +1)       expire v -> add(v, -1)
 *    k-th smallest -> binary lifting over the Fenwick tree (see
 *                     02_CumulativeDistanceIndex), O(log V)
 *
 *  Design a QuantizedMedianTracker class:
 *    constructor(domainSize V, window W)
 *    push(reading)        throw if reading is outside 0..V-1
 *    median()             the LOWER median: the ceil(m/2)-th smallest of the
 *                         m readings currently in the window
 *    kth(k)               k-th smallest in the window (1-based)
 *    size()
 *
 *  EXAMPLE  (V = 16, W = 5)
 *    push 3, 9, 1, 15, 7    window [3 9 1 15 7]   sorted 1 3 7 9 15   median 7
 *    push 0                 window [9 1 15 7 0]   sorted 0 1 7 9 15   median 7
 *    push 2                 window [1 15 7 0 2]   sorted 0 1 2 7 15   median 2
 *    kth(5) = 15
 *    before the window is full: push 4, 8 into an empty tracker -> median 4
 *
 *  TARGET : O(log V) per push and per median, O(V + W) memory
 * =============================================================================
 */
