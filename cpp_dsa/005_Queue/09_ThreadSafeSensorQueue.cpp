/*
 * =============================================================================
 *  005_Queue / Problem 09 : Bounded Blocking Queue for IMU Samples
 *  Source : Motion Control firmware / Concurrency (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  An IMU driver thread produces samples at 1 kHz; the control-loop thread
 *  consumes them. Between them sits a bounded, thread-safe FIFO queue.
 *
 *  Design a class template BoundedBlockingQueue<T>:
 *    explicit BoundedBlockingQueue(std::size_t capacity)
 *    void push(T item)          blocks while full; throws if the queue is closed
 *    bool tryPush(T item)       never blocks; false when full or closed, and
 *                               increments droppedCount()
 *    std::optional<T> pop()     blocks while empty; returns nullopt only when
 *                               the queue is closed AND drained
 *    std::optional<T> popFor(std::chrono::milliseconds timeout)
 *                               like pop() but gives up after the timeout
 *    void close()               wakes every waiting thread; after close, pushes
 *                               fail but remaining items can still be popped
 *    size(), droppedCount()
 *
 *  Use std::mutex + TWO std::condition_variable (notEmpty, notFull). Always
 *  wait with a predicate to survive spurious wake-ups.
 *
 *  TESTS YOU SHOULD WRITE
 *    - 1 producer pushes samples 1..10000, 1 consumer pops until nullopt
 *      after the producer calls close(): the consumer sees every sample in
 *      order and the sum is 50005000.
 *    - 4 producers x 2500 samples, 2 consumers: total count is 10000 and
 *      nothing is duplicated.
 *    - tryPush on a full queue of capacity 2 returns false, droppedCount 1.
 *    - popFor(10ms) on an empty open queue returns nullopt in ~10 ms.
 *
 *  DISCUSSION
 *    On a real MCU the producer is an interrupt, which must NEVER block or
 *    take a mutex. Which structure from 007_CircularBuffer replaces this
 *    queue there, and why?
 *
 *  TARGET : O(1) per operation; no busy waiting
 * =============================================================================
 */
