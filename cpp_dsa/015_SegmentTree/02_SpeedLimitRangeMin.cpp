/*
 * =============================================================================
 *  015_SegmentTree / Problem 02 : Route Speed-Limit Range Minimum + Descent
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  An autonomous truck's route is split into N segments, each with a speed
 *  limit (km/h). Limits change while driving (road works, weather alerts).
 *  The speed planner asks:
 *    minLimit(i, j)        the lowest limit on segments i..j - the highest
 *                          constant speed allowed over that whole stretch
 *    setLimit(i, v)        a point update
 *    firstBelow(from, v)   the first segment index >= from whose limit is
 *                          STRICTLY below v (where the truck must have slowed
 *                          down by), or -1
 *
 *  firstBelow must NOT scan: descend the tree, skipping every subtree whose
 *  minimum is >= v. That "search by descending" trick is the second most
 *  important segment-tree technique after range queries.
 *
 *  EXAMPLE
 *    limits = [50, 50, 30, 50, 20, 50, 40]
 *    minLimit(0, 1) = 50    minLimit(1, 4) = 20    minLimit(5, 6) = 40
 *    setLimit(4, 45)
 *    minLimit(1, 4) = 30
 *    firstBelow(0, 35) = 2
 *    firstBelow(3, 45) = 6      (45 is not strictly below 45)
 *    firstBelow(0, 10) = -1
 *
 *  TARGET : O(log n) for every operation (firstBelow included)
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

class SpeedLimitTree {
public:
    explicit SpeedLimitTree(const std::vector<int>& limits)
        : n_(static_cast<int>(limits.size())), tree_(4 * limits.size() + 4, kInf) {
        if (n_ > 0) build(limits, 1, 0, n_ - 1);
    }

    int minLimit(int i, int j) const { return query(1, 0, n_ - 1, i, j); }

    void setLimit(int i, int v) { update(1, 0, n_ - 1, i, v); }

    int firstBelow(int from, int v) const {
        return from >= n_ ? -1 : firstBelow(1, 0, n_ - 1, from, v);
    }

private:
    static constexpr int kInf = std::numeric_limits<int>::max();

    void build(const std::vector<int>& a, int node, int lo, int hi) {
        // TODO: like 01, but combine with std::min
        (void)a;
        (void)node;
        (void)lo;
        (void)hi;
    }

    void update(int node, int lo, int hi, int i, int v) {
        // TODO
        (void)node;
        (void)lo;
        (void)hi;
        (void)i;
        (void)v;
    }

    int query(int node, int lo, int hi, int l, int r) const {
        // TODO: no overlap -> kInf
        (void)node;
        (void)lo;
        (void)hi;
        (void)l;
        (void)r;
        return kInf;
    }

    // First index in [max(lo, from), hi] with value < v, inside this node; -1 if none.
    int firstBelow(int node, int lo, int hi, int from, int v) const {
        // TODO:
        //   if hi < from or tree_[node] >= v   -> -1  (prune the whole subtree)
        //   if lo == hi                        -> lo
        //   try the left child; if it found something return it,
        //   otherwise return the right child's answer
        // Why is this O(log n) and not O(n)? (Hint: at most one partial path.)
        (void)node;
        (void)lo;
        (void)hi;
        (void)from;
        (void)v;
        return -2;
    }

    int n_;
    std::vector<int> tree_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    SpeedLimitTree t({50, 50, 30, 50, 20, 50, 40});
    check(t.minLimit(0, 1) == 50 && t.minLimit(1, 4) == 20 && t.minLimit(5, 6) == 40, "range minimum");
    t.setLimit(4, 45);
    check(t.minLimit(1, 4) == 30, "after point update");
    check(t.firstBelow(0, 35) == 2, "first segment below 35");
    check(t.firstBelow(3, 45) == 6, "strictly below");
    check(t.firstBelow(0, 10) == -1, "none below 10");
    check(t.firstBelow(6, 41) == 6 && t.firstBelow(7, 100) == -1, "edges of the range");

    std::mt19937 rng(7);
    const int n = 300;
    std::vector<int> ref(n);
    for (int& x : ref) x = 10 + static_cast<int>(rng() % 120);
    SpeedLimitTree st(ref);
    bool ok = true;
    for (int step = 0; step < 3000; ++step) {
        int i = static_cast<int>(rng() % n);
        int v = 10 + static_cast<int>(rng() % 120);
        if (step % 4 == 0) {
            ref[i] = v;
            st.setLimit(i, v);
        } else {
            int expected = -1;
            for (int k = i; k < n; ++k)
                if (ref[k] < v) { expected = k; break; }
            ok = ok && st.firstBelow(i, v) == expected;
        }
    }
    check(ok, "firstBelow matches brute force");
    return 0;
}
