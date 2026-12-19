/*
 * =============================================================================
 *  015_SegmentTree / Problem 05 : Joint Workspace Envelope (Bottom-Up Segment Tree)
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  For collision checking, a supervisor needs the ENVELOPE (min and max) of
 *  a joint's position over arbitrary windows of recorded samples, while new
 *  measurements overwrite old ones. This time write the NON-RECURSIVE
 *  (bottom-up) segment tree that firmware engineers prefer: an array of 2n
 *  entries, leaves at [n, 2n), parent of i at i / 2, no recursion.
 *
 *  Implement EnvelopeTree over n samples, using HALF-OPEN ranges [l, r):
 *    set(i, value)
 *    envelope(l, r) -> {min, max} of samples l .. r-1; throw if l >= r
 *
 *  EXAMPLE
 *    samples = [0.1, 0.5, -0.2, 0.9, 0.3, -0.7, 0.0]       (n = 7)
 *    envelope(1, 4) = {-0.2, 0.9}
 *    envelope(0, 7) = {-0.7, 0.9}
 *    envelope(6, 7) = { 0.0, 0.0}
 *    set(5, 0.2)
 *    envelope(0, 7) = {-0.2, 0.9}
 *
 *  TARGET : O(log n) per operation, exactly 2n storage, works for ANY n
 *           (not only powers of two)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Envelope { double lo, hi; };
//     Envelope combine(Envelope a, Envelope b) { return {min, max}; }
//     Identity element: {+inf, -inf}.
//
//  2. class EnvelopeTree
//       public:
//         explicit EnvelopeTree(const std::vector<double>& samples);
//         void set(std::size_t i, double value);
//         Envelope envelope(std::size_t l, std::size_t r) const;   // [l, r)
//       private:
//         std::size_t n_;
//         std::vector<Envelope> t_;   // size 2n
//
//  3. Build: leaves t_[n + i] = {x, x}; then for i = n-1 down to 1:
//       t_[i] = combine(t_[2i], t_[2i+1]).
//
//  4. Update: i += n; set the leaf; then while i > 1: i /= 2, recompute t_[i].
//
//  5. Query [l, r): l += n, r += n; resL = resR = identity;
//       while l < r:
//         if l is odd: resL = combine(resL, t_[l++])
//         if r is odd: resR = combine(t_[--r], resR)
//         l /= 2; r /= 2
//       return combine(resL, resR)
//     For min/max the order of combining does not matter, but keep resL /
//     resR separate anyway - it is required for non-commutative operations
//     (e.g. matrix products, string concatenation). Remember that.
//
//  6. Draw the array for n = 7 on paper and convince yourself the non-power-
//     of-two case works even though some internal nodes cover "wrapped"
//     ranges.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

// Write your code below.
