/*
 * =============================================================================
 *  007_CircularBuffer / Problem 06 : Rolling Statistics Motor-Stall Detector
 *  Source : Motion Control / Diagnostics (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motor is STALLED when it draws high, steady current while the shaft
 *  does not move. Over a window of the last N samples:
 *      stall = mean(current) > iStall
 *              AND stddev(current) < iFlat        (steady, not a transient)
 *              AND |mean(speed)| < speedEps
 *  The window must be full before a stall can be reported.
 *
 *  Part A - RollingStats(N): push(x), mean(), variance() (POPULATION
 *  variance, divide by count), stddev(), full(), count(). Every push must be
 *  O(1): keep the values in a circular buffer and update running statistics
 *  as the oldest value leaves and the new one enters.
 *
 *  Part B - StallDetector built from two RollingStats (current and speed).
 *
 *  EXAMPLE (N = 4)
 *    push 1, 2, 3, 4  -> mean 2.5, variance 1.25
 *    push 5           -> window 2,3,4,5 -> mean 3.5, variance 1.25
 *
 *  NUMERICAL TRAP (test this!)
 *    The textbook shortcut  var = E[x^2] - E[x]^2  with running sums fails
 *    badly for values like 1e9 + {1, 2, 3, 4}: catastrophic cancellation
 *    gives a wrong (even negative) variance. Use the sliding Welford update:
 *      replacing xOld by xNew in a full window of N values:
 *        newMean = oldMean + (xNew - xOld) / N
 *        M2     += (xNew - xOld) * (xNew - newMean + xOld - oldMean)
 *        variance = M2 / N
 *
 *  TARGET : O(1) per sample, O(N) memory
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class RollingStats
//       public:
//         explicit RollingStats(std::size_t window);
//         void push(double x);
//         double mean() const;
//         double variance() const;
//         double stddev() const;
//         bool full() const;
//         std::size_t count() const;
//       private:
//         std::vector<double> ring_;
//         std::size_t head_ = 0, count_ = 0;
//         double mean_ = 0.0, m2_ = 0.0;
//
//  2. While the window is still filling, use the ordinary (growing) Welford
//     update:
//         ++count; delta = x - mean; mean += delta / count;
//         m2 += delta * (x - mean);
//     Once full, use the sliding update from the description.
//
//  3. Clamp m2_ at 0 before taking sqrt - rounding can make it -1e-18.
//
//  4. struct StallConfig { double iStall, iFlat, speedEps; std::size_t window; };
//     class StallDetector
//       public:
//         explicit StallDetector(StallConfig cfg);
//         bool update(double current, double speed);   // returns stall state
//       private:
//         StallConfig cfg_;
//         RollingStats current_, speed_;
//
//  5. main(): the example; the 1e9 + {1,2,3,4} case (variance must be 1.25);
//     a stall scenario (current 8 A +- 0.05, speed 0) vs a normal acceleration
//     (current 8 A, speed ramping up) vs a current spike (high stddev).
// ----------------------------------------------------------------------------

#include <cmath>
#include <iostream>
#include <vector>

// Write your code below.
