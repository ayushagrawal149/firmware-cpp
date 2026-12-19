/*
 * =============================================================================
 *  007_CircularBuffer / Problem 04 : Control-Loop "Black Box" Flight Recorder
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  When a servo axis faults, engineers want to see what the control loop was
 *  doing just BEFORE and just AFTER the fault, like an oscilloscope trigger.
 *  The drive records every control cycle into a fixed-size circular buffer
 *  that overwrites the oldest record.
 *
 *  Record = { tick, setpoint, feedback, output }.
 *
 *  Implement FlightRecorder(capacity, postTriggerSamples):
 *    record(r)    store r, overwriting the oldest. Ignored once FROZEN.
 *    trigger()    mark the fault at the most recently stored record. The
 *                 recorder keeps storing exactly postTriggerSamples more
 *                 records, then FREEZES. A second trigger() is ignored.
 *    isFrozen()
 *    dump()       records in chronological order (oldest first)
 *    triggerIndex() position of the trigger record inside dump(),
 *                 or nullopt if it has been overwritten / never triggered
 *    reset()      clear everything and arm again
 *
 *  EXAMPLE  (capacity 5, postTriggerSamples 2)
 *    record ticks 1..7, trigger() (fault at tick 7)
 *    record tick 8, tick 9        -> frozen
 *    record tick 10               -> ignored
 *    dump() ticks = 5 6 7 8 9      triggerIndex() = 2
 *
 *  TARGET : O(1) record, O(capacity) dump, zero allocation after construction
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct LoopRecord { std::uint32_t tick; float setpoint, feedback, output; };
//
//  2. Split the job into two classes:
//       template <typename T> class OverwritingRing
//         public:  explicit OverwritingRing(std::size_t capacity);
//                  void push(const T& v);           // overwrite oldest when full
//                  std::size_t size() const;
//                  const T& at(std::size_t logicalIndex) const;  // 0 = oldest
//                  std::uint64_t totalPushed() const;            // never wraps
//                  void clear();
//         private: std::vector<T> buf_; std::size_t head_ = 0, size_ = 0;
//                  std::uint64_t pushed_ = 0;
//
//       class FlightRecorder - owns an OverwritingRing<LoopRecord> and the
//         trigger state machine:  Armed -> Triggered(remaining) -> Frozen
//         enum class State { Armed, Triggered, Frozen };
//
//  3. Remember the trigger as an ABSOLUTE sequence number
//     (totalPushed() - 1 at trigger time), not a buffer index. Later,
//     logical index = triggerSeq - (totalPushed() - size()); if that is
//     negative, the trigger record was overwritten.
//
//  4. postTriggerSamples == 0 means trigger() freezes immediately.
//     postTriggerSamples >= capacity means the trigger record itself will be
//     overwritten - triggerIndex() must handle that.
//
//  5. main(): the example, trigger before the buffer is full (dump shorter
//     than capacity), postTriggerSamples = 0, and reset().
// ----------------------------------------------------------------------------

#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

// Write your code below.
