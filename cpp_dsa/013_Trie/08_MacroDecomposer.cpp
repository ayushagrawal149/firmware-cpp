/*
 * =============================================================================
 *  013_Trie / Problem 08 : Motion-Primitive Macro Decomposer
 *  Source : Motion Planning (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A legged robot executes long command streams over the alphabet
 *  {F, B, L, R, U, D} (forward, back, left, right, up, down). Its controller
 *  has a library of pre-tuned MACROS (short primitive sequences, e.g. "FFL").
 *  Executing a macro is much smoother than executing primitives one by one,
 *  so the planner must split the stream into library macros, using as FEW
 *  macros as possible.
 *
 *  Design a MacroDecomposer class:
 *    constructor(macros)          build a trie of the macro strings
 *    decompose(stream) -> the decomposition (list of macros) with the
 *                         minimum count, or nullopt if impossible.
 *                         If several decompositions have the minimum count,
 *                         return the lexicographically smallest one when
 *                         compared macro by macro.
 *    countDecompositions(stream) -> number of different decompositions,
 *                         modulo 1 000 000 007
 *
 *  Dynamic programming over positions: best[i] = fewest macros for the
 *  suffix stream[i..]. From position i, walk the TRIE along stream[i..] to
 *  enumerate every macro that starts at i in one pass - no substring
 *  copies, no hash lookups per length.
 *
 *  EXAMPLE
 *    macros = {"F", "FF", "FFL", "L", "LR", "RRF"}
 *    decompose("FFLRRF")   = [FFL, RRF]          (2 macros)
 *    decompose("FFLR")     = [FF, LR]            (2; [FFL, ?] fails since
 *                                                 "R" alone is no macro)
 *    decompose("UUD")      = nullopt
 *    countDecompositions("FFL") = 3      (FFL,  FF|L,  F|F|L)
 *    countDecompositions("UUD") = 0
 *  (Without the trie and the tie-break this is LeetCode 139/140, Word Break.)
 *
 *  CONSTRAINTS
 *    stream length up to 10^5, up to 1000 macros, macro length up to 20
 *
 *  TARGET : O(n * maxMacroLength) time
 * =============================================================================
 */
