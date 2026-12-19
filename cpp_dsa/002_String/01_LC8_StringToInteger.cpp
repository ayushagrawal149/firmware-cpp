/*
 * =============================================================================
 *  002_String / Problem 01 : String to Integer (atoi)
 *  Source : LeetCode 8 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Implement myAtoi(string s), which converts a string to a 32-bit signed
 *  integer. The algorithm:
 *    1. Whitespace : ignore any leading whitespace (' ').
 *    2. Signedness : the next char may be '-' or '+'. Assume positive if
 *                    neither is present.
 *    3. Conversion : read digits until a non-digit or the end of the string.
 *                    Leading zeros are skipped. No digits read -> result 0.
 *    4. Rounding   : clamp to [-2^31, 2^31 - 1].
 *
 *  Firmware angle: this is exactly the defensive parsing you write for a
 *  serial command console ("SPEED -042\r\n") where garbage is the norm.
 *
 *  EXAMPLES
 *    "42"            -> 42
 *    "   -042"       -> -42
 *    "1337c0d3"      -> 1337
 *    "0-1"           -> 0
 *    "words and 987" -> 0
 *    "-91283472332"  -> -2147483648
 *
 *  CONSTRAINTS
 *    0 <= s.length <= 200
 *    s consists of English letters, digits, ' ', '+', '-', '.'
 *
 *  TARGET : O(n) time, O(1) space, NO 64-bit overflow tricks: detect overflow
 *           before it happens using INT_MAX / 10.
 * =============================================================================
 */

#include <climits>
#include <iostream>
#include <string>

class Solution {
public:
    int myAtoi(std::string s) {
        std::size_t i = 0;
        // TODO 1: skip leading spaces
        // TODO 2: read optional sign
        // TODO 3: accumulate digits; before result = result*10 + d, check whether
        //         that would exceed INT_MAX and clamp (sign decides which bound).
        (void)s;
        (void)i;
        return 0;
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    Solution s;
    check(s.myAtoi("42") == 42, "plain number");
    check(s.myAtoi("   -042") == -42, "spaces, sign, leading zeros");
    check(s.myAtoi("1337c0d3") == 1337, "stops at first non-digit");
    check(s.myAtoi("0-1") == 0, "sign after digits");
    check(s.myAtoi("words and 987") == 0, "leading letters");
    check(s.myAtoi("-91283472332") == INT_MIN, "clamp to INT_MIN");
    check(s.myAtoi("2147483648") == INT_MAX, "clamp to INT_MAX");
    check(s.myAtoi("+-12") == 0, "two signs");
    check(s.myAtoi("") == 0, "empty string");
    return 0;
}
