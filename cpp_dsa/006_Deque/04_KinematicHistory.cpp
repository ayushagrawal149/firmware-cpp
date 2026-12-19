/*
 * =============================================================================
 *  006_Deque / Problem 04 : Kinematic History (Velocity / Accel / Jerk)
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A servo drive logs (timestamp, position) for one axis. Sample timing is
 *  NOT perfectly uniform (interrupt jitter). The supervisor needs the latest
 *  velocity, acceleration and jerk estimated from the recent history.
 *
 *  Keep a bounded history in a deque:
 *    - at most `capacity` samples (drop the oldest from the front)
 *    - samples older than `maxAgeSec` relative to the newest are also dropped
 *    - push() throws std::invalid_argument if the timestamp does not increase
 *
 *  Estimate derivatives with finite differences on NON-uniform time:
 *    velocity between samples k-1 and k is placed at the midpoint time:
 *        v = (p_k - p_{k-1}) / (t_k - t_{k-1}),  at  (t_k + t_{k-1}) / 2
 *    acceleration from the two newest velocities, at the midpoint of their times
 *    jerk         from the two newest accelerations, the same way
 *  latestVelocity / latestAcceleration / latestJerk return std::nullopt when
 *  there are not enough samples (need 2 / 3 / 4).
 *
 *  Also: averageVelocity(windowSec) = (p_newest - p_oldest_in_window) /
 *        (t_newest - t_oldest_in_window), using the oldest sample whose time
 *        is >= t_newest - windowSec (nullopt if that is the newest itself).
 *
 *  EXAMPLE  position = t^3, samples at t = 0, 1, 2, 3  -> p = 0, 1, 8, 27
 *    velocities  : 1 @0.5,  7 @1.5,  19 @2.5     latestVelocity     = 19
 *    accelerations: 6 @1.0, 12 @2.0              latestAcceleration = 12
 *    jerk         : 6                            latestJerk         = 6
 *    averageVelocity(2.0) = (27 - 1) / (3 - 1) = 13
 *
 *  TARGET : O(1) amortised push, O(1) derivative queries, O(log n) or O(n)
 *           averageVelocity (explain which you chose)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Sample { double t; double pos; };
//
//  2. class KinematicHistory
//       public:
//         KinematicHistory(std::size_t capacity, double maxAgeSec);
//         void push(double t, double pos);
//         std::optional<double> latestVelocity() const;
//         std::optional<double> latestAcceleration() const;
//         std::optional<double> latestJerk() const;
//         std::optional<double> averageVelocity(double windowSec) const;
//         std::size_t size() const;
//       private:
//         std::deque<Sample> samples_;
//         std::size_t capacity_;
//         double maxAge_;
//         struct Deriv { double t; double value; };
//         static Deriv derivative(const Deriv& older, const Deriv& newer);
//
//  3. Write ONE helper `derivative(a, b)` returning
//       { (a.t + b.t) / 2, (b.value - a.value) / (b.t - a.t) }.
//     Positions become Deriv{t, pos}; apply the helper three times on the
//     last 4 samples to get v, a and jerk. No duplicated formulas.
//
//  4. std::deque gives random access: samples_[samples_.size() - 1] etc.
//     That is why a deque (not std::queue) is the right container here.
//
//  5. averageVelocity: timestamps are sorted, so std::lower_bound over the
//     deque with a comparator on .t finds the window start in O(log n).
//
//  6. main(): the t^3 example, a constant-velocity stream (acceleration ~0),
//     jittered timestamps on p = 5t (velocity exactly 5), capacity eviction
//     and max-age eviction.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <deque>
#include <iostream>
#include <optional>
#include <stdexcept>

// Write your code below.
