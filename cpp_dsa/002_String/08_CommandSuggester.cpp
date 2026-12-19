/*
 * =============================================================================
 *  002_String / Problem 08 : "Did You Mean?" for a Robot Operator Console
 *  Source : Motion Control tooling (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Operators type commands into a robot's maintenance console and frequently
 *  mistype them. Design a CommandSuggester class that is constructed with the
 *  dictionary of valid commands and offers:
 *
 *    suggest(input, maxDistance, k)
 *      -> up to k dictionary commands whose Levenshtein edit distance to
 *         `input` is <= maxDistance, sorted by distance, then alphabetically.
 *         Comparison is case-insensitive. An exact match returns only itself.
 *
 *  Levenshtein distance = minimum number of single-character insertions,
 *  deletions or substitutions to turn one string into the other.
 *
 *  Requirements
 *    - The DP must use O(min(len1, len2)) memory (two rows, not a full table).
 *    - Abort a comparison early as soon as every value in the current DP row
 *      exceeds maxDistance.
 *    - Skip a candidate immediately when |len1 - len2| > maxDistance.
 *
 *  EXAMPLE
 *    dictionary = {"move", "home", "stop", "jog", "status", "reset",
 *                  "enable", "disable"}
 *    suggest("mvoe", 2, 3) -> ["move"]             (distance 2)
 *    suggest("hom",  2, 3) -> ["home", "jog"]      (distances 1, 2)
 *    suggest("HOME", 2, 3) -> ["home"]             (exact match)
 *    suggest("xyzzy",1, 3) -> []
 *
 *  CONSTRAINTS
 *    up to 2000 commands, each up to 32 chars
 *
 *  TARGET : O(D * L^2) worst case per query, much less with the pruning rules
 * =============================================================================
 */
