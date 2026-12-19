/*
 * =============================================================================
 *  015_SegmentTree / Problem 04 : Curb Parking Allocator for Variable-Length Vehicles
 *  Source : Motion Planning / Fleet Operations (Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Autonomous delivery vans of different lengths park along a curb divided
 *  into N one-metre cells (0 .. N-1). A van of length L needs L CONSECUTIVE
 *  free cells. The parking manager must:
 *    park(L)        find the LEFTMOST start s such that cells s .. s+L-1 are
 *                   all free, occupy them and return s; return -1 if no such
 *                   gap exists
 *    leave(s, L)    free cells s .. s+L-1 (they may already be partly free)
 *    longestGap()   length of the longest run of free cells
 *
 *  EXAMPLE  (N = 10, all free)
 *    park(3) -> 0          cells 0-2 occupied
 *    park(4) -> 3          cells 3-6 occupied
 *    park(4) -> -1         only 7-9 left (3 cells)
 *    leave(0, 3)           longestGap() = 3
 *    park(3) -> 0
 *    leave(3, 4)           longestGap() = 7   (cells 3-9)
 *    park(5) -> 3
 *
 *  TARGET : O(log N) per operation
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. Every node stores three numbers about its interval of `len` cells:
//       pre  = free cells at the start of the interval (prefix run)
//       suf  = free cells at the end (suffix run)
//       best = longest free run anywhere inside
//     Merge(left, right):
//       pre  = left.pre  == left.len  ? left.len  + right.pre : left.pre
//       suf  = right.suf == right.len ? right.len + left.suf  : right.suf
//       best = max(left.best, right.best, left.suf + right.pre)
//
//  2. Range ASSIGN with lazy propagation (tag: none / setFree / setOccupied):
//       setFree     -> pre = suf = best = len
//       setOccupied -> pre = suf = best = 0
//
//  3. Finding the leftmost gap of length L (descend from the root):
//       if root.best < L -> -1
//       at a node: if left.best >= L          -> go left
//                  else if left.suf + right.pre >= L
//                                           -> answer = mid - left.suf + 1
//                  else                     -> go right
//     Push tags down before looking at the children.
//
//  4. Class layout:
//       class CurbSegmentTree { ... occupy(l, r); free(l, r); findGap(L); best(); }
//       class ParkingManager  { park(L); leave(s, L); longestGap(); }
//     Validation (L <= 0, out of range) belongs in ParkingManager.
//
//  5. main(): the example, then a randomised test against a std::vector<bool>
//     brute force (find the leftmost gap by scanning).
//  (This is the classic "Hotel" problem, POJ 3667.)
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

// Write your code below.
