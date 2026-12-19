/*
 * =============================================================================
 *  010_BinarySearchTree / Problem 02 : Arc-Length Index of a Path (Hand-Made BST)
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A path-tracking controller asks "where is the reference point at arc
 *  length s?" hundreds of times per second, while the planner keeps inserting
 *  and deleting path samples. Store the samples in a BINARY SEARCH TREE keyed
 *  by arc length s (double) - written by hand, no std::map.
 *
 *  Implement ArcLengthIndex:
 *    insert(s, point)     replace the point if s already exists
 *    erase(s)             false if absent; for a node with two children,
 *                         replace it with its in-order SUCCESSOR
 *    floor(s)             largest key <= s     (nullopt if none)
 *    ceiling(s)           smallest key >= s    (nullopt if none)
 *    interpolate(s)       exact key -> its point; otherwise linear
 *                         interpolation between floor and ceiling;
 *                         nullopt outside the stored range
 *    keys()               in-order traversal
 *    size(), height()     height of an empty tree is 0
 *
 *  EXAMPLE
 *    insert 0:(0,0)  10:(10,0)  5:(5,0)  20:(10,10)  15:(10,5)
 *    keys = [0, 5, 10, 15, 20]
 *    floor(12) = 10   ceiling(12) = 15   floor(-1) = none   ceiling(25) = none
 *    interpolate(12.5) = (10, 2.5)
 *    erase(10)  -> keys [0, 5, 15, 20]; interpolate(12.5) = (8.75, 3.75)
 *
 *  TARGET : O(h) per operation (h = height). Which insertion order makes
 *           h = n? (Answer it - then see 08_AvlSpeedLimitMap for the fix.)
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

struct Point {
    double x = 0.0;
    double y = 0.0;
};

class ArcLengthIndex {
public:
    void insert(double s, const Point& p) {
        // TODO: iterative or recursive descent from root_
        (void)s;
        (void)p;
    }

    bool erase(double s) {
        // TODO: recursive helper eraseRec(root_, s) is easiest with unique_ptr&
        (void)s;
        return false;
    }

    std::optional<double> floor(double s) const {
        // TODO: walk down; when key <= s remember it and go right, else go left
        (void)s;
        return std::nullopt;
    }

    std::optional<double> ceiling(double s) const {
        // TODO: mirror image of floor
        (void)s;
        return std::nullopt;
    }

    std::optional<Point> interpolate(double s) const {
        // TODO: use floor/ceiling + find
        (void)s;
        return std::nullopt;
    }

    std::vector<double> keys() const {
        std::vector<double> out;
        inorder(root_.get(), out);
        return out;
    }

    std::size_t size() const { return size_; }

    int height() const {
        // TODO
        return -1;
    }

private:
    struct Node {
        double key;
        Point value;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node(double k, const Point& v) : key(k), value(v) {}
    };

    const Node* find(double s) const {
        // TODO
        (void)s;
        return nullptr;
    }

    static void inorder(const Node* n, std::vector<double>& out) {
        // TODO
        (void)n;
        (void)out;
    }

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(const std::optional<Point>& p, double x, double y) {
    return p && std::fabs(p->x - x) < 1e-9 && std::fabs(p->y - y) < 1e-9;
}

int main() {
    ArcLengthIndex idx;
    idx.insert(0, {0, 0});
    idx.insert(10, {10, 0});
    idx.insert(5, {5, 0});
    idx.insert(20, {10, 10});
    idx.insert(15, {10, 5});

    check(idx.keys() == std::vector<double>{0, 5, 10, 15, 20} && idx.size() == 5, "in-order keys");
    check(idx.height() == 4, "height of this insertion order");
    check(idx.floor(12) == 10.0 && idx.ceiling(12) == 15.0, "floor / ceiling");
    check(!idx.floor(-1) && !idx.ceiling(25), "outside the range");
    check(idx.floor(15) == 15.0 && idx.ceiling(15) == 15.0, "exact key");

    check(near(idx.interpolate(12.5), 10, 2.5), "interpolate");
    check(near(idx.interpolate(5), 5, 0), "interpolate at a key");
    check(!idx.interpolate(30), "interpolate outside");

    check(idx.erase(10), "erase node with two children");
    check(idx.keys() == std::vector<double>{0, 5, 15, 20}, "keys after erase");
    check(near(idx.interpolate(12.5), 8.75, 3.75), "interpolate across the gap");
    check(idx.erase(0) && idx.keys() == std::vector<double>{5, 15, 20}, "erase root");
    check(!idx.erase(42) && idx.size() == 3, "erase missing key");

    idx.insert(15, {0, 0});
    check(idx.size() == 3 && near(idx.interpolate(15), 0, 0), "insert replaces value");
    return 0;
}
