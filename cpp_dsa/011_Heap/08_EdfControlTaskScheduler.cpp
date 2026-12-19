/*
 * =============================================================================
 *  011_Heap / Problem 08 : Earliest-Deadline-First Control-Task Scheduler
 *  Source : Motion Control firmware / Real-Time Systems (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motion controller runs periodic tasks on one core: the current loop, the
 *  velocity loop, the trajectory interpolator... Each task i has a period P_i
 *  and a worst-case execution time C_i (integer ticks). A job of task i is
 *  released every P_i ticks starting at t = 0, and its DEADLINE is its next
 *  release time.
 *
 *  Simulate PREEMPTIVE Earliest-Deadline-First scheduling tick by tick over
 *  [0, horizon):
 *    - at each tick, the ready job with the earliest absolute deadline runs
 *      for one tick (ties: smaller task index)
 *    - a job that has not finished by its deadline is a DEADLINE MISS:
 *      record it and drop the job
 *    - if nothing is ready the CPU is idle
 *
 *  Design an EdfScheduler class:
 *    addTask(name, period, wcet)
 *    utilization()           sum of C_i / P_i   (EDF is feasible iff <= 1)
 *    hyperperiod()           LCM of all periods
 *    run(horizon) -> timeline (task name or "idle" per tick) and the list
 *                    of deadline misses (task, release time)
 *  The ready set is a min-heap keyed by (deadline, task index).
 *
 *  EXAMPLE
 *    T1 (P 4, C 1)   T2 (P 6, C 2)   T3 (P 12, C 3)
 *    utilization = 0.25 + 0.333 + 0.25 = 0.833, hyperperiod = 12
 *    run(12) timeline:
 *      T1 T2 T2 T3 T1 T3 T2 T2 T1 T3 idle idle          no misses
 *
 *    overload: T1 (P 2, C 1), T2 (P 3, C 2) -> utilization 1.167
 *      run(6) must report at least one deadline miss
 *
 *  TARGET : O(horizon * log tasks)
 * =============================================================================
 */
