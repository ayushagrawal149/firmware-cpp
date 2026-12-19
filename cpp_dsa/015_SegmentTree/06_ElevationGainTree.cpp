/*
 * =============================================================================
 *  015_SegmentTree / Problem 06 : Maximum Climb in a Route Section
 *  Source : Motion Planning / Energy (Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  An electric vehicle's energy planner stores the route as elevation
 *  CHANGES between consecutive samples: delta[i] metres (negative = downhill).
 *  The battery's peak-power check needs, for any section [l, r] of the route,
 *  the MAXIMUM CUMULATIVE CLIMB: the largest sum of a contiguous sub-range of
 *  delta[l..r] (at least one element). Map updates change single deltas.
 *
 *  Implement ClimbTree:
 *    maxClimb(l, r)     maximum subarray sum inside delta[l..r]
 *    update(i, value)
 *
 *  EXAMPLE
 *    delta = [2, -1, 3, -4, 5, -2]
 *    maxClimb(0, 5) = 5       ([5], or [2,-1,3,-4,5])
 *    maxClimb(0, 2) = 4       ([2,-1,3])
 *    maxClimb(5, 5) = -2      (must take at least one element)
 *    update(3, 0)             delta = [2, -1, 3, 0, 5, -2]
 *    maxClimb(0, 5) = 9       ([2,-1,3,0,5])
 *    maxClimb(1, 3) = 3
 *  (Kadane's algorithm answers ONE range in O(n). This structure answers
 *   any range in O(log n). Classic name: SPOJ GSS1 / GSS3.)
 *
 *  TARGET : O(log n) per query and update
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. Each node stores FOUR values for its interval:
//       sum   total of the interval
//       pre   best sum of a prefix   (starts at the interval's left end)
//       suf   best sum of a suffix   (ends at the interval's right end)
//       best  best sum of any non-empty sub-range
//     A leaf with value x: all four = x.
//
//  2. Merge(L, R):
//       sum  = L.sum + R.sum
//       pre  = max(L.pre, L.sum + R.pre)
//       suf  = max(R.suf, R.sum + L.suf)
//       best = max(L.best, R.best, L.suf + R.pre)
//     Verify the merge by hand on [2, -1] and [3, -4].
//
//  3. The query must return a whole Node (not just `best`), because partial
//     results have to be merged in LEFT-TO-RIGHT order. This merge is NOT
//     commutative - see hint 5 of 05_IterativeEnvelopeTree.
//
//  4. struct Info { long long sum, pre, suf, best; };
//     static Info merge(const Info& a, const Info& b);
//     class ClimbTree { build, update, query(node, lo, hi, l, r) -> Info }
//     For the "no overlap" case, either return std::optional<Info> or make
//     sure you never recurse into a non-overlapping child.
//
//  5. main(): the example, plus a randomised test against an O(n) Kadane
//     on the same sub-range.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

// Write your code below.
