/*
 * =============================================================================
 *  001_Array / Problem 09 : Best Regenerative-Braking Segment on a Route
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  An EV's route planner has the road elevation profile h[0..n-1] sampled at
 *  fixed spacing. For every step k -> k+1 let d = h[k+1] - h[k]:
 *      - going down (d < 0) recovers  (-d) * etaRegen  energy units
 *      - going up   (d > 0) costs        d * 1.0       energy units
 *      - flat (d == 0) is free
 *
 *  Design an ElevationAnalyzer class that, given the profile and etaRegen:
 *    1. bestRegenSegment(): the contiguous range of samples [i, j] (i < j)
 *       whose net recovered energy is MAXIMUM. Return i, j and the energy.
 *    2. worstDrainSegment(): the contiguous range [i, j] (i < j) with the
 *       MINIMUM net energy (largest drain). Return i, j and the energy.
 *  Tie-break for both: smallest i, then smallest j.
 *  The profile must have at least 2 samples, otherwise throw.
 *
 *  EXAMPLE  (etaRegen = 0.5)
 *    h            = [100, 90, 96, 80, 85, 70]
 *    step energy  = [+5,  -6,  +8,  -5,  +7.5]
 *    best regen   = samples 2..5   energy = 8 - 5 + 7.5 = 10.5
 *    worst drain  = samples 1..2   energy = -6
 *
 *  CONSTRAINTS
 *    2 <= n <= 10^6, 0 < etaRegen <= 1
 *
 *  TARGET : O(n) time, O(1) extra space (think Kadane's algorithm on steps)
 * =============================================================================
 */
