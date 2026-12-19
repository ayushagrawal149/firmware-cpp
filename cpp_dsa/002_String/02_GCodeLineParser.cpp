/*
 * =============================================================================
 *  002_String / Problem 02 : G-code Line Parser
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  CNC machines and 3D printers are driven by G-code. Parse one line into a
 *  structured GCodeCommand.
 *
 *  Grammar
 *    - A line is a sequence of WORDS. A word is a letter followed by a number:
 *      G01, X-3.25, F1500, N10. Whitespace between words is optional
 *      ("G1X10Y5" is valid). Letters are case-insensitive (store uppercase).
 *    - Numbers: optional sign, digits, optional '.', digits. At least one
 *      digit is required.
 *    - Comments: everything after ';' and anything inside '(' ... ')'.
 *      Replace comment characters with spaces so error columns stay correct.
 *
 *  Semantics
 *    - N word        -> lineNumber (must be an integer)
 *    - G or M word   -> letter + code (must be an integer). At most ONE G/M
 *                       word per line. A line with no G/M word is a modal
 *                       continuation: letter stays '\0'.
 *    - other letters -> params[letter] = value. A letter may appear only once.
 *    - A line with no words at all (blank or comment-only) -> std::nullopt.
 *
 *  Errors -> throw GCodeParseError with the 0-based column of the problem:
 *    letter without a number, unexpected character, unclosed '(',
 *    duplicate letter, second G/M word, non-integer N/G/M code.
 *
 *  EXAMPLES
 *    "N10 G01 X10.5 Y-3.2 F1500 ; move"  -> N=10, G1, X=10.5, Y=-3.2, F=1500
 *    "g0x1y2"                             -> G0, X=1, Y=2
 *    "M3 S12000"                          -> M3, S=12000
 *    "X5 Y6"                              -> modal, X=5, Y=6
 *    "(only a comment)"                   -> nullopt
 *    "G1 X"   "G1 X1 X2"   "G1 (open"   "G1 G0"   "G1.5"   -> throw
 *
 *  TARGET : O(n) single pass, no std::regex
 * =============================================================================
 */

#include <cctype>
#include <cmath>
#include <iostream>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

class GCodeParseError : public std::runtime_error {
public:
    GCodeParseError(const std::string& message, std::size_t column)
        : std::runtime_error(message + " (column " + std::to_string(column) + ")"),
          column_(column) {}
    std::size_t column() const { return column_; }

private:
    std::size_t column_;
};

struct GCodeCommand {
    std::optional<int> lineNumber;
    char letter = '\0';              // 'G', 'M' or '\0' for modal continuation
    int code = -1;
    std::map<char, double> params;   // X, Y, Z, F, S, ...

    bool has(char p) const { return params.count(p) != 0; }
    double get(char p) const { return params.at(p); }
};

class GCodeParser {
public:
    std::optional<GCodeCommand> parseLine(const std::string& line) const {
        // TODO 1: std::string text = stripComments(line);
        // TODO 2: std::vector<Word> words = tokenize(text); empty -> std::nullopt
        // TODO 3: fold the words into a GCodeCommand, enforcing the semantic
        //         rules (N / G / M / params, duplicates, integer codes).
        (void)line;
        return std::nullopt;
    }

private:
    struct Word {
        char letter;
        double value;
        std::size_t column;
    };

    // Same length as the input; comment characters replaced by ' '.
    std::string stripComments(const std::string& line) const {
        // TODO: handle ';' (rest of line) and '(' ... ')' (throw if unclosed)
        return line;
    }

    std::vector<Word> tokenize(const std::string& text) const {
        // TODO: skip spaces; expect a letter; then call parseNumber.
        (void)text;
        return {};
    }

    // Parses a number starting at text[pos]. On success advances pos past it.
    static bool parseNumber(const std::string& text, std::size_t& pos, double& out) {
        // TODO: optional sign, digits, optional '.', digits (>= 1 digit total).
        //       std::stod on the extracted substring is fine once you know the span.
        (void)text;
        (void)pos;
        (void)out;
        return false;
    }

    static bool isInteger(double v) { return std::floor(v) == v; }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool throwsParseError(const GCodeParser& p, const std::string& line) {
    try { p.parseLine(line); } catch (const GCodeParseError&) { return true; }
    return false;
}

int main() {
    GCodeParser p;

    auto a = p.parseLine("N10 G01 X10.5 Y-3.2 F1500 ; move");
    check(a && a->lineNumber == 10 && a->letter == 'G' && a->code == 1, "N/G words");
    check(a && a->has('X') && a->has('Y') && a->has('F') &&
              a->get('X') == 10.5 && a->get('Y') == -3.2 && a->get('F') == 1500,
          "params");
    check(a && !a->has('Z'), "absent param");

    auto b = p.parseLine("g0x1y2");
    check(b && b->letter == 'G' && b->code == 0 && b->has('X') && b->has('Y') &&
              b->get('X') == 1 && b->get('Y') == 2,
          "no spaces, lowercase");

    auto c = p.parseLine("M3 S12000");
    check(c && c->letter == 'M' && c->code == 3 && c->has('S') && c->get('S') == 12000,
          "M code");

    auto d = p.parseLine("X5 Y6");
    check(d && d->letter == '\0' && d->has('X') && d->get('X') == 5, "modal continuation");

    check(!p.parseLine("(only a comment)"), "comment-only line");
    check(!p.parseLine("    "), "blank line");

    check(throwsParseError(p, "G1 X"), "letter without number");
    check(throwsParseError(p, "G1 X1 X2"), "duplicate letter");
    check(throwsParseError(p, "G1 (open"), "unclosed comment");
    check(throwsParseError(p, "G1 G0"), "two G words");
    check(throwsParseError(p, "G1.5"), "non-integer G code");
    check(throwsParseError(p, "G1 X1 #"), "unexpected character");
    return 0;
}
