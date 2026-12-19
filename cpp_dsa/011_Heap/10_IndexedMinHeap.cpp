/*
 * =============================================================================
 *  011_Heap / Problem 10 : Indexed Min-Heap with Decrease-Key
 *  Source : Motion Planning infrastructure (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  std::priority_queue cannot update the priority of an element, so Dijkstra
 *  and A* use "lazy deletion" and the heap fills with stale entries.
 *  Incremental planners (D* Lite, LPA*) need a heap that supports
 *  DECREASE-KEY, INCREASE-KEY and ERASE of an arbitrary element.
 *
 *  Write the heap yourself - an array-based binary heap - as a class template
 *  IndexedMinHeap<Priority> over keys 0 .. capacity-1:
 *    push(key, priority)          throw if the key is already in the heap
 *    top() -> (key, priority)     throw if empty
 *    pop()
 *    contains(key)
 *    priorityOf(key)
 *    update(key, newPriority)     decrease OR increase (sift up or down)
 *    erase(key)                   remove an arbitrary key
 *    size(), empty()
 *  Keep a position array pos[key] -> index in the heap array (or -1) and
 *  update it on EVERY swap - that is the whole difficulty.
 *  Write a debug method checkInvariants() that verifies both the heap order
 *  and that pos[] and the heap array agree, and call it in your tests after
 *  every operation.
 *
 *  EXAMPLE
 *    push(3, 5.0)  push(1, 2.0)  push(7, 9.0)
 *    top() -> (1, 2.0)
 *    update(7, 1.0)   top() -> (7, 1.0)
 *    update(1, 8.0)   (increase)
 *    pop order -> 7, 3, 1
 *    push(4, 3.0)  erase(4)  -> contains(4) == false, empty() == true
 *
 *  THEN: rewrite the Dijkstra of 02_TerrainDijkstraPlanner with this heap
 *  (no stale entries) and count heap operations against the lazy version on
 *  a 200 x 200 random terrain map.
 *
 *  TARGET : O(log n) push/pop/update/erase, O(1) top/contains
 * =============================================================================
 */
