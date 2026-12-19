/*
 * =============================================================================
 *  013_Trie / Problem 03 : G-code Library with Wildcard Lookup
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A CNC controller's help system stores every supported G/M code with a
 *  description. Operators search with '?' as a wildcard for exactly one
 *  character:
 *      "G0?"  -> G00 G01 G02 G03       "?03" -> G03 M03
 *
 *  Implement GCodeLibrary:
 *    add(code, description)     replaces the description if the code exists
 *    describe(code)             exact lookup, nullopt if unknown
 *    exists(pattern)            true if ANY stored code matches the pattern
 *                               ('?' = one character; lengths must match)
 *    match(pattern)             every matching (code, description), sorted
 *                               by code
 *  The pattern search is a DFS over the trie that BRANCHES into every child
 *  on '?' and follows exactly one child otherwise.
 *
 *  EXAMPLE  (library: G00 rapid, G01 linear, G02 arc CW, G03 arc CCW,
 *            G28 home, M03 spindle CW, M05 spindle stop, M30 program end)
 *    match("G0?")  -> G00 G01 G02 G03
 *    match("?03")  -> G03 M03
 *    match("M??")  -> M03 M05 M30
 *    match("???")  -> all 8
 *    exists("G1")  -> false (too short)     exists("G2?") -> true
 *  (exists() is LeetCode 211, Design Add and Search Words Data Structure.)
 *
 *  TARGET : add/describe O(L); match worst case O(number of nodes)
 * =============================================================================
 */

#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class GCodeLibrary {
public:
    GCodeLibrary() : root_(std::make_unique<Node>()) {}

    void add(const std::string& code, const std::string& description) {
        // TODO
        (void)code;
        (void)description;
    }

    std::optional<std::string> describe(const std::string& code) const {
        // TODO
        (void)code;
        return std::nullopt;
    }

    bool exists(const std::string& pattern) const {
        // TODO: recursive helper that can stop at the FIRST match
        (void)pattern;
        return false;
    }

    std::vector<std::pair<std::string, std::string>> match(const std::string& pattern) const {
        std::vector<std::pair<std::string, std::string>> out;
        std::string path;
        collect(root_.get(), pattern, 0, path, out);
        return out;   // std::map children -> already sorted by code
    }

private:
    struct Node {
        std::map<char, std::unique_ptr<Node>> children;
        std::optional<std::string> description;   // set when a code ends here
    };

    void collect(const Node* node, const std::string& pattern, std::size_t i,
                 std::string& path, std::vector<std::pair<std::string, std::string>>& out) const {
        // TODO: if i == pattern.size(): record node if it ends a code, return
        //       if pattern[i] == '?': recurse into EVERY child
        //       else: recurse into the matching child only
        (void)node;
        (void)pattern;
        (void)i;
        (void)path;
        (void)out;
    }

    std::unique_ptr<Node> root_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

static std::vector<std::string> codes(const std::vector<std::pair<std::string, std::string>>& v) {
    std::vector<std::string> out;
    for (const auto& p : v) out.push_back(p.first);
    return out;
}

int main() {
    using Names = std::vector<std::string>;
    GCodeLibrary lib;
    lib.add("G00", "rapid");
    lib.add("G01", "linear");
    lib.add("G02", "arc CW");
    lib.add("G03", "arc CCW");
    lib.add("G28", "home");
    lib.add("M03", "spindle CW");
    lib.add("M05", "spindle stop");
    lib.add("M30", "program end");

    check(lib.describe("G28") == std::string("home"), "exact describe");
    check(!lib.describe("G99"), "unknown code");

    check(codes(lib.match("G0?")) == Names{"G00", "G01", "G02", "G03"}, "trailing wildcard");
    check(codes(lib.match("?03")) == Names{"G03", "M03"}, "leading wildcard");
    check(codes(lib.match("M??")) == Names{"M03", "M05", "M30"}, "two wildcards");
    check(lib.match("???").size() == 8, "all wildcards");
    check(lib.match("G1").empty() && lib.match("G000").empty(), "length must match");

    check(lib.exists("G2?") && !lib.exists("G1") && !lib.exists("X??"), "exists");

    lib.add("G01", "linear interpolation");
    auto g01 = lib.match("G01");
    check(g01.size() == 1 && g01[0].second == "linear interpolation", "description replaced");
    return 0;
}
