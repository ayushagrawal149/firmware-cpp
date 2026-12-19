/*
 * =============================================================================
 *  005_Queue / Problem 05 : Per-Axis Motion Command Rate Limiter
 *  Source : Motion Control / Safety (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A buggy teleoperation client can flood a robot with motion commands.
 *  The motion gateway enforces two sliding-window limits:
 *    - per axis : at most N accepted commands in any window of T ms
 *    - global   : at most G accepted commands (all axes) in the same window
 *  The window ending at time t is (t - T, t]: a command exactly T ms old has
 *  already expired.
 *
 *  allow(axis, tMs) returns true and RECORDS the command only if both
 *  limits still have room; a rejected command is not recorded and does not
 *  count against anything. Timestamps are non-decreasing.
 *
 *  Also provide inWindow(axis, tMs) - accepted commands for that axis in the
 *  window ending at tMs - and rejectedCount(axis).
 *
 *  EXAMPLE  (N = 3, G = 5, T = 1000)
 *    allow(0,    0) true      allow(0,  100) true      allow(0, 200) true
 *    allow(0,  300) false     (axis 0 already has 3 in (-700, 300])
 *    allow(1,  400) true      allow(1,  500) true      (global = 5 now)
 *    allow(2,  600) false     (global limit reached)
 *    allow(0, 1000) true      (t = 0 expired; window (0,1000] holds 100, 200)
 *    allow(0, 1001) false     (window (1,1001] holds 100, 200, 1000)
 *
 *  CONSTRAINTS
 *    up to 32 axes, up to 10^6 calls, T up to 60 000 ms
 *
 *  TARGET : amortised O(1) per call; memory O(N per axis + G)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class SlidingWindowCounter    (reusable building block)
//       private:
//         std::queue<std::uint64_t> stamps_;
//         std::uint64_t windowMs_;
//         std::size_t limit_;
//         void evict(std::uint64_t now);   // pop while front <= now - windowMs_
//       public:
//         SlidingWindowCounter(std::size_t limit, std::uint64_t windowMs);
//         bool hasRoom(std::uint64_t now);      // evicts, then size < limit
//         void record(std::uint64_t now);
//         std::size_t count(std::uint64_t now);
//
//  2. class MotionRateLimiter
//       private:
//         std::unordered_map<int, SlidingWindowCounter> perAxis_;
//         SlidingWindowCounter global_;
//         std::unordered_map<int, std::size_t> rejected_;
//       public:
//         MotionRateLimiter(std::size_t perAxisLimit, std::size_t globalLimit,
//                           std::uint64_t windowMs);
//         bool allow(int axis, std::uint64_t tMs);
//         std::size_t inWindow(int axis, std::uint64_t tMs);
//         std::size_t rejectedCount(int axis) const;
//
//  3. Check BOTH limits before recording in EITHER, otherwise a command
//     rejected by the global limit would still consume a per-axis slot.
//
//  4. Careful with unsigned arithmetic: when now < windowMs_, "now - windowMs_"
//     wraps around. Compare as  front + windowMs_ <= now  instead.
//
//  5. Why amortised O(1)? Each timestamp is pushed once and popped once.
//
//  6. Follow-up to think about: a token bucket uses O(1) memory per axis.
//     What behaviour do you lose compared to the exact sliding window?
// ----------------------------------------------------------------------------

#include <cstdint>
#include <iostream>
#include <queue>
#include <unordered_map>

// Write your code below.
