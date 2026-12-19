/*
 * =============================================================================
 *  014_UnionFind / Problem 05 : Earliest Connection in a Corridor Opening Timeline
 *  Source : Motion Planning / Facility Operations (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  After a night shift, warehouse corridors are re-opened one by one as they
 *  are cleaned; each corridor (u, v) opens at a known time t. Stations are
 *  numbered 0 .. n-1. The dispatcher asks:
 *
 *    earliestConnection(a, b)
 *        the earliest time at which a robot could drive from a to b using
 *        only opened corridors; 0 if a == b; -1 if never
 *    connectedAt(a, b, t)
 *        are a and b connected using corridors opened at time <= t?
 *    fullyConnectedTime()
 *        earliest time at which ALL stations are connected, or -1
 *
 *  EXAMPLE  (n = 6)
 *    (0,1) t=3   (1,2) t=7   (2,3) t=1   (3,4) t=5   (0,4) t=10
 *    station 5 has no corridor
 *    earliestConnection(0, 3) = 7     (2-3 @1, 0-1 @3, 3-4 @5, 1-2 @7)
 *    earliestConnection(2, 4) = 5
 *    earliestConnection(0, 0) = 0
 *    earliestConnection(0, 5) = -1
 *    connectedAt(0, 4, 6) = false     connectedAt(0, 4, 7) = true
 *    fullyConnectedTime() = -1        (station 5 is never reached)
 *
 *  TARGET : sort once O(E log E); each query O(E * alpha) by replaying unions.
 *  FOLLOW-UP : for 10^5 queries, record the time each union happened and
 *              answer with a "union-find with timestamps" (no path
 *              compression, union by size: a query walks both nodes to the
 *              root and takes the max union time along the way) - O(log n).
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Corridor { int u, v; long openTime; };
//
//  2. class CorridorTimeline
//       public:
//         CorridorTimeline(int stations, std::vector<Corridor> corridors);
//         long earliestConnection(int a, int b) const;
//         bool connectedAt(int a, int b, long t) const;
//         long fullyConnectedTime() const;
//       private:
//         int n_;
//         std::vector<Corridor> sorted_;      // by openTime, sorted once
//
//     plus your DisjointSet class from problem 01 (copy it - or better, move
//     it into a header dsu.hpp and #include it from every problem here).
//
//  3. earliestConnection: fresh DSU; for each corridor in time order:
//       unite(u, v); if connected(a, b) -> return this corridor's time.
//     Why is it correct to return the time of the corridor that made them
//     connected (and not something earlier)?
//
//  4. fullyConnectedTime: same replay; stop when components() == 1.
//     n == 1 -> 0.
//
//  5. Validate station ids in every public method.
//
//  6. Follow-up implementation sketch (optional):
//       class TimestampedDsu { parent, size, unionTime (time a root was
//       attached to its parent) }; query(a, b): climb from both to the root
//       tracking the max unionTime; if roots differ -> -1.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

// Write your code below.
