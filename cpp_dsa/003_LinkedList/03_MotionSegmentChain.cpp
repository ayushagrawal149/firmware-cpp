/*
 * =============================================================================
 *  003_LinkedList / Problem 03 : Look-Ahead Motion Segment Chain
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  CAM software often emits thousands of tiny, collinear linear moves. A CNC
 *  look-ahead planner keeps upcoming moves in a DOUBLY linked list so it can
 *  walk forwards (to merge moves) and backwards (for the deceleration pass),
 *  and so that removing a move from the middle is O(1).
 *
 *  Implement SegmentChain:
 *    append(segment)
 *    mergeCollinear(tolRad)
 *        Merge segment B into its predecessor A when ALL of these hold:
 *          - A.end == B.start (within 1e-9)
 *          - A.feed == B.feed
 *          - the heading difference between A and B is <= tolRad
 *        Merging sets A.end = B.end and deletes B. Keep checking A against
 *        its NEW successor (merges cascade). Returns how many nodes were
 *        deleted.
 *    junctionAnglesDeg()
 *        For each pair of neighbouring segments, the absolute change of
 *        heading in degrees, in [0, 180]. Used to limit corner speed.
 *    forward() / backward()   segments head->tail / tail->head
 *
 *  EXAMPLE
 *    S1 (0,0)->(1,0) F100     S2 (1,0)->(2,0) F100     S3 (2,0)->(3,0) F50
 *    S4 (3,0)->(3,2) F50      S5 (3,2)->(3,5) F50
 *    mergeCollinear(1e-6) -> deletes 2 nodes:
 *      (0,0)->(2,0) F100,  (2,0)->(3,0) F50,  (3,0)->(3,5) F50
 *    junctionAnglesDeg()  -> [0, 90]
 *
 *  TARGET : O(n) for mergeCollinear, O(1) per node removal
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Point {
    double x = 0.0;
    double y = 0.0;
};

struct Segment {
    Point start;
    Point end;
    double feed = 0.0;

    double length() const { return std::hypot(end.x - start.x, end.y - start.y); }
    double heading() const { return std::atan2(end.y - start.y, end.x - start.x); }
};

class SegmentChain {
public:
    SegmentChain() = default;

    ~SegmentChain() {
        // TODO: free every node
    }

    SegmentChain(const SegmentChain&) = delete;
    SegmentChain& operator=(const SegmentChain&) = delete;

    void append(const Segment& s) {
        // TODO: link a new node after tail_
        (void)s;
    }

    std::size_t mergeCollinear(double tolRad) {
        // TODO: walk from head_; while the current node can absorb its next
        //       node, absorb it (eraseNode) and try again before advancing.
        (void)tolRad;
        return 0;
    }

    std::vector<double> junctionAnglesDeg() const {
        // TODO: use angleDiff() on neighbouring headings
        return {};
    }

    std::vector<Segment> forward() const {
        std::vector<Segment> out;
        for (Node* n = head_; n != nullptr; n = n->next) out.push_back(n->seg);
        return out;
    }

    std::vector<Segment> backward() const {
        std::vector<Segment> out;
        for (Node* n = tail_; n != nullptr; n = n->prev) out.push_back(n->seg);
        return out;
    }

    std::size_t size() const { return size_; }

private:
    struct Node {
        Segment seg;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    // Unlink n from the chain (fixing head_/tail_), then delete it.
    void eraseNode(Node* n) {
        // TODO
        (void)n;
    }

    static bool samePoint(const Point& a, const Point& b) {
        return std::fabs(a.x - b.x) < 1e-9 && std::fabs(a.y - b.y) < 1e-9;
    }

    // Smallest absolute difference between two angles, in [0, pi].
    static double angleDiff(double a, double b) {
        const double kPi = std::acos(-1.0);
        double d = std::fmod(std::fabs(a - b), 2.0 * kPi);
        return d > kPi ? 2.0 * kPi - d : d;
    }

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b, double eps = 1e-6) { return std::fabs(a - b) < eps; }

int main() {
    SegmentChain chain;
    chain.append({{0, 0}, {1, 0}, 100});
    chain.append({{1, 0}, {2, 0}, 100});
    chain.append({{2, 0}, {3, 0}, 50});
    chain.append({{3, 0}, {3, 2}, 50});
    chain.append({{3, 2}, {3, 5}, 50});
    check(chain.size() == 5, "append");

    check(chain.mergeCollinear(1e-6) == 2, "two nodes merged");
    auto f = chain.forward();
    check(f.size() == 3 && chain.size() == 3, "three segments left");
    check(f.size() == 3 && near(f[0].end.x, 2.0) && near(f[0].feed, 100), "first merge");
    check(f.size() == 3 && near(f[2].start.y, 0.0) && near(f[2].end.y, 5.0), "second merge");

    auto b = chain.backward();
    check(b.size() == 3 && near(b[0].end.y, 5.0) && near(b[2].start.x, 0.0),
          "prev pointers consistent");

    auto angles = chain.junctionAnglesDeg();
    check(angles.size() == 2 && near(angles[0], 0.0) && near(angles[1], 90.0), "junction angles");

    SegmentChain line;
    for (int i = 0; i < 4; ++i) line.append({{double(i), 0}, {double(i + 1), 0}, 10});
    check(line.mergeCollinear(1e-6) == 3 && line.size() == 1, "cascade to one segment");
    check(line.backward().size() == 1, "tail fixed after cascade");
    return 0;
}
