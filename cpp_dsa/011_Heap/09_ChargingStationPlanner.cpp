/*
 * =============================================================================
 *  011_Heap / Problem 09 : Fleet Charging Station Planner
 *  Source : Motion Planning / Fleet Operations (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Each delivery robot of a fleet has a planned charging session [start, end)
 *  (half-open: a charger freed at t can be used by a session starting at t).
 *
 *  Design a ChargingPlanner class that:
 *    1. minChargers(sessions)   minimum number of chargers so that no session
 *                               waits. (Meeting Rooms II, LeetCode 253.)
 *    2. assign(sessions, chargerCount)
 *         Process sessions in order of start time (ties: lower session
 *         index). Each session takes the FREE charger with the LOWEST id.
 *         If none is free, it WAITS for the charger that frees up earliest
 *         (ties: lowest id) and its duration is unchanged (it is delayed).
 *         Return per session: charger id, actual start, actual end; plus the
 *         total delay. (Similar to Meeting Rooms III, LeetCode 2402.)
 *
 *  You will need TWO min-heaps: free charger ids, and busy chargers keyed by
 *  (time they become free, id).
 *
 *  EXAMPLES
 *    sessions = [0,30) [5,10) [15,20)
 *      minChargers = 2
 *      assign(.., 2): s0 -> C0 [0,30), s1 -> C1 [5,10), s2 -> C1 [15,20)
 *    sessions = [7,10) [2,4)          minChargers = 1
 *    sessions = [0,5) [5,10)          minChargers = 1   (half-open)
 *    sessions = [0,10) [1,5) [2,6), assign(.., 1):
 *      s0 C0 [0,10), s1 C0 [10,14), s2 C0 [14,18)   total delay 9 + 12 = 21
 *
 *  CONSTRAINTS
 *    up to 10^5 sessions, times up to 10^9 (use 64-bit for totals)
 *
 *  TARGET : O(n log n)
 * =============================================================================
 */
