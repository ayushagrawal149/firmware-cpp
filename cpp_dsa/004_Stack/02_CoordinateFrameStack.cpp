/*
 * =============================================================================
 *  004_Stack / Problem 02 : Coordinate Frame Stack (Kinematic Chain)
 *  Source : Motion Planning / Kinematics (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A mobile manipulator describes every part relative to its parent:
 *      world -> robot base -> arm mount -> gripper
 *  Walking down such a chain is naturally a STACK of frames: entering a child
 *  frame pushes its transform (composed with everything above it); leaving
 *  it pops. The top of the stack is always "child-frame -> world".
 *
 *  Part A - Transform2D (planar rigid transform: translation x, y + rotation theta)
 *    compose  : (A * B) means "apply B, then A" -
 *               x = A.x + cos(A.t) * B.x - sin(A.t) * B.y
 *               y = A.y + sin(A.t) * B.x + cos(A.t) * B.y
 *               t = A.t + B.t
 *    apply(p) : transform a point
 *    inverse(): the transform that undoes this one
 *
 *  Part B - FrameStack
 *    starts with the identity (world) frame, which can never be popped
 *    push(local)  new top = top * local
 *    pop()        throw std::logic_error if only the world frame is left
 *    toWorld(p)   point expressed in the current frame -> world
 *    toLocal(p)   world point -> current frame
 *    depth()      number of frames including world
 *
 *  EXAMPLE
 *    push base    (2.0, 1.0, +90 deg)
 *    push mount   (0.5, 0.0,   0 deg)     mount origin in world = (2.0, 1.5)
 *    push gripper (0.3, 0.0, -90 deg)     gripper origin in world = (2.0, 1.8)
 *    toWorld((1,0)) in gripper frame -> (3.0, 1.8)
 *    pop -> toWorld((1,0)) in mount frame -> (2.0, 2.5)
 *    toLocal((2.0, 2.5)) in mount frame  -> (1.0, 0.0)
 *
 *  TARGET : O(1) push/pop/transform
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Point2D {
    double x = 0.0;
    double y = 0.0;
};

class Transform2D {
public:
    Transform2D() = default;
    Transform2D(double x, double y, double theta) : x_(x), y_(y), theta_(theta) {}

    Transform2D operator*(const Transform2D& rhs) const {
        // TODO: compose using the formulas in the description
        (void)rhs;
        return {};
    }

    Point2D apply(const Point2D& p) const {
        // TODO
        (void)p;
        return {};
    }

    Transform2D inverse() const {
        // TODO: theta' = -theta, translation = -(R^T * t)
        return {};
    }

    double x() const { return x_; }
    double y() const { return y_; }
    double theta() const { return theta_; }

private:
    double x_ = 0.0;
    double y_ = 0.0;
    double theta_ = 0.0;
};

class FrameStack {
public:
    FrameStack() { stack_.push_back(Transform2D{}); }   // world frame

    void push(const Transform2D& local) {
        // TODO
        (void)local;
    }

    void pop() {
        // TODO: never pop the world frame
    }

    const Transform2D& current() const { return stack_.back(); }

    Point2D toWorld(const Point2D& pLocal) const {
        // TODO
        (void)pLocal;
        return {};
    }

    Point2D toLocal(const Point2D& pWorld) const {
        // TODO
        (void)pWorld;
        return {};
    }

    std::size_t depth() const { return stack_.size(); }

private:
    std::vector<Transform2D> stack_;   // std::vector used as a stack (back = top)
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(const Point2D& p, double x, double y) {
    return std::fabs(p.x - x) < 1e-9 && std::fabs(p.y - y) < 1e-9;
}

int main() {
    const double deg = std::acos(-1.0) / 180.0;
    FrameStack fs;
    fs.push({2.0, 1.0, 90 * deg});
    fs.push({0.5, 0.0, 0.0});
    check(near(fs.toWorld({0, 0}), 2.0, 1.5), "mount origin");
    fs.push({0.3, 0.0, -90 * deg});
    check(fs.depth() == 4, "depth with world");
    check(near(fs.toWorld({0, 0}), 2.0, 1.8), "gripper origin");
    check(near(fs.toWorld({1, 0}), 3.0, 1.8), "gripper x-axis point");

    fs.pop();
    check(near(fs.toWorld({1, 0}), 2.0, 2.5), "back in mount frame");
    check(near(fs.toLocal({2.0, 2.5}), 1.0, 0.0), "world -> local");

    Transform2D t(1.0, -2.0, 30 * deg);
    Transform2D id = t * t.inverse();
    check(std::fabs(id.x()) < 1e-9 && std::fabs(id.y()) < 1e-9 && std::fabs(id.theta()) < 1e-9,
          "t * t^-1 == identity");

    fs.pop();
    fs.pop();
    bool threw = false;
    try { fs.pop(); } catch (const std::logic_error&) { threw = true; }
    check(threw && fs.depth() == 1, "world frame cannot be popped");
    return 0;
}
