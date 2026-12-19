/*
 * =============================================================================
 *  005_Queue / Problem 02 : Motion Command Buffer with Junction Look-Ahead
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A CNC / 3D-printer controller receives linear moves from the host faster
 *  than it can execute them, so moves wait in a bounded FIFO buffer. Before
 *  executing, the planner looks ahead through the buffer to decide how fast
 *  it may pass each JUNCTION (the corner between move k and move k+1):
 *
 *    deviation = angle between the two move directions, in degrees [0, 180]
 *    deviation == 0         -> junction speed = min(feed_k, feed_k+1)
 *    deviation >= 90        -> junction speed = 0 (full stop)
 *    otherwise              -> min(feed_k, feed_k+1) * (1 - deviation / 90)
 *    the LAST queued move   -> exit speed 0 (nothing known after it)
 *
 *  Implement MotionCommandBuffer:
 *    push(cmd)              false (and nothing queued) when the buffer is full
 *    pop()                  remove + return the oldest move; the machine is
 *                           now at that move's target (update the position)
 *    peek(), size(), full()
 *    emergencyFlush()       drop all queued moves, return how many were dropped
 *    plannedExitSpeeds()    junction speed at the END of every queued move,
 *                           oldest first, computed from the current position
 *
 *  Note: std::queue is an ADAPTER that hides iteration. Look-ahead needs to
 *  iterate, so the buffer stores a std::deque directly.
 *
 *  EXAMPLE (start at (0,0), capacity 4)
 *    push 1 -> (10,0)  F100
 *    push 2 -> (20,0)  F50     straight            -> junction 50
 *    push 3 -> (20,10) F80     90 deg turn         -> junction 0
 *    push 4 -> (30,20) F80     45 deg turn         -> junction 40
 *    plannedExitSpeeds() = [50, 0, 40, 0]
 *    push 5 -> false (full)
 *    pop() -> move 1, position (10,0), plannedExitSpeeds() = [0, 40, 0]
 *
 *  TARGET : O(1) push/pop, O(n) look-ahead
 * =============================================================================
 */

#include <cmath>
#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct MoveCommand {
    int id = 0;
    double x = 0.0;      // target position
    double y = 0.0;
    double feed = 0.0;   // requested speed, mm/s
};

class MotionCommandBuffer {
public:
    explicit MotionCommandBuffer(std::size_t capacity) : capacity_(capacity) {}

    bool push(const MoveCommand& cmd) {
        // TODO
        (void)cmd;
        return false;
    }

    std::optional<MoveCommand> pop() {
        // TODO: also update posX_/posY_
        return std::nullopt;
    }

    std::optional<MoveCommand> peek() const {
        // TODO
        return std::nullopt;
    }

    std::size_t emergencyFlush() {
        // TODO
        return 0;
    }

    std::vector<double> plannedExitSpeeds() const {
        // TODO: walk the deque keeping the start point of each move;
        //       use deviationDeg() for each neighbouring pair
        return {};
    }

    std::size_t size() const { return queue_.size(); }
    bool full() const { return queue_.size() >= capacity_; }

private:
    // Angle in degrees between direction (ax, ay) and direction (bx, by).
    static double deviationDeg(double ax, double ay, double bx, double by) {
        const double kPi = std::acos(-1.0);
        double na = std::hypot(ax, ay), nb = std::hypot(bx, by);
        if (na == 0.0 || nb == 0.0) return 180.0;   // zero-length move: stop
        double c = (ax * bx + ay * by) / (na * nb);
        c = std::fmax(-1.0, std::fmin(1.0, c));
        return std::acos(c) * 180.0 / kPi;
    }

    std::size_t capacity_;
    std::deque<MoveCommand> queue_;
    double posX_ = 0.0;
    double posY_ = 0.0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (std::fabs(a[i] - b[i]) > 1e-6) return false;
    return true;
}

int main() {
    MotionCommandBuffer buf(4);
    check(buf.push({1, 10, 0, 100}), "push 1");
    check(buf.push({2, 20, 0, 50}), "push 2");
    check(buf.push({3, 20, 10, 80}), "push 3");
    check(buf.push({4, 30, 20, 80}), "push 4");
    check(buf.full() && !buf.push({5, 0, 0, 10}), "rejects when full");
    check(near(buf.plannedExitSpeeds(), {50, 0, 40, 0}), "look-ahead junction speeds");

    auto first = buf.pop();
    check(first && first->id == 1, "FIFO order");
    check(near(buf.plannedExitSpeeds(), {0, 40, 0}), "look-ahead from new position");
    auto next = buf.peek();
    check(next && next->id == 2 && buf.size() == 3, "peek does not remove");

    check(buf.emergencyFlush() == 3 && buf.size() == 0, "emergency flush");
    check(!buf.pop() && buf.plannedExitSpeeds().empty(), "empty after flush");
    return 0;
}
