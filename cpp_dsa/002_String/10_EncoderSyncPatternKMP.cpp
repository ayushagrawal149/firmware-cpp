/*
 * =============================================================================
 *  002_String / Problem 10 : Absolute-Encoder Sync Pattern Detector (KMP)
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  An absolute linear encoder streams bits ('0'/'1'). Each position reading is
 *  sent as a fixed SYNC marker followed by a W-bit position word (MSB first).
 *  Bits arrive in chunks of arbitrary size from a DMA buffer.
 *
 *  Design a SyncPatternDetector class:
 *    - constructor(pattern, wordBits)
 *    - feed(chunk): consume the next chunk of bits. A marker or a position
 *      word may be split across two or more chunks and must still be found.
 *    - positions(): every position word decoded so far, in order.
 *    - markerOffsets(): absolute bit offsets (from the very first bit ever
 *      fed) where each marker starts. Overlapping matches count.
 *    - Throw std::invalid_argument on non-binary characters.
 *
 *  You must use the Knuth-Morris-Pratt failure function and keep the matcher
 *  state between feed() calls; re-scanning old data is not allowed.
 *
 *  EXAMPLE
 *    pattern = "1110", W = 4
 *    feed("111001"); feed("0111"); feed("101100")
 *    full stream = 1110 0101 1110 1100
 *    markerOffsets() = [0, 8]
 *    positions()     = [5, 12]          (0101b, 1100b)
 *
 *    pattern = "101", W = 0, feed("10101") -> markerOffsets() = [0, 2]
 *
 *  FOLLOW-UP
 *    A position word can itself contain the marker and produce a false sync.
 *    How would you reject markers that don't appear exactly
 *    (pattern length + W) bits after the previous valid one?
 *
 *  TARGET : O(total bits + pattern length) time, O(pattern length + W) memory
 * =============================================================================
 */
