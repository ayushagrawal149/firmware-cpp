/*
 * =============================================================================
 *  004_Stack / Problem 03 : CNC Macro Expression Evaluator (Shunting-Yard)
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  CNC controllers support parametric "macro" programs with numbered
 *  variables, e.g.
 *      #3 = [#1 + 2] * #2
 *      G01 X[#3 / 2] F#4
 *  Note: G-code uses SQUARE brackets for grouping.
 *
 *  Implement an evaluator with TWO STACKS (values and operators):
 *    - numbers: 12, 0.5, 3.
 *    - variables: #1 .. #999 (reading an unset variable throws)
 *    - binary + - * / with normal precedence, left-associative
 *    - unary minus: "-#1", "2 * -3", "-[1 + 2]"
 *    - [ ] grouping
 *    - spaces anywhere
 *  execute("#n = expr") evaluates expr and stores the result in #n.
 *
 *  Throw std::runtime_error for: unbalanced brackets, division by zero,
 *  unknown character, missing operand ("1 +", "* 2"), unset variable.
 *
 *  EXAMPLES   (#1 = 4, #2 = 2.5)
 *    "[#1 + 2] * #2"    -> 15
 *    "#1 + 2 * #2"      -> 9
 *    "-#1 + 10"         -> 6
 *    "2 * -3"           -> -6
 *    "10 - 4 - 3"       -> 3        (left-associative)
 *    "[[1+2]*[3+4]]/7"  -> 3
 *    execute("#3 = #1 * #2")  -> #3 == 10
 *
 *  TARGET : O(n) single pass over the tokens
 * =============================================================================
 */

#include <cctype>
#include <cmath>
#include <iostream>
#include <map>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

class VariableTable {
public:
    void set(int index, double value) { vars_[index] = value; }

    double get(int index) const {
        auto it = vars_.find(index);
        if (it == vars_.end()) throw std::runtime_error("#" + std::to_string(index) + " is unset");
        return it->second;
    }

private:
    std::map<int, double> vars_;
};

struct Token {
    enum class Type { Number, Operator, LBracket, RBracket };
    Type type;
    double value = 0.0;   // for Number (variables are resolved while tokenizing)
    char op = '\0';       // '+', '-', '*', '/', or 'u' for unary minus
};

class MacroEvaluator {
public:
    explicit MacroEvaluator(VariableTable& vars) : vars_(vars) {}

    double evaluate(const std::string& expr) const {
        std::vector<Token> tokens = tokenize(expr);
        std::stack<double> values;
        std::stack<char> ops;          // operators and '[' markers
        // TODO: shunting-yard
        //   Number   -> push to values
        //   '['      -> push to ops
        //   ']'      -> reduce until '[' (throw if none), pop the '['
        //   operator -> while top of ops has higher precedence (or equal and
        //               left-associative) reduce; then push the operator
        //   end      -> reduce everything (a leftover '[' is an error)
        //   result   -> exactly one value must remain
        (void)tokens;
        (void)values;
        (void)ops;
        return 0.0;
    }

    void execute(const std::string& statement) {
        // TODO: split at '=', parse "#n" on the left, evaluate the right side
        (void)statement;
    }

private:
    // A '-' is UNARY when it is the first token, or follows an operator or '['.
    std::vector<Token> tokenize(const std::string& expr) const {
        // TODO: numbers (digits and '.'), "#<digits>" -> Number via vars_.get,
        //       operators, brackets; throw on anything else
        (void)expr;
        return {};
    }

    static int precedence(char op) {
        switch (op) {
            case '+': case '-': return 1;
            case '*': case '/': return 2;
            case 'u':           return 3;   // unary minus binds tightest
            default:            return 0;   // '['
        }
    }

    static bool isRightAssociative(char op) { return op == 'u'; }

    // Pop one operator and its operand(s), push the result.
    static void reduce(std::stack<double>& values, std::stack<char>& ops) {
        // TODO: 'u' needs one operand, the rest need two (throw if missing);
        //       division by zero throws
        (void)values;
        (void)ops;
    }

    VariableTable& vars_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }
static bool throws(const MacroEvaluator& e, const std::string& expr) {
    try { e.evaluate(expr); } catch (const std::runtime_error&) { return true; }
    return false;
}

int main() {
    VariableTable vars;
    vars.set(1, 4.0);
    vars.set(2, 2.5);
    MacroEvaluator e(vars);

    check(near(e.evaluate("[#1 + 2] * #2"), 15.0), "brackets");
    check(near(e.evaluate("#1 + 2 * #2"), 9.0), "precedence");
    check(near(e.evaluate("-#1 + 10"), 6.0), "leading unary minus");
    check(near(e.evaluate("2 * -3"), -6.0), "unary after operator");
    check(near(e.evaluate("-[1 + 2]"), -3.0), "unary before bracket");
    check(near(e.evaluate("10 - 4 - 3"), 3.0), "left associative minus");
    check(near(e.evaluate("16 / 4 / 2"), 2.0), "left associative divide");
    check(near(e.evaluate("[[1+2]*[3+4]]/7"), 3.0), "nested brackets");

    e.execute("#3 = #1 * #2");
    check(near(vars.get(1) * vars.get(2), 10.0) && near(e.evaluate("#3"), 10.0), "assignment");

    check(throws(e, "[1 + 2"), "unclosed bracket");
    check(throws(e, "1 + 2]"), "stray closing bracket");
    check(throws(e, "1 / 0"), "division by zero");
    check(throws(e, "#50 + 1"), "unset variable");
    check(throws(e, "1 +"), "missing operand");
    check(throws(e, "1 $ 2"), "unknown character");
    return 0;
}
