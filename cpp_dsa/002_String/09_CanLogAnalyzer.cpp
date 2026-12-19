/*
 * =============================================================================
 *  002_String / Problem 09 : CAN Bus Log Analyzer for Motor Controllers
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  You receive a candump-style text log from a vehicle's motor-control CAN bus:
 *
 *    (0.000000) can0 1A3#E803F401
 *    (0.010000) can0 1A3#D007F401
 *    (0.015000) can0 1A3#ABC
 *    (0.020000) can0 0F1#01
 *
 *  Line format: "(" timestamp-seconds ")" interface ID "#" DATA
 *    - ID is 3 hex chars (standard, <= 0x7FF) or 8 hex chars (extended)
 *    - DATA is 0..16 hex chars and must have an even length (whole bytes)
 *  Malformed lines are counted and skipped, never fatal.
 *
 *  Design classes that:
 *    1. parse each line into a CanFrame (timestamp, interface, id, bytes),
 *    2. collect per-ID statistics: frame count, mean period between
 *       consecutive frames, max jitter (max |delta - mean period|), and the
 *       number of DROPOUTS (gaps greater than 2 * mean period),
 *    3. decode frames with id 0x1A3 from the traction motor controller:
 *         bytes 0-1 : speed, int16 little-endian, RPM
 *         bytes 2-3 : phase current, uint16 little-endian, units of 0.01 A
 *
 *  EXAMPLE
 *    1A3#E803F401 -> speed 1000 RPM, current 5.00 A
 *    1A3#D007F401 -> speed 2000 RPM, current 5.00 A
 *    "1A3#ABC"    -> malformed (odd data length)
 *    0x1A3 frames at t = 0.00, 0.01, 0.02, 0.03, 0.08
 *      -> count 5, mean period 0.02 s, 1 dropout (the 0.05 s gap)
 *
 *  CONSTRAINTS
 *    up to 10^6 lines; IDs repeat heavily
 *
 *  TARGET : O(n) overall. Think about what you must keep per ID to compute
 *           the jitter, which depends on the mean that is only known at the
 *           end: is a second pass over the deltas acceptable, or can you
 *           avoid it?
 * =============================================================================
 */
