/*
 * =============================================================================
 *  003_LinkedList / Problem 09 : Round-Robin Axis Scheduler (Circular List)
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A multi-axis controller has only enough CPU time in each 100 us tick to
 *  run the slow diagnostics task for ONE axis. Axes take turns in a
 *  round-robin order kept in a CIRCULAR linked list (insertion order).
 *  Axes can be added, removed, enabled and disabled while the machine runs.
 *
 *  Design an AxisScheduler class:
 *    add(id)      append the axis to the ring (it joins after the last one)
 *    remove(id)   remove it; if it was the last-serviced axis, the rotation
 *                 continues with the axis that followed it
 *    enable(id) / disable(id)   O(1) average (use a hash map id -> node)
 *    next()       advance from the last-serviced axis to the next ENABLED
 *                 one in ring order and return its id; -1 if none enabled
 *
 *  EXAMPLE
 *    add(1) add(2) add(3)
 *    next() x4      -> 1, 2, 3, 1
 *    disable(2)
 *    next() x3      -> 3, 1, 3
 *    remove(3)
 *    next() x2      -> 1, 1
 *    add(4)
 *    next() x2      -> 4, 1
 *    enable(2)
 *    next() x2      -> 2, 4
 *
 *  Edge cases you must handle: next() on an empty ring, removing the only
 *  axis, removing an axis twice, all axes disabled.
 *
 *  TARGET : next() O(k) where k is the number of disabled axes skipped;
 *           enable/disable O(1); add O(1); remove O(1) if you keep the list
 *           doubly linked, O(n) if singly linked - pick and justify.
 * =============================================================================
 */
