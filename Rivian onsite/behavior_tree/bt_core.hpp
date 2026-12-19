#pragma once
#include <functional> // std::function to plug lambdas into leaf nodes
#include <memory>     // std::unique_ptr owns child nodes
#include <string>     // node names for logging
#include <vector>     // list of children in composite nodes

namespace bt {

// Every node returns one of these when ticked
enum class Status { Success, Failure, Running };

// ---------------------------------------------------------------------------
// Base node: a tree is just nodes that can be "ticked"
// ---------------------------------------------------------------------------
class Node {
public:
    explicit Node(std::string name) : name_(std::move(name)) {} // every node has a name
    virtual ~Node() = default;                                  // safe polymorphic delete
    virtual Status tick() = 0;                                  // do one step of work, report status
    const std::string& name() const { return name_; }
protected:
    std::string name_;
};
using NodePtr = std::unique_ptr<Node>;                          // parents own their children

// ---------------------------------------------------------------------------
// LEAF 1 - Condition: asks a yes/no question, never "Running"
// ---------------------------------------------------------------------------
class Condition : public Node {
public:
    Condition(std::string name, std::function<bool()> check)
        : Node(std::move(name)), check_(std::move(check)) {}
    Status tick() override {
        return check_() ? Status::Success : Status::Failure;    // true -> Success, false -> Failure
    }
private:
    std::function<bool()> check_;                               // the question (lambda)
};

// ---------------------------------------------------------------------------
// LEAF 2 - Action: does something to the vehicle, may take many ticks (Running)
// ---------------------------------------------------------------------------
class Action : public Node {
public:
    Action(std::string name, std::function<Status()> act)
        : Node(std::move(name)), act_(std::move(act)) {}
    Status tick() override { return act_(); }                   // run the command, return its status
private:
    std::function<Status()> act_;                               // the command (lambda)
};

// ---------------------------------------------------------------------------
// COMPOSITE 1 - Sequence ("->"): run children in order, logical AND
//   first child that is Failure/Running stops the sequence and is returned
// ---------------------------------------------------------------------------
class Sequence : public Node {
public:
    Sequence(std::string name, std::vector<NodePtr> kids)
        : Node(std::move(name)), children_(std::move(kids)) {}
    Status tick() override {
        for (auto& child : children_) {                         // left to right
            Status s = child->tick();                           // tick the child
            if (s != Status::Success) return s;                 // Failure or Running -> stop here
        }
        return Status::Success;                                 // every child succeeded
    }
private:
    std::vector<NodePtr> children_;
};

// ---------------------------------------------------------------------------
// COMPOSITE 2 - Fallback / Selector ("?"): try children in priority order, logical OR
//   first child that is Success/Running wins and is returned
// ---------------------------------------------------------------------------
class Fallback : public Node {
public:
    Fallback(std::string name, std::vector<NodePtr> kids)
        : Node(std::move(name)), children_(std::move(kids)) {}
    Status tick() override {
        for (auto& child : children_) {                         // highest priority first
            Status s = child->tick();                           // tick the child
            if (s != Status::Failure) return s;                 // Success or Running -> this one wins
        }
        return Status::Failure;                                 // every option failed
    }
private:
    std::vector<NodePtr> children_;
};

// ---------------------------------------------------------------------------
// Small helpers so the tree reads like a diagram in main.cpp
// ---------------------------------------------------------------------------
template <typename... Kids>
std::vector<NodePtr> children(Kids&&... k) {                    // build a vector of move-only children
    std::vector<NodePtr> v;
    (v.push_back(std::forward<Kids>(k)), ...);                  // C++17 fold: push each child
    return v;
}
inline NodePtr seq(std::string n, std::vector<NodePtr> k)  { return std::make_unique<Sequence>(std::move(n), std::move(k)); }
inline NodePtr sel(std::string n, std::vector<NodePtr> k)  { return std::make_unique<Fallback>(std::move(n), std::move(k)); }
inline NodePtr cond(std::string n, std::function<bool()> f) { return std::make_unique<Condition>(std::move(n), std::move(f)); }
inline NodePtr act(std::string n, std::function<Status()> f){ return std::make_unique<Action>(std::move(n), std::move(f)); }

} // namespace bt
