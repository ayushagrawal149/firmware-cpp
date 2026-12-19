/*
 * =============================================================================
 *  015_SegmentTree / Problem 03 : Velocity Profile Editor (Lazy Propagation)
 *  Source : Motion Planning (Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A trajectory optimiser edits a velocity profile v[0..n-1] sampled along a
 *  path with RANGE operations, thousands of times per planning cycle:
 *    assign(l, r, x)   v[i] = x for l <= i <= r     (a speed zone)
 *    add(l, r, d)      v[i] += d for l <= i <= r    (a zone-wide offset)
 *    max(l, r), min(l, r)
 *
 *  Updating every element is O(n) per operation. LAZY PROPAGATION makes
 *  range updates O(log n): a node that is fully covered by an update stores
 *  a pending "tag" instead of updating its children, and pushes the tag down
 *  only when a later operation needs to go inside it.
 *
 *  Two kinds of tags must COMPOSE correctly:
 *    - an assign tag overrides everything older (it clears a pending add)
 *    - an add applied to a node that already has a pending assign simply
 *      increases the assigned value
 *  Represent a node's pending tag as: optional<long> assign; long add.
 *  Meaning: "first set to *assign (if present), then add `add`".
 *
 *  EXAMPLE  (n = 8, all 10)
 *    assign(2, 5, 4)   -> [10 10 4 4 4 4 10 10]
 *    add(0, 3, 1)      -> [11 11 5 5 4 4 10 10]
 *    max(0, 7) = 11   min(0, 7) = 4   max(2, 5) = 5   min(4, 7) = 4
 *    assign(0, 7, 0); add(3, 3, 7)   -> max(0, 7) = 7, min(0, 7) = 0
 *
 *  TARGET : O(log n) per operation
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

class VelocityProfileTree {
public:
    explicit VelocityProfileTree(const std::vector<long>& v)
        : n_(static_cast<int>(v.size())), nodes_(4 * v.size() + 4) {
        if (n_ > 0) build(v, 1, 0, n_ - 1);
    }

    void assign(int l, int r, long x) { assign(1, 0, n_ - 1, l, r, x); }
    void add(int l, int r, long d) { add(1, 0, n_ - 1, l, r, d); }
    long max(int l, int r) { return queryMax(1, 0, n_ - 1, l, r); }
    long min(int l, int r) { return queryMin(1, 0, n_ - 1, l, r); }

private:
    static constexpr long kNegInf = std::numeric_limits<long>::min();
    static constexpr long kPosInf = std::numeric_limits<long>::max();

    struct Node {
        long mx = 0;
        long mn = 0;
        std::optional<long> assignTag;   // pending "set to"
        long addTag = 0;                 // pending "then add"
    };

    void build(const std::vector<long>& v, int node, int lo, int hi) {
        // TODO
        (void)v;
        (void)node;
        (void)lo;
        (void)hi;
    }

    // Apply "set to x" to the whole node (values + tag), O(1).
    void applyAssign(int node, long x) {
        // TODO: mx = mn = x; assignTag = x; addTag = 0
        (void)node;
        (void)x;
    }

    // Apply "add d" to the whole node (values + tag), O(1).
    void applyAdd(int node, long d) {
        // TODO: mx += d; mn += d; if assignTag -> *assignTag += d, else addTag += d
        (void)node;
        (void)d;
    }

    // Move this node's pending tags to its two children, then clear them.
    void pushDown(int node) {
        // TODO: assign first (if any), then add (if non-zero)
        (void)node;
    }

    void pull(int node) {
        nodes_[node].mx = std::max(nodes_[2 * node].mx, nodes_[2 * node + 1].mx);
        nodes_[node].mn = std::min(nodes_[2 * node].mn, nodes_[2 * node + 1].mn);
    }

    void assign(int node, int lo, int hi, int l, int r, long x) {
        // TODO: no overlap -> return; full cover -> applyAssign and return;
        //       else pushDown, recurse both sides, pull
        (void)node;
        (void)lo;
        (void)hi;
        (void)l;
        (void)r;
        (void)x;
    }

    void add(int node, int lo, int hi, int l, int r, long d) {
        // TODO: same shape as assign
        (void)node;
        (void)lo;
        (void)hi;
        (void)l;
        (void)r;
        (void)d;
    }

    long queryMax(int node, int lo, int hi, int l, int r) {
        // TODO: no overlap -> kNegInf; full -> mx; else pushDown + recurse
        (void)node;
        (void)lo;
        (void)hi;
        (void)l;
        (void)r;
        return kNegInf;
    }

    long queryMin(int node, int lo, int hi, int l, int r) {
        // TODO
        (void)node;
        (void)lo;
        (void)hi;
        (void)l;
        (void)r;
        return kPosInf;
    }

    int n_;
    std::vector<Node> nodes_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    VelocityProfileTree t(std::vector<long>(8, 10));
    t.assign(2, 5, 4);
    t.add(0, 3, 1);
    check(t.max(0, 7) == 11 && t.min(0, 7) == 4, "whole range");
    check(t.max(2, 5) == 5 && t.min(4, 7) == 4, "sub ranges");
    t.assign(0, 7, 0);
    t.add(3, 3, 7);
    check(t.max(0, 7) == 7 && t.min(0, 7) == 0, "assign clears pending adds");
    check(t.max(3, 3) == 7 && t.max(4, 7) == 0, "single element");

    // Randomised comparison against a plain vector.
    std::mt19937 rng(2024);
    const int n = 200;
    std::vector<long> ref(n, 0);
    VelocityProfileTree st(ref);
    bool ok = true;
    for (int step = 0; step < 4000; ++step) {
        int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
        if (l > r) std::swap(l, r);
        long x = static_cast<long>(rng() % 201) - 100;
        switch (step % 4) {
            case 0:
                st.assign(l, r, x);
                for (int i = l; i <= r; ++i) ref[i] = x;
                break;
            case 1:
                st.add(l, r, x);
                for (int i = l; i <= r; ++i) ref[i] += x;
                break;
            case 2:
                ok = ok && st.max(l, r) == *std::max_element(ref.begin() + l, ref.begin() + r + 1);
                break;
            default:
                ok = ok && st.min(l, r) == *std::min_element(ref.begin() + l, ref.begin() + r + 1);
        }
    }
    check(ok, "4000 random operations match brute force");
    return 0;
}
