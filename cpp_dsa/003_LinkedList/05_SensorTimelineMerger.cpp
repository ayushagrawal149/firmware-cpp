/*
 * =============================================================================
 *  003_LinkedList / Problem 05 : Sensor Timeline Merger
 *  Source : Motion Control / State Estimation (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A state estimator receives two time-sorted streams, IMU samples and wheel
 *  encoder samples, each stored as a singly linked list of nodes allocated
 *  by the driver. The filter needs ONE chronologically sorted timeline.
 *
 *  1. merge(a, b): merge two sorted lists by RE-LINKING the existing nodes
 *     (no new allocations, no copying of samples). The merge must be stable:
 *     on equal timestamps, nodes from `a` come first.
 *  2. dedupe(list, eps): IMUs sometimes report the same sample twice. Remove
 *     any node whose sensor id equals the PREVIOUS node's sensor id and
 *     whose timestamp is within eps of it. Keep the first.
 *  3. mergeK(lists): merge K sorted lists in O(N log K) using divide and
 *     conquer (pairwise merging), not by merging one list at a time.
 *
 *  EXAMPLE
 *    IMU t = [0, 10, 20, 30]     ENC t = [5, 10, 25]
 *    merge(IMU, ENC) -> I0 E5 I10 E10 I20 E25 I30
 *
 *    IMU t = [0, 0.0005, 10], eps = 0.001
 *    dedupe -> [0, 10]
 *
 *  CONSTRAINTS
 *    up to 10^6 samples per list, up to 64 lists
 *
 *  TARGET : merge O(n + m), O(1) extra; mergeK O(N log K)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. enum class SensorId { Imu, Encoder, Gps };
//     struct Sample { double t; SensorId sensor; double value; };
//
//  2. class SampleList - a move-only owner of a singly linked list
//       private:
//         struct Node { Sample s; Node* next = nullptr; };
//         Node* head_ = nullptr;
//         Node* tail_ = nullptr;
//         std::size_t size_ = 0;
//       public:
//         void append(const Sample& s);
//         std::vector<Sample> toVector() const;
//         std::size_t size() const;
//         ~SampleList();                                  // frees nodes
//         SampleList(SampleList&& other) noexcept;        // steal pointers,
//         SampleList& operator=(SampleList&& other) noexcept;  // null out other
//         SampleList(const SampleList&) = delete;
//       friend class TimelineMerger;   // so it can relink nodes
//
//  3. class TimelineMerger with static functions:
//       static SampleList merge(SampleList a, SampleList b);
//       static void dedupe(SampleList& list, double eps);
//       static SampleList mergeK(std::vector<SampleList> lists);
//
//  4. merge(): use a local dummy Node as the head of the result and a `tail`
//     pointer that you append to. That removes all "is the result empty?"
//     special cases. Use <= when comparing so ties take from `a` (stability).
//     Don't forget to set the result's tail_ and size_, and to null out the
//     heads of a and b so their destructors don't free the moved nodes.
//
//  5. mergeK(): repeatedly merge lists[i] with lists[i + step] for
//     step = 1, 2, 4, ... until one list remains.
//
//  6. main(): test the examples, merging with an empty list, and mergeK on
//     three lists; check stability by giving equal timestamps different values.
// ----------------------------------------------------------------------------

#include <iostream>
#include <vector>

// Write your code below.
