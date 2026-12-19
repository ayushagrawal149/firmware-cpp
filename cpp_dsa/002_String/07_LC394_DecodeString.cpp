/*
 * =============================================================================
 *  002_String / Problem 07 : Decode String
 *  Source : LeetCode 394 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an encoded string, return its decoded string.
 *
 *  The encoding rule is: k[encoded_string], where the encoded_string inside
 *  the square brackets is repeated exactly k times. k is a positive integer.
 *
 *  You may assume the input is always valid: no extra whitespace, brackets
 *  are well-formed, digits are only used for repeat counts (no "3a" or
 *  "2[4]").
 *
 *  Implement it in LeetCode form:
 *      class Solution { public: std::string decodeString(std::string s); };
 *
 *  (Motion angle: the same idea expands compressed robot macros such as
 *   "3[F2[R]]" into "FRRFRRFRR".)
 *
 *  EXAMPLE 1   Input: "3[a]2[bc]"      Output: "aaabcbc"
 *  EXAMPLE 2   Input: "3[a2[c]]"       Output: "accaccacc"
 *  EXAMPLE 3   Input: "2[abc]3[cd]ef"  Output: "abcabccdcdcdef"
 *
 *  CONSTRAINTS
 *    1 <= s.length <= 30
 *    s consists of lowercase letters, digits and '[' ']'
 *    all integers in s are in the range [1, 300]
 *    the output length will never exceed 10^5
 *
 *  TARGET : O(output length) time. Solve it twice: once with explicit stacks,
 *           once with recursion.
 * =============================================================================
 */
