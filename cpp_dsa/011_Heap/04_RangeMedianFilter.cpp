/*
 * =============================================================================
 *  011_Heap / Problem 04 : Lidar Range Median Filter (Two Heaps)
 *  Source : Motion Planning / Perception (Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A single-beam lidar used for obstacle stopping produces occasional wild
 *  outliers (dust, reflections). A MEDIAN filter rejects them far better than
 *  a mean.
 *
 *  Part A - StreamingMedian (LeetCode 295)
 *    add(x)      O(log n)
 *    median()    O(1); the mean of the two middle values when the count is
 *                even; throw std::logic_error when empty
 *
 *  Part B - SlidingMedian(window W) (LeetCode 480 idea)
 *    push(x)     add x; once more than W values were pushed, the oldest one
 *                leaves the window
 *    median()    median of the values currently in the window
 *
 *  EXAMPLES
 *    Part A: add 5, 15, 1, 3  -> medians after each add: 5, 10, 5, 4
 *    Part B: W = 3, push 1, 3, -1, -3, 5, 3, 6, 7
 *            medians once the window is full: 1, -1, -1, 3, 5, 6
 *
 *  TARGET : Part A O(log n) per add. Part B O(log W) amortised per push.
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. Two heaps:
//       lo_ : max-heap with the smaller half   (std::priority_queue<double>)
//       hi_ : min-heap with the larger half    (std::priority_queue<double,
//                                               std::vector<double>, std::greater<double>>)
//     Invariant: every value in lo_ <= every value in hi_, and
//                lo_.size() == hi_.size() or lo_.size() == hi_.size() + 1.
//     Then the median is lo_.top() or the mean of both tops.
//
//  2. add(x): push into lo_ if x <= lo_.top() (or lo_ empty), else into hi_;
//     then rebalance by moving one top across if a size rule is broken.
//
//  3. Part B - heaps cannot erase an arbitrary element. Use LAZY DELETION:
//       std::unordered_map<double, int> delayed_;   // value -> pending removals
//     To remove x: delayed_[x]++, adjust the logical sizes of the heap x
//     belongs to (compare with lo_.top()), rebalance, then PRUNE the tops of
//     both heaps (pop while the top is in delayed_). Keep logical sizes in
//     separate counters - the physical heap sizes include dead entries.
//
//  4. Class layout:
//       class StreamingMedian { ... };
//       class SlidingMedian {
//       public:
//         explicit SlidingMedian(std::size_t window);
//         void push(double x);
//         double median() const;
//         bool full() const;
//       private:
//         std::deque<double> window_;    // to know which value leaves
//         ... heaps, delayed_, loSize_, hiSize_ ...
//         void prune(...);  void rebalance();
//
//  5. main(): both examples; a stream with a single outlier 1000 among
//     values ~5 (the median stays ~5); W = 1 (median == last value).
// ----------------------------------------------------------------------------

#include <deque>
#include <functional>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <vector>

// Write your code below.
