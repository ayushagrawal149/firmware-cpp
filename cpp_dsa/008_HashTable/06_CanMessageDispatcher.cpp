/*
 * =============================================================================
 *  008_HashTable / Problem 06 : CAN Message Dispatcher
 *  Source : Motion Control firmware (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A vehicle's motion ECU receives thousands of CAN frames per second and
 *  must route each one to the right handler in O(1):
 *
 *    exact IDs                 0x100  battery status    -> BatteryHandler
 *                              0x080  heartbeat         -> HeartbeatHandler
 *    ID RANGES                 0x200..0x20F  motor 0..15 status
 *                                            -> one MotorStatusHandler that
 *                                               gets nodeId = id - 0x200
 *    anything else             counted per ID as UNKNOWN, never dropped silently
 *
 *  Frame layouts (little-endian):
 *    battery 0x100 : bytes 0-1 voltage in 0.01 V, byte 2 state of charge %
 *    motor 0x2NN   : bytes 0-1 speed int16 RPM,  bytes 2-3 current in 0.01 A
 *    heartbeat     : byte 0 sender node id; the handler records the time each
 *                    node was last seen and reports nodes silent > timeout
 *
 *  Implement:
 *    registerHandler(id, handler)             throw if id already taken
 *    registerRange(first, last, handler)      throw if it overlaps anything
 *    dispatch(frame) -> bool                  false if the frame was unknown
 *    unknownCount(id), totalDispatched()
 *
 *  EXAMPLE
 *    0x203 [E8 03 F4 01] -> motor 3: 1000 RPM, 5.00 A
 *    0x100 [D0 07 55]    -> battery: 20.00 V, 85 %
 *    0x7FF [..]          -> unknown, unknownCount(0x7FF) == 1
 *
 *  TARGET : O(1) average for exact IDs; ranges O(number of ranges) (small)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct CanFrame { std::uint32_t id; std::uint8_t len; std::uint8_t data[8];
//                       std::uint64_t timestampUs; };
//
//  2. Abstract handler:
//       class ICanHandler {
//       public:
//         virtual ~ICanHandler() = default;
//         virtual void handle(const CanFrame& f) = 0;
//         virtual std::string name() const = 0;
//       };
//     Concrete: BatteryHandler, MotorStatusHandler, HeartbeatHandler.
//     Each stores its decoded state so tests can inspect it.
//
//  3. class CanDispatcher
//       private:
//         std::unordered_map<std::uint32_t, std::shared_ptr<ICanHandler>> exact_;
//         struct Range { std::uint32_t first, last; std::shared_ptr<ICanHandler> h; };
//         std::vector<Range> ranges_;
//         std::unordered_map<std::uint32_t, std::size_t> unknown_;
//         std::size_t dispatched_ = 0;
//
//     shared_ptr because the same handler object may serve several IDs; the
//     test keeps its own shared_ptr to inspect decoded values.
//
//  4. Little-endian decoding helpers as free functions:
//       std::uint16_t readU16(const std::uint8_t* p);   // p[0] | p[1] << 8
//       std::int16_t  readI16(const std::uint8_t* p);
//     Reject frames whose len is too short for the layout.
//
//  5. Overlap check for registerRange: [a, b] and [c, d] overlap iff
//     a <= d && c <= b. Also check that no EXACT id lies inside the range.
//
//  6. Perf question: with 16 ranges, is it better to pre-expand every range
//     into exact_ entries at registration time? What does it cost?
// ----------------------------------------------------------------------------

#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
