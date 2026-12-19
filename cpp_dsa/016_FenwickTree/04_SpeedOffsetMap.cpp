/*
 * =============================================================================
 *  016_FenwickTree / Problem 04 : Speed Offset Map (Range Update, Point Query)
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A fleet server tunes the speed profile of a route made of N segments by
 *  sending OFFSETS that apply to whole stretches:
 *      "segments 2..5: +3 km/h"   (dry road)
 *      "segments 4..8: -1 km/h"   (pedestrian zone)
 *  Thousands of such offsets accumulate. The vehicle only ever asks for the
 *  total offset of ONE segment - the one it is about to enter.
 *
 *  Implement SpeedOffsetMap(n):
 *    rangeAdd(l, r, delta)   add delta to every segment l..r
 *    offsetAt(i)             total offset of segment i
 *    reset()
 *
 *  EXAMPLE  (n = 10)
 *    rangeAdd(2, 5, +3)   rangeAdd(4, 8, -1)   rangeAdd(0, 9, +2)
 *    offsetAt(0) = 2   offsetAt(3) = 5   offsetAt(4) = 4
 *    offsetAt(6) = 1   offsetAt(9) = 2
 *
 *  TARGET : O(log n) for both operations
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. The DIFFERENCE ARRAY trick: keep d[] where value(i) = d[0] + ... + d[i].
//     Adding delta on [l, r] is just  d[l] += delta  and  d[r+1] -= delta.
//     A point query is then a PREFIX SUM of d - exactly what a Fenwick tree
//     does in O(log n).
//
//  2. class Fenwick (1-based internally; you wrote it in problem 01):
//       explicit Fenwick(int n);  void add(int i, long long delta);
//       long long prefix(int i) const;
//
//  3. class SpeedOffsetMap
//       public:
//         explicit SpeedOffsetMap(int n);
//         void rangeAdd(int l, int r, long long delta);
//         long long offsetAt(int i) const;
//         void reset();
//       private:
//         int n_;
//         Fenwick diff_;
//     Careful with r + 1 == n: there is no element after the last one, so
//     either size the Fenwick n + 1 or skip that update.
//
//  4. Map the 0-based public indices to 1-based Fenwick positions in ONE
//     place (a small private helper), not scattered through the code.
//
//  5. main(): the example, then a randomised check against a plain vector
//     where rangeAdd loops over l..r.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <vector>

// Write your code below.
