/*
 * =============================================================================
 *  011_Heap / Problem 07 : Task Scheduler
 *  Source : LeetCode 621 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  You are given an array of CPU tasks, each labeled with a letter from A to
 *  Z, and a number n. Each CPU interval can be idle or allow the completion
 *  of one task. Tasks can be completed in any order, but there's a
 *  constraint: there has to be a gap of at least n intervals between two
 *  tasks with the same label.
 *
 *  Return the minimum number of CPU intervals required to complete all tasks.
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: int leastInterval(std::vector<char>& tasks, int n); };
 *
 *  EXAMPLE 1
 *    Input : tasks = ["A","A","A","B","B","B"], n = 2
 *    Output: 8          A -> B -> idle -> A -> B -> idle -> A -> B
 *  EXAMPLE 2
 *    Input : tasks = ["A","C","A","B","D","B"], n = 1
 *    Output: 6
 *  EXAMPLE 3
 *    Input : tasks = ["A","A","A","B","B","B"], n = 3
 *    Output: 10         A -> B -> idle -> idle -> A -> B -> idle -> idle -> A -> B
 *
 *  CONSTRAINTS
 *    1 <= tasks.length <= 10^4
 *    tasks[i] is an uppercase English letter
 *    0 <= n <= 100
 *
 *  TARGET : Solve it twice:
 *    1. Simulation with a max-heap of remaining counts and a cooldown queue
 *       - O(T log 26). This generalises to real schedulers.
 *    2. The closed-form counting formula - O(T). Explain why it is correct.
 * =============================================================================
 */
