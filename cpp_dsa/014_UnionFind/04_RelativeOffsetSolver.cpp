/*
 * =============================================================================
 *  014_UnionFind / Problem 04 : Relative Encoder Offset Solver (Weighted DSU)
 *  Source : Motion Control / Calibration (Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  During calibration of a gantry with many encoders, technicians measure
 *  RELATIVE offsets between pairs of encoders: "A reads 5.0 mm more than B".
 *  Nobody measures every pair. The calibration tool must:
 *    - answer the offset between ANY two encoders that are linked through a
 *      chain of measurements,
 *    - reject a new measurement that CONTRADICTS what is already known
 *      (beyond a tolerance), because one of them is a bad measurement.
 *
 *  Implement OffsetSolver(tolerance):
 *    addMeasurement(a, b, d) -> bool   "a - b = d". Creates unknown encoders.
 *                                      Returns false (and stores nothing) if
 *                                      a - b is already known and differs
 *                                      from d by more than the tolerance.
 *    offset(a, b) -> optional<double>  a - b, or nullopt if unknown/unlinked
 *    groups()                          how many independent groups exist
 *
 *  EXAMPLE  (tolerance 0.01)
 *    add(A, B, 5)     add(B, C, 3)
 *    offset(A, C) = 8      offset(C, A) = -8      offset(A, A) = 0
 *    add(A, C, 8.005) -> true  (consistent within tolerance)
 *    add(A, C, 9)     -> false (contradiction)
 *    offset(A, D)     = nullopt  (D unknown)
 *    add(D, E, 1)     offset(A, E) = nullopt   (different groups)
 *    add(C, D, 2)     offset(A, E) = 8 + 2 + 1 = 11
 *  (Multiplicative version: LeetCode 399, Evaluate Division.)
 *
 *  TARGET : O(alpha(n)) per operation
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. WEIGHTED union-find: besides parent[x], store
//        diff[x] = value(x) - value(parent[x])
//     For a root, diff = 0. Then value(x) - value(root) is the SUM of diff
//     along the path from x to the root.
//
//  2. find(x) with path compression must also fold the weights:
//       if parent[x] != x:
//           root = find(parent[x])          // compresses the parent first
//           diff[x] += diff[parent[x]]      // parent now points at root
//           parent[x] = root
//     (Order matters! Trace it on a 3-node chain by hand.)
//
//  3. unite for "a - b = d": ra = find(a), rb = find(b).
//       If ra == rb: the known value is diff[a] - diff[b]; compare with d.
//       Else attach ra under rb with
//         diff[ra] = d - diff[a] + diff[b]
//       Derive this formula yourself from the definition in hint 1.
//       (Union by size still works: if you attach rb under ra instead, the
//        weight is the negation.)
//
//  4. class WeightedDsu { int add(); int find(int); ... };
//     class OffsetSolver {
//       std::unordered_map<std::string, int> ids_;
//       WeightedDsu dsu_;
//       double tol_;
//       ...
//     };
//
//  5. main(): the example; a long chain of 10^5 measurements (check the
//     accumulated offset and that it runs fast); a contradiction deep inside
//     a chain.
// ----------------------------------------------------------------------------

#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
