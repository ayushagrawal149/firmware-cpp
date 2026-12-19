/*
 * =============================================================================
 *  013_Trie / Problem 06 : CAN ID Filter Table (Binary Trie, Longest Prefix Match)
 *  Source : Motion Control firmware (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A vehicle gateway routes 11-bit CAN frames to software handlers using
 *  PREFIX filters, written id/len: the frame matches if its top `len` bits
 *  equal the top `len` bits of `id`. When several filters match, the MOST
 *  SPECIFIC one (longest prefix) wins - exactly how IP routers work.
 *
 *  Implement CanFilterTable:
 *    addFilter(id, len, handlerName)   0 <= len <= 11; replaces an identical
 *                                      (id, len) filter; bits of id beyond
 *                                      len are ignored
 *    removeFilter(id, len) -> bool
 *    route(frameId) -> handler name of the longest matching prefix, or
 *                      nullopt if nothing matches
 *
 *  EXAMPLE
 *    0x000/0  -> "default"            (matches everything)
 *    0x400/1  -> "high"               (top bit 1)
 *    0x200/7  -> "motors"             (0x200 .. 0x20F)
 *    0x200/11 -> "motor0_special"     (exactly 0x200)
 *
 *    route(0x203) = motors            route(0x200) = motor0_special
 *    route(0x7FF) = high              route(0x100) = default
 *    removeFilter(0x000, 0); route(0x100) = nullopt
 *
 *  TARGET : O(11) per operation - independent of the number of filters
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. A BINARY trie: every node has two children (bit 0 / bit 1).
//       struct Node {
//         std::array<std::unique_ptr<Node>, 2> child;
//         std::optional<std::string> handler;     // a filter ends here
//       };
//
//  2. class CanFilterTable
//       public:
//         static constexpr int kIdBits = 11;
//         void addFilter(std::uint16_t id, int len, std::string handler);
//         bool removeFilter(std::uint16_t id, int len);
//         std::optional<std::string> route(std::uint16_t frameId) const;
//       private:
//         static int bitAt(std::uint16_t id, int i);  // i = 0 is the MOST significant
//         std::unique_ptr<Node> root_;
//
//  3. bitAt(id, i) = (id >> (kIdBits - 1 - i)) & 1. Test it first on its own:
//     for 0x400 (100 0000 0000) bitAt(0) = 1, bitAt(1) = 0.
//
//  4. route(): walk the frame's bits from the root; at every node that has a
//     handler, remember it (it is the longest match so far); stop when the
//     next child is missing. A filter of length 0 lives on the ROOT.
//
//  5. removeFilter(): clear the handler and prune nodes that have neither a
//     handler nor children (recursive helper returning "delete me").
//
//  6. Validate inputs: len outside 0..11 or id >= 0x800 -> throw.
//
//  7. main(): the example, plus a property test: for 1000 random frames
//     compare route() with a brute-force scan over a std::vector of filters.
// ----------------------------------------------------------------------------

#include <array>
#include <cstdint>
#include <iostream>
#include <memory>
#include <optional>
#include <string>

// Write your code below.
