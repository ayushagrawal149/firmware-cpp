/*
 * =============================================================================
 *  016_FenwickTree / Problem 06 : Highway Overtake Counter (Inversions)
 *  Source : Motion Planning / Traffic Analysis (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Roadside sensors log the ORDER in which vehicles enter and leave a
 *  highway section (no timestamps). Vehicle X OVERTOOK vehicle Y inside the
 *  section if Y entered before X but X exited before Y.
 *
 *  Implement OvertakeCounter(entryOrder, exitOrder) (vehicle ids as strings):
 *    totalOvertakes()        number of (X, Y) overtaking pairs
 *    overtakesBy(id)         how many vehicles `id` overtook
 *    timesOvertaken(id)      how many vehicles overtook `id`
 *  Throw std::invalid_argument if the two orders are not permutations of the
 *  same set of ids.
 *
 *  EXAMPLE
 *    entry = [A, B, C, D, E]
 *    exit  = [B, A, E, C, D]
 *    totalOvertakes() = 3          (B passed A, E passed C, E passed D)
 *    overtakesBy(E) = 2    overtakesBy(B) = 1    overtakesBy(A) = 0
 *    timesOvertaken(C) = 1 timesOvertaken(A) = 1
 *
 *  CONSTRAINTS
 *    up to 10^6 vehicles
 *
 *  TARGET : O(n log n) - the O(n^2) pair check is far too slow
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. Replace every id by its ENTRY position e (0 .. n-1). Reading the exit
//     order gives a permutation of entry positions; an overtake is exactly an
//     INVERSION of that permutation. For the example: [1, 0, 4, 2, 3].
//
//  2. Scan the exit order left to right with a Fenwick tree over entry
//     positions. For the vehicle at exit index j with entry position e:
//       q = number of ALREADY EXITED vehicles with entry position < e
//           (one prefix-sum query)
//       overtakesBy  = e - q    (entered before it, but still inside)
//       timesOvertaken = j - q  (exited before it, but entered after it)
//     then add 1 at position e.
//     Check both formulas on the example by hand before coding.
//
//  3. class OvertakeCounter
//       public:
//         OvertakeCounter(const std::vector<std::string>& entry,
//                         const std::vector<std::string>& exit);
//         long long totalOvertakes() const;
//         long long overtakesBy(const std::string& id) const;
//         long long timesOvertaken(const std::string& id) const;
//       private:
//         std::unordered_map<std::string, std::size_t> idx_;
//         std::vector<long long> by_, overtaken_;
//         long long total_ = 0;
//     Compute everything once in the constructor; queries are O(1).
//
//  4. total = sum of overtakesBy over all vehicles (= sum of timesOvertaken).
//     Assert that in your tests - a cheap consistency check.
// ----------------------------------------------------------------------------

#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
