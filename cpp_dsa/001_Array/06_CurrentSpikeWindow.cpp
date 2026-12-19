/*
 * =============================================================================
 *  001_Array / Problem 06 : Longest Healthy Motor-Current Window
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motor's phase current is sampled into an array. A sample is a SPIKE when
 *  it is strictly greater than iMax. Commutation noise makes isolated spikes
 *  normal, so a contiguous window is considered HEALTHY when it contains at
 *  most K spikes.
 *
 *  To train a thermal model you need the longest healthy window. Return its
 *  start index and length. On ties return the window with the smallest start.
 *  If the array is empty return {start = 0, length = 0}.
 *
 *  EXAMPLE
 *    currents = [3, 9, 4, 10, 2, 2, 11, 3], iMax = 8, K = 1
 *    spikes at indices 1, 3, 6
 *    longest healthy windows: [2..5] and [4..7], both length 4
 *    answer -> start = 2, length = 4
 *
 *  FOLLOW-UP (think, then implement if you have time)
 *    Samples arrive one by one from an ADC interrupt. Can you keep the answer
 *    updated in O(1) amortised per new sample?
 *
 *  CONSTRAINTS
 *    0 <= n <= 10^6, 0 <= K <= n
 *
 *  TARGET : O(n) time, O(1) extra space
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct WindowResult { std::size_t start; std::size_t length; };
//
//  2. class CurrentWindowAnalyzer
//       private:
//         double iMax_;
//         std::size_t maxSpikes_;
//         bool isSpike(double sample) const;
//       public:
//         CurrentWindowAnalyzer(double iMax, std::size_t maxSpikes);
//         WindowResult longestHealthyWindow(const std::vector<double>& currents) const;
//
//  3. Classic variable-size sliding window with two indices `left` and `right`:
//       - move `right` forward, count spikes that enter the window
//       - while spikes > K, move `left` forward and un-count spikes that leave
//       - after the shrink loop, the window [left..right] is healthy
//
//  4. Update the best answer only on a STRICTLY longer window, which gives you
//     the "smallest start on ties" rule for free.
//
//  5. Follow-up: turn left/right/spikeCount/best into member state of a second
//     class StreamingCurrentMonitor with a push(double sample) method.
//
//  6. main(): test the example, K = 0, K >= number of spikes (whole array),
//     an array of only spikes, and an empty array.
// ----------------------------------------------------------------------------

#include <iostream>
#include <vector>

// Write your code below.
