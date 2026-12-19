/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 03 : Trajectory Cursor (BST Iterator)
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A trajectory is stored as a BST of (time -> setpoint). The executor walks
 *  it in time order, but it must be able to START anywhere (resume after a
 *  pause at time t) and it may only use O(h) memory - copying the whole
 *  trajectory into a vector is not allowed on the controller.
 *
 *  Implement:
 *    TrajectoryBST::insert(t, setpoint)     keys are unique (replace on repeat)
 *    TrajectoryBST::cursor()                cursor at the earliest point
 *    TrajectoryBST::cursorFrom(t)           cursor at the first point with
 *                                           time >= t
 *    Cursor::hasNext()                      does not move the cursor
 *    Cursor::next() -> (time, setpoint)     throws std::out_of_range when done
 *
 *  The cursor keeps an explicit STACK of nodes whose left part has been
 *  visited but which themselves have not been returned yet - the iterative
 *  in-order traversal, paused between calls. (The plain iterator is
 *  LeetCode 173, BST Iterator.)
 *
 *  EXAMPLE
 *    insert times 5, 3, 8, 1, 4, 7, 9   (setpoint = 10 * time)
 *    cursor()        -> 1, 3, 4, 5, 7, 8, 9
 *    cursorFrom(4.5) -> 5, 7, 8, 9
 *    cursorFrom(10)  -> nothing
 *
 *  TARGET : next() amortised O(1), O(h) memory per cursor,
 *           cursorFrom O(h)
 * =============================================================================
 */

#include <iostream>
#include <memory>
#include <stack>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class TrajectoryBST {
private:
    struct Node {
        double time;
        double setpoint;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node(double t, double s) : time(t), setpoint(s) {}
    };

public:
    class Cursor {
    public:
        bool hasNext() const {
            // TODO
            return false;
        }

        std::pair<double, double> next() {
            // TODO: pop the top node; then push the left spine of its right child
            throw std::out_of_range("not implemented");
        }

    private:
        friend class TrajectoryBST;
        Cursor() = default;

        void pushLeftSpine(const Node* n) {
            // TODO: push n, n->left, n->left->left, ...
            (void)n;
        }

        std::stack<const Node*> stack_;
    };

    void insert(double t, double setpoint) {
        // TODO
        (void)t;
        (void)setpoint;
    }

    Cursor cursor() const {
        Cursor c;
        c.pushLeftSpine(root_.get());
        return c;
    }

    Cursor cursorFrom(double t) const {
        Cursor c;
        // TODO: walk from the root: if node->time >= t push it and go LEFT
        //       (it may still have earlier candidates >= t), else go RIGHT
        (void)t;
        return c;
    }

private:
    std::unique_ptr<Node> root_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

static std::vector<double> drainTimes(TrajectoryBST::Cursor c) {
    std::vector<double> times;
    while (c.hasNext()) times.push_back(c.next().first);
    return times;
}

int main() {
    TrajectoryBST traj;
    for (double t : {5.0, 3.0, 8.0, 1.0, 4.0, 7.0, 9.0}) traj.insert(t, 10.0 * t);

    check(drainTimes(traj.cursor()) == std::vector<double>{1, 3, 4, 5, 7, 8, 9}, "full traversal");
    check(drainTimes(traj.cursorFrom(4.5)) == std::vector<double>{5, 7, 8, 9}, "resume mid-way");
    check(drainTimes(traj.cursorFrom(0)).size() == 7, "resume before start");
    check(drainTimes(traj.cursorFrom(7)) == std::vector<double>{7, 8, 9}, "resume at exact key");
    check(drainTimes(traj.cursorFrom(10)).empty(), "resume after end");

    auto c = traj.cursor();
    bool stable = c.hasNext() && c.hasNext();
    std::pair<double, double> first{0.0, 0.0};
    if (stable) first = c.next();
    check(stable && first.first == 1.0 && first.second == 10.0, "hasNext does not advance");

    TrajectoryBST empty;
    auto e = empty.cursor();
    bool threw = false;
    try { e.next(); } catch (const std::out_of_range&) { threw = true; }
    check(!e.hasNext() && threw, "empty trajectory");
    return 0;
}
