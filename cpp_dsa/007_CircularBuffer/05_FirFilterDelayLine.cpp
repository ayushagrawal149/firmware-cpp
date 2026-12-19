/*
 * =============================================================================
 *  007_CircularBuffer / Problem 05 : FIR Filter with a Circular Delay Line
 *  Source : Motion Control / Signal Processing (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Motor phase-current measurements are noisy. A finite impulse response
 *  (FIR) filter smooths them:
 *        y[n] = b[0]*x[n] + b[1]*x[n-1] + ... + b[M-1]*x[n-M+1]
 *  Samples before the first input are treated as 0.
 *
 *  The last M inputs live in a DELAY LINE. Shifting an array of M samples on
 *  every input costs O(M) memory moves; a circular buffer avoids the shift.
 *
 *  Implement FirFilter:
 *    constructor(coefficients)       throws if empty
 *    double process(double x)        push x, return y
 *    void reset()                    zero the delay line
 *    double groupDelaySamples()      (M-1)/2 for symmetric coefficients;
 *                                    throw std::logic_error if not symmetric
 *    std::vector<double> processBlock(const std::vector<double>& xs)
 *
 *  EXAMPLES
 *    moving average b = [0.25, 0.25, 0.25, 0.25]
 *      input  0, 0, 4, 4, 4, 4     -> output 0, 0, 1, 2, 3, 4
 *      groupDelaySamples() = 1.5
 *    differentiator b = [1, -1]
 *      input  1, 4, 9, 16          -> output 1, 3, 5, 7
 *      groupDelaySamples()         -> throws (antisymmetric, not symmetric)
 *
 *  TARGET : O(M) per sample with NO data movement and NO modulo inside the
 *           inner multiply-accumulate loop (see hint 3)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class FirFilter
//       private:
//         std::vector<double> coeffs_;
//         std::vector<double> delay_;    // see hint 3 for its size
//         std::size_t pos_ = 0;          // where the NEWEST sample goes
//       public:
//         explicit FirFilter(std::vector<double> coeffs);
//         double process(double x);
//         std::vector<double> processBlock(const std::vector<double>& xs);
//         void reset();
//         double groupDelaySamples() const;
//
//  2. Straightforward version first: delay_ has M slots, write x at pos_,
//     then y = sum over k of coeffs_[k] * delay_[(pos_ + M - k) % M].
//     Get the tests passing with that.
//
//  3. Then the classic DSP trick: make delay_ 2*M long and write every
//     sample TWICE, at pos_ and pos_ + M. Now the last M samples are always
//     CONTIGUOUS in memory starting at index pos_ (newest at the end or start
//     depending on your direction), so the inner loop is a plain dot product
//     with no modulo. Decide the direction of pos_ carefully.
//
//  4. Keep both versions behind a common interface (abstract class
//     IFilter { virtual double process(double) = 0; ... }) and run the same
//     tests on both.
//
//  5. Symmetry check for groupDelay: coeffs_[k] == coeffs_[M-1-k] within 1e-12.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <vector>

// Write your code below.
