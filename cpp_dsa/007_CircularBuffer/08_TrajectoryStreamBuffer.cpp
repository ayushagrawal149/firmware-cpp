/*
 * =============================================================================
 *  007_CircularBuffer / Problem 08 : Trajectory Streaming Buffer with Flow Control
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A host PC streams a long trajectory to a servo drive over USB. The drive
 *  consumes exactly one setpoint per 1 ms tick. Between them is a ring buffer
 *  with flow control based on WATERMARKS and HYSTERESIS:
 *
 *    - when the fill level rises to >= highWatermark, emit XOFF once
 *      ("stop sending")
 *    - when the fill level falls below lowWatermark, emit XON once
 *      ("send more")
 *    - an event is emitted only on a state TRANSITION, never repeatedly
 *    - the initial state is XON (the host may send)
 *
 *  Design a TrajectoryStreamBuffer class:
 *    constructor(capacity, lowWatermark, highWatermark)
 *        throw if low >= high or high > capacity
 *    bool push(Setpoint s)   false (and overflowCount()++) if the buffer is full
 *    Setpoint tick()         pop one setpoint; on an EMPTY buffer return the
 *                            last setpoint again (hold position) and count an
 *                            underrun - if nothing was ever pushed, hold 0
 *    std::vector<FlowEvent> drainEvents()   events since the last call
 *    fill(), underrunCount(), overflowCount()
 *
 *  EXAMPLE  (capacity 10, low 3, high 8)
 *    push 8 setpoints            -> fill 8, events [XOFF]
 *    tick x5                     -> fill 3, no event (3 is not below 3)
 *    tick                        -> fill 2, events [XON]
 *    push 6                      -> fill 8, events [XOFF]
 *    push 3 more                 -> 2 accepted (fill 10), 1 overflow
 *    tick x10                    -> empty; XON emitted when fill went 3 -> 2
 *    tick                        -> returns the last setpoint, underrun 1
 *
 *  TARGET : O(1) per operation, fixed memory
 * =============================================================================
 */
