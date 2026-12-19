/*
 * =============================================================================
 *  006_Deque / Problem 06 : Speed Planner for a Long Vehicle
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  An autonomous truck with a trailer drives along a route split into equal
 *  road segments 0 .. n-1. Each segment has a speed limit. The truck is L
 *  segments long: while its FRONT is on segment i, its body covers segments
 *  max(0, i-L+1) .. i, and the WHOLE body must respect every limit it covers.
 *
 *  Step 1 - body limit:
 *      bodyLimit[i] = min(limit[max(0, i-L+1) .. i])
 *  Step 2 - acceleration limit (simplified model): speed may change by at
 *      most dv between consecutive segments, the truck enters segment 0 from
 *      speed 0, and must be able to reach speed 0 right after segment n-1.
 *      Forward pass : v[i] = min(bodyLimit[i], v[i-1] + dv), with v[-1] = 0
 *      Backward pass: v[i] = min(v[i],         v[i+1] + dv), with v[n] = 0
 *
 *  Return the final speed profile v[0..n-1].
 *
 *  EXAMPLE  (L = 3, dv = 10)
 *    limit     = [30, 30, 10, 30, 30, 30, 20, 30]
 *    bodyLimit = [30, 30, 10, 10, 10, 30, 20, 20]
 *    forward   = [10, 20, 10, 10, 10, 20, 20, 20]
 *    final     = [10, 20, 10, 10, 10, 20, 20, 10]
 *
 *  CONSTRAINTS
 *    1 <= n <= 10^6, 1 <= L <= n
 *
 *  TARGET : O(n) total. Computing each bodyLimit by scanning L segments is
 *           O(n * L) - use a sliding-window MINIMUM with a deque instead.
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class SlidingWindowMin   (reusable, generic over the window size)
//       public:
//         explicit SlidingWindowMin(std::size_t window);
//         void push(double value);     // index is implicit (push count)
//         double min() const;
//       private:
//         std::deque<std::pair<std::size_t, double>> q_;   // values increasing
//         std::size_t window_, next_ = 0;
//
//  2. class LongVehicleSpeedPlanner
//       public:
//         LongVehicleSpeedPlanner(std::size_t vehicleLengthSegments, double dv);
//         std::vector<double> bodyLimits(const std::vector<double>& limits) const;
//         std::vector<double> plan(const std::vector<double>& limits) const;
//       private:
//         void forwardPass(std::vector<double>& v) const;
//         void backwardPass(std::vector<double>& v) const;
//
//  3. Expose bodyLimits() separately so you can unit-test step 1 on its own.
//
//  4. Convince yourself that running the backward pass after the forward pass
//     cannot break the forward constraint: when the backward pass lowers v[i]
//     to v[i+1] + dv, the forward check v[i+1] <= v[i] + dv still holds.
//     (The same argument works for the real v^2 = v0^2 + 2*a*d model.)
//
//  5. main(): the example, L = 1 (bodyLimit == limit), L = n (one global
//     minimum), and dv large enough that only the limits matter.
// ----------------------------------------------------------------------------

#include <deque>
#include <iostream>
#include <utility>
#include <vector>

// Write your code below.
