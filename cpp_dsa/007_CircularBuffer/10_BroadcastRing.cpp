/*
 * =============================================================================
 *  007_CircularBuffer / Problem 10 : Single-Writer Broadcast Ring (Multi-Reader)
 *  Source : Motion Control firmware / Telemetry (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  The motion controller publishes its state every cycle. Several consumers
 *  read it at their own pace: a logger, a safety monitor, a UI. The writer
 *  must NEVER wait for a slow reader; instead a reader that falls too far
 *  behind loses data and must be told how much it missed.
 *
 *  Design a BroadcastRing<T> class:
 *    constructor(capacity)
 *    publish(item)        always succeeds; overwrites the oldest slot
 *    ReaderHandle subscribe()
 *                         a new reader only sees items published AFTER it
 *                         subscribed
 *    read(handle) -> one of:
 *        Item(value)      the next item for this reader, in order
 *        Empty            nothing new
 *        Overrun(missed)  the reader's next item was overwritten; report how
 *                         many items it lost, and move the reader to the
 *                         OLDEST item still available (the next read returns it)
 *
 *  Use 64-bit monotonically increasing SEQUENCE numbers: item number s lives
 *  in slot s % capacity. A reader is just its next sequence number.
 *
 *  EXAMPLE  (capacity 4; readers A and B subscribe before anything is published)
 *    publish 1, 2, 3
 *    A reads 1, 2, 3, then Empty
 *    publish 4, 5, 6, 7           (ring now holds 4 5 6 7)
 *    A reads 4, 5, 6, 7
 *    B reads -> Overrun(3)        (items 1, 2, 3 are gone)
 *    B reads 4, 5, 6, 7, then Empty
 *    C = subscribe(); publish 8; C reads 8
 *
 *  FOLLOW-UP
 *    Make it work with the writer and readers on different threads without
 *    locks. Hint: store the sequence number INSIDE each slot and have readers
 *    re-check it after copying (a "seqlock"); a torn read is detected and
 *    treated as an overrun.
 *
 *  TARGET : O(1) publish and read, O(capacity) memory regardless of reader count
 * =============================================================================
 */
