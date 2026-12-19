/*
 * =============================================================================
 *  016_FenwickTree / Problem 05 : Route Energy Budget (Range Update, Range Query)
 *  Source : Motion Planning / Energy (Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  An EV route planner keeps the predicted energy (Wh) of every route
 *  segment. Weather and traffic updates change the prediction of whole
 *  STRETCHES at once ("headwind on segments 1..3: +2 Wh each"), and the
 *  battery manager asks for the total energy of ANY stretch.
 *
 *  Implement EnergyBudget(initialEnergies):
 *    rangeAdd(l, r, delta)     every segment l..r changes by delta
 *    rangeSum(l, r)            total energy of segments l..r
 *    pointValue(i)
 *
 *  EXAMPLE
 *    initial = [5, 3, 8, 6, 2, 7]          rangeSum(0, 5) = 31
 *    rangeAdd(1, 3, +2)   -> [5, 5, 10, 8, 2, 7]
 *    rangeSum(0, 5) = 37   rangeSum(2, 4) = 20
 *    rangeAdd(0, 5, -1)   -> [4, 4, 9, 7, 1, 6]
 *    rangeSum(1, 2) = 13   pointValue(5) = 6
 *
 *  TARGET : O(log n) for every operation using TWO Fenwick trees
 *           (a segment tree with lazy propagation also works - this is the
 *            lighter, cache-friendlier alternative)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. With the difference array d[] (see problem 04), the prefix sum of the
//     ORIGINAL values is
//         S(i) = sum_{k=1..i} sum_{j=1..k} d[j]
//              = (i + 1) * sum_{j=1..i} d[j]  -  sum_{j=1..i} j * d[j]
//     (1-based). Derive this yourself on paper - it is the whole trick.
//
//  2. So keep two Fenwick trees:
//         B1 over d[j]          B2 over j * d[j]
//     rangeAdd(l, r, x) (1-based):
//         B1.add(l, x);      B1.add(r + 1, -x);
//         B2.add(l, x * l);  B2.add(r + 1, -x * (r + 1));
//     S(i) = (i + 1) * B1.prefix(i) - B2.prefix(i)
//     rangeSum(l, r) = S(r) - S(l - 1)
//
//  3. Initial values: treat each as rangeAdd(i, i, value) - O(n log n), fine.
//
//  4. class Fenwick { ... };   class EnergyBudget { Fenwick b1_, b2_; ... };
//     Use long long everywhere: products like x * l overflow int quickly.
//
//  5. main(): the example and a randomised test against a plain vector.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <vector>

// Write your code below.
