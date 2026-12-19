/*
 * =============================================================================
 *  002_String / Problem 05 : Motion-State Log Compressor (Run-Length Encoding)
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motion controller records its state once per 1 ms tick as one character:
 *    I = Idle, A = Accelerating, C = Cruising, D = Decelerating, F = Fault
 *  A minute of logging is 60 000 chars, mostly long runs, so it is stored with
 *  run-length encoding: each run is written as <state><count>, count >= 1
 *  always written (e.g. "I3A4C10D4I2").
 *
 *  Implement a compressed log type that supports:
 *    fromRaw(raw)          : build from the uncompressed string
 *    fromEncoded(encoded)  : build from the RLE string; throw on malformed
 *                            input (unknown state letter, missing count,
 *                            count 0, two adjacent runs of the same state)
 *    encode() / decode()   : convert back
 *    totalTicks()
 *    stateAt(tick)         : state at a tick WITHOUT decompressing
 *    countTransitions(from, to) : how many times the state changed from
 *                            `from` directly to `to`
 *
 *  EXAMPLE
 *    raw     = "IIIAAAACCCCCCCCCCDDDDII"      (23 ticks)
 *    encoded = "I3A4C10D4I2"
 *    stateAt(0) = 'I'   stateAt(3) = 'A'   stateAt(16) = 'C'
 *    stateAt(17) = 'D'  stateAt(22) = 'I'  stateAt(23) -> throw out_of_range
 *    countTransitions('D', 'I') = 1
 *
 *  CONSTRAINTS
 *    up to 10^7 ticks, up to 10^5 runs, counts fit in uint32_t
 *
 *  TARGET : O(log runs) per stateAt, O(n) for encode/decode/build
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Run { char state; std::uint32_t length; };
//
//  2. class RleStateLog
//       public:
//         static RleStateLog fromRaw(const std::string& raw);
//         static RleStateLog fromEncoded(const std::string& encoded);
//         std::string encode() const;
//         std::string decode() const;
//         std::size_t totalTicks() const;
//         char stateAt(std::size_t tick) const;
//         std::size_t countTransitions(char from, char to) const;
//       private:
//         RleStateLog() = default;                 // force use of factories
//         void addRun(char state, std::uint32_t length);
//         static bool isValidState(char c);
//         std::vector<Run> runs_;
//         std::vector<std::size_t> runEnd_;        // exclusive end tick per run
//
//  3. runEnd_ is a prefix sum of run lengths. stateAt(t) is then
//     "first run whose end is > t" -> std::upper_bound on runEnd_.
//
//  4. fromEncoded: read one letter, then a maximal sequence of digits.
//     Accumulate the count in a std::uint64_t and reject values > UINT32_MAX.
//
//  5. Because adjacent runs always differ (enforce that), countTransitions is
//     just a scan over neighbouring runs.
//
//  6. main(): round-trip the example (raw -> encoded -> raw), check every
//     stateAt value above, and test each malformed input case.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Write your code below.
