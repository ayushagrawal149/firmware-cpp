/*
 * =============================================================================
 *  005_Queue / Problem 07 : Dota2 Senate
 *  Source : LeetCode 649 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  In the world of Dota2, there are two parties: the Radiant and the Dire.
 *  The Senate consists of senators from both parties. The voting is a
 *  round-based procedure. In each round, each senator, in order, can
 *  exercise ONE of two rights:
 *    - Ban one senator's right: the banned senator loses all rights in this
 *      and all following rounds.
 *    - Announce the victory: if this senator finds that all senators who
 *      still have rights are from the same party, they announce the victory.
 *
 *  Given a string senate where senate[i] is 'R' (Radiant) or 'D' (Dire),
 *  representing the order in which senators act (round after round, skipping
 *  banned senators), and assuming every senator is smart and plays the best
 *  strategy for their party, predict which party finally wins.
 *  Return "Radiant" or "Dire".
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: std::string predictPartyVictory(std::string senate); };
 *
 *  EXAMPLE 1   Input: "RD"    Output: "Radiant"
 *  EXAMPLE 2   Input: "RDD"   Output: "Dire"
 *
 *  CONSTRAINTS
 *    n == senate.length, 1 <= n <= 10^4, senate[i] is 'R' or 'D'
 *
 *  TARGET : O(n) with two queues of indices (a senator who survives a duel
 *           re-enters its queue with index + n, i.e. it acts next round).
 * =============================================================================
 */
