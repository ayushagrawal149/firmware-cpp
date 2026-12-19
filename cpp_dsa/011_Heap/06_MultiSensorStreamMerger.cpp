/*
 * =============================================================================
 *  011_Heap / Problem 06 : Multi-Sensor Stream Merger (K-Way Merge)
 *  Source : Motion Planning / State Estimation (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A state estimator replays K sensor logs (IMU, GPS, wheel odometry,
 *  lidar...). Each log is already sorted by timestamp, but the estimator
 *  needs ONE stream in global time order. Logs can be huge (read lazily),
 *  so the merger may only hold ONE pending sample per stream at a time.
 *
 *  Implement:
 *    SensorStream         a sorted source of samples with hasNext() / next()
 *                         (back it with a vector for tests)
 *    StreamMerger         takes K streams; hasNext() / next() yields samples
 *                         in increasing timestamp; on equal timestamps the
 *                         stream with the SMALLER stream id comes first
 *
 *  EXAMPLE
 *    stream 0 IMU   : t = 0, 5, 10
 *    stream 1 GPS   : t = 3, 13
 *    stream 2 WHEEL : t = 5, 6
 *    merged: (0,IMU) (3,GPS) (5,IMU) (5,WHEEL) (6,WHEEL) (10,IMU) (13,GPS)
 *
 *  Also detect a corrupted log: if a stream yields a timestamp smaller than
 *  its own previous one, throw std::runtime_error naming the stream.
 *
 *  TARGET : O(log K) per merged sample, O(K) memory
 *           (merging K sorted lists: LeetCode 23)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Sample { double t; int streamId; double value; };
//
//  2. An interface so the merger does not care where data comes from:
//       class ISensorStream {
//       public:
//         virtual ~ISensorStream() = default;
//         virtual bool hasNext() const = 0;
//         virtual Sample next() = 0;
//         virtual int id() const = 0;
//         virtual std::string name() const = 0;
//       };
//       class VectorStream : public ISensorStream { ... };   // for tests
//
//  3. class StreamMerger
//       public:
//         explicit StreamMerger(std::vector<std::unique_ptr<ISensorStream>> streams);
//         bool hasNext() const;
//         Sample next();
//       private:
//         struct HeapItem { Sample s; std::size_t streamIndex; };
//         struct Later { bool operator()(const HeapItem&, const HeapItem&) const; };
//         std::priority_queue<HeapItem, std::vector<HeapItem>, Later> heap_;
//         std::vector<std::unique_ptr<ISensorStream>> streams_;
//         std::vector<double> lastT_;          // for the corruption check
//
//  4. Constructor: push the FIRST sample of every non-empty stream.
//     next(): pop the earliest, then push the next sample of the SAME stream
//     (that is what keeps memory at O(K)).
//
//  5. Later(a, b) returns true when a should come out AFTER b:
//       a.s.t > b.s.t, or equal t and a.s.streamId > b.s.streamId.
//
//  6. main(): the example, an empty stream among others, a single stream,
//     and the corruption check.
// ----------------------------------------------------------------------------

#include <iostream>
#include <memory>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

// Write your code below.
