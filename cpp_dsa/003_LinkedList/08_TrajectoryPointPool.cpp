/*
 * =============================================================================
 *  003_LinkedList / Problem 08 : Trajectory Point Pool Allocator (Free List)
 *  Source : Motion Control firmware (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Safety-rated motion firmware is not allowed to call new/malloc after
 *  start-up. Trajectory points still need to be created and destroyed at
 *  1 kHz as the host streams them in. The standard solution is a fixed-size
 *  POOL whose unused slots are chained into an intrusive FREE LIST.
 *
 *  Part A - TrajectoryPointPool<Capacity>
 *    - All storage is a fixed array inside the object (no heap at all).
 *    - allocate()  -> pointer to an unused TrajectoryPoint, or nullptr if
 *                     the pool is exhausted. O(1).
 *    - release(p)  -> return a slot to the pool. O(1).
 *                     Detect and reject (throw or return an error code):
 *                       * a pointer that does not belong to this pool,
 *                       * a pointer that is already free (double free).
 *    - inUse(), available(), highWatermark() statistics.
 *    - Slots are reused LIFO (the most recently released slot is handed out
 *      next - it is still hot in the cache).
 *
 *  Part B - TrajectoryQueue
 *    A FIFO singly linked list of trajectory points whose nodes come from
 *    the pool. push(t, pos, vel) fails gracefully when the pool is empty;
 *    pop() returns the node to the pool.
 *
 *  EXAMPLE (Capacity = 3)
 *    a = allocate(); b = allocate(); c = allocate();
 *    allocate()  -> nullptr
 *    release(b);  e = allocate();   -> e == b   (LIFO reuse)
 *    release(b); release(b)         -> second release is rejected
 *    highWatermark() == 3
 *
 *  TARGET : O(1) allocate/release, zero heap allocations, O(Capacity) init
 * =============================================================================
 */
