/*
 * =============================================================================
 *  009_BinaryTree / Problem 03 : Motion-Constraint Expression Tree
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A trajectory planner lets engineers configure speed limits as formulas:
 *        v_limit = min(v_max, a_max * t + v0)
 *  The formula is stored as a binary EXPRESSION TREE: leaves are constants or
 *  variables, internal nodes are binary operators. Polymorphism replaces a
 *  big switch: every node type knows how to evaluate, print, clone and
 *  simplify itself.
 *
 *  Implement the node hierarchy:
 *    ExprNode (abstract)
 *      Constant(value)
 *      Variable(name)
 *      BinaryOp(op, lhs, rhs)       op in { +, -, *, /, min, max }
 *
 *    evaluate(env)        Variable reads env.at(name) (throws std::out_of_range
 *                         if missing); "/" by zero throws std::domain_error
 *    toString()           Constant -> value via ostringstream (2 -> "2")
 *                         Variable -> name
 *                         + - * /  -> "(" lhs " op " rhs ")"
 *                         min/max  -> "min(" lhs ", " rhs ")"
 *    clone()              deep copy
 *    simplified()         returns a NEW tree where every subtree without
 *                         variables is folded into one Constant
 *    collectVariables(s)  insert every variable name into s
 *
 *  EXAMPLE
 *    expr = min(v_max, ((a_max * t) + v0))
 *    env  = {v_max: 2, a_max: 0.5, t: 3, v0: 0.2}  ->  evaluate = 1.7
 *    simplified((2 * 3) + x)        -> "(6 + x)"
 *    simplified(max(1, 4) * 2)      -> "8"
 *
 *  TARGET : O(n) for every operation
 * =============================================================================
 */

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

using Env = std::unordered_map<std::string, double>;

class ExprNode {
public:
    virtual ~ExprNode() = default;
    virtual double evaluate(const Env& env) const = 0;
    virtual std::string toString() const = 0;
    virtual std::unique_ptr<ExprNode> clone() const = 0;
    virtual std::unique_ptr<ExprNode> simplified() const = 0;
    virtual void collectVariables(std::set<std::string>& out) const = 0;
};

class Constant : public ExprNode {
public:
    explicit Constant(double v) : value_(v) {}
    double value() const { return value_; }

    double evaluate(const Env&) const override {
        // TODO
        return 0.0;
    }
    std::string toString() const override {
        // TODO: std::ostringstream
        return "";
    }
    std::unique_ptr<ExprNode> clone() const override {
        // TODO
        return nullptr;
    }
    std::unique_ptr<ExprNode> simplified() const override {
        // TODO: a constant is already simple
        return nullptr;
    }
    void collectVariables(std::set<std::string>&) const override {}

private:
    double value_;
};

class Variable : public ExprNode {
public:
    explicit Variable(std::string name) : name_(std::move(name)) {}

    double evaluate(const Env& env) const override {
        // TODO
        (void)env;
        return 0.0;
    }
    std::string toString() const override { return name_; }
    std::unique_ptr<ExprNode> clone() const override {
        // TODO
        return nullptr;
    }
    std::unique_ptr<ExprNode> simplified() const override {
        // TODO
        return nullptr;
    }
    void collectVariables(std::set<std::string>& out) const override {
        // TODO
        (void)out;
    }

private:
    std::string name_;
};

enum class Op { Add, Sub, Mul, Div, Min, Max };

class BinaryOp : public ExprNode {
public:
    BinaryOp(Op op, std::unique_ptr<ExprNode> lhs, std::unique_ptr<ExprNode> rhs)
        : op_(op), lhs_(std::move(lhs)), rhs_(std::move(rhs)) {}

    double evaluate(const Env& env) const override {
        // TODO: evaluate both children, then apply(op_, l, r)
        (void)env;
        return 0.0;
    }
    std::string toString() const override {
        // TODO: infix with parentheses, or function style for min/max
        return "";
    }
    std::unique_ptr<ExprNode> clone() const override {
        // TODO: deep copy both children
        return nullptr;
    }
    std::unique_ptr<ExprNode> simplified() const override {
        // TODO: simplify both children; if BOTH are Constant (dynamic_cast),
        //       return a Constant with the folded value; otherwise a new
        //       BinaryOp of the simplified children
        return nullptr;
    }
    void collectVariables(std::set<std::string>& out) const override {
        // TODO
        (void)out;
    }

private:
    static double apply(Op op, double l, double r) {
        // TODO: division by zero -> throw std::domain_error
        (void)op;
        (void)l;
        (void)r;
        return 0.0;
    }

    Op op_;
    std::unique_ptr<ExprNode> lhs_;
    std::unique_ptr<ExprNode> rhs_;
};

// Small factory helpers so expressions read naturally in tests.
inline std::unique_ptr<ExprNode> num(double v) { return std::make_unique<Constant>(v); }
inline std::unique_ptr<ExprNode> var(const std::string& n) { return std::make_unique<Variable>(n); }
inline std::unique_ptr<ExprNode> bin(Op op, std::unique_ptr<ExprNode> a, std::unique_ptr<ExprNode> b) {
    return std::make_unique<BinaryOp>(op, std::move(a), std::move(b));
}

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    auto expr = bin(Op::Min, var("v_max"),
                    bin(Op::Add, bin(Op::Mul, var("a_max"), var("t")), var("v0")));
    Env env = {{"v_max", 2.0}, {"a_max", 0.5}, {"t", 3.0}, {"v0", 0.2}};

    check(near(expr->evaluate(env), 1.7), "evaluate");
    check(expr->toString() == "min(v_max, ((a_max * t) + v0))", "toString");

    std::set<std::string> vars;
    expr->collectVariables(vars);
    check(vars == std::set<std::string>{"a_max", "t", "v0", "v_max"}, "collect variables");

    auto copy = expr->clone();
    expr.reset();
    check(copy && near(copy->evaluate(env), 1.7), "clone is independent");

    bool missing = false;
    try { var("nope")->evaluate(env); } catch (const std::out_of_range&) { missing = true; }
    check(missing, "missing variable throws");

    bool divZero = false;
    try { bin(Op::Div, num(1), num(0))->evaluate(env); } catch (const std::domain_error&) { divZero = true; }
    check(divZero, "division by zero throws");

    auto s1 = bin(Op::Add, bin(Op::Mul, num(2), num(3)), var("x"))->simplified();
    check(s1 && s1->toString() == "(6 + x)", "constant folding keeps variables");
    auto s2 = bin(Op::Mul, bin(Op::Max, num(1), num(4)), num(2))->simplified();
    check(s2 && s2->toString() == "8" && dynamic_cast<Constant*>(s2.get()) != nullptr,
          "fully constant tree folds to one Constant");
    return 0;
}
