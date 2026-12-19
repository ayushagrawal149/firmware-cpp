/*
 * =============================================================================
 *  009_BinaryTree / Problem 09 : Huffman Codec for Motion Telemetry
 *  Source : Motion Control firmware / Telemetry (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot streams quantised position DELTAS over a slow radio link. Most
 *  deltas are 0 or +-1, so a variable-length prefix code beats a fixed 8 bits
 *  per sample. Build a HUFFMAN code - a binary tree whose leaves are symbols;
 *  the path from the root gives the code (left = '0', right = '1').
 *
 *  Design a HuffmanCodec class:
 *    constructor(frequencies)    map<int symbol, count>; build the tree by
 *                                repeatedly merging the two lowest-count
 *                                subtrees (std::priority_queue). Make it
 *                                DETERMINISTIC: on equal counts, the subtree
 *                                containing the smaller symbol is taken first,
 *                                and the first one taken becomes the LEFT child.
 *    codeFor(symbol)             the bit string
 *    encode(symbols) -> std::string of '0'/'1'
 *    decode(bits)    -> symbols  (walk the tree; throw on an incomplete code
 *                                 at the end or an unknown symbol in encode)
 *    encodedBits(frequencies)    total bits for the given counts
 *  Special case: only ONE distinct symbol -> its code is "0".
 *
 *  EXAMPLE (the classic textbook frequencies)
 *    symbol :   0   +1   -1   +2   -2   +3
 *    count  :  45   13   12   16    9    5
 *    code lengths: 0 -> 1 bit;  +1, -1, +2 -> 3 bits;  -2, +3 -> 4 bits
 *    total = 45*1 + 13*3 + 12*3 + 16*3 + 9*4 + 5*4 = 224 bits
 *    (versus 100 * 8 = 800 bits fixed-width)
 *    decode(encode(s)) == s for any sequence s of known symbols
 *
 *  TARGET : O(k log k) build for k symbols, O(bits) decode
 * =============================================================================
 */
