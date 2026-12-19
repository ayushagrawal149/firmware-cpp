/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 09 : Timed Motion-Event Scheduler (std::map)
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motion controller fires timed events: "start brake check every 50 ms",
 *  "log state at t = 120 ms", "stop axis 2 at t = 100 ms". Events can be
 *  cancelled at any time. std::map / std::set are balanced BSTs (red-black
 *  trees): ordered iteration plus O(log n) insert and erase - exactly what a
 *  scheduler needs. Use them here (no hand-written tree this time).
 *
 *  Design a MotionEventScheduler class:
 *    schedule(name, time, period = 0) -> EventId
 *        period 0 = one-shot; period > 0 = periodic
 *    cancel(id) -> bool
 *    popDue(now) -> events with time <= now, ordered by (time, scheduling
 *        order). A periodic event appears AT MOST ONCE per call: after it
 *        fires at time T, it is rescheduled to the first T + k*period that
 *        is STRICTLY greater than now, and (k - 1) is added to its missed
 *        counter (instances that were skipped because the caller was late).
 *    nextDeadline() -> time of the earliest pending event, or nullopt
 *    missedCount(id)
 *
 *  EXAMPLE
 *    a = schedule("brake_check", 100, 50)
 *    b = schedule("log", 120)
 *    c = schedule("stop", 100)
 *    popDue(100) -> [brake_check, stop]     (same time: scheduling order)
 *                   brake_check moves to 150
 *    nextDeadline() -> 120
 *    popDue(200) -> [log, brake_check]      brake_check fired for T = 150;
 *                   200 is not > 200, so it moves to 250 and missed += 1
 *    cancel(a) -> true;  popDue(1000) -> [];  nextDeadline() -> nullopt
 *
 *  TARGET : O(log n) schedule/cancel, O(k log n) for popDue returning k events
 * =============================================================================
 */
