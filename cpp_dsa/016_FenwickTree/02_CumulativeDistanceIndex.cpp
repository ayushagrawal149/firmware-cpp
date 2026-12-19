/*
 * =============================================================================
 *  016_FenwickTree / Problem 02 : Path Arc-Length Index with Re-Measured Segments
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A path is a chain of N segments with lengths in MILLIMETRES (integers - no
 *  floating-point drift on the controller). Odometry corrections re-measure
 *  single segments while the robot drives. The path follower asks:
 *    distanceTo(i)    arc length at the START of segment i (sum of 0..i-1)
 *    totalLength()
 *    segmentAt(s)     index of the segment containing arc length s:
 *                     segment i covers [distanceTo(i), distanceTo(i+1)).
 *                     -1 if s < 0 or s >= totalLength()
 *    setLength(i, mm) a re-measurement (lengths are always > 0)
 *
 *  segmentAt must not binary-search over prefix sums (that would be
 *  O(log^2 n)). Use BINARY LIFTING on the Fenwick tree: walk powers of two
 *  from the highest down, moving forward while the accumulated sum stays
 *  <= s. O(log n).
 *
 *  EXAMPLE
 *    lengths = [2000, 3000, 1000, 4000]          total 10000
 *    distanceTo(3) = 6000
 *    segmentAt(0) = 0     segmentAt(1999) = 0    segmentAt(2000) = 1
 *    segmentAt(5500) = 2  segmentAt(9999) = 3    segmentAt(10000) = -1
 *    setLength(1, 1000)   -> starts 0, 2000, 3000, 4000; total 8000
 *    segmentAt(3500) = 2  segmentAt(4000) = 3
 *
 *  TARGET : O(log n) for every operation, O(n) build
 * =============================================================================
 */

#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

class CumulativeDistanceIndex {
public:
    explicit CumulativeDistanceIndex(const std::vector<long long>& lengthsMm)
        : n_(static_cast<int>(lengthsMm.size())), length_(lengthsMm), tree_(n_ + 1, 0) {
        // TODO: O(n) build - tree_[i] += length; then push into tree_[i + (i & -i)]
        //       (or O(n log n) with add() if you prefer a first version)
    }

    void setLength(int i, long long mm) {
        // TODO: validate; add the DIFFERENCE (mm - length_[i]) at position i+1
        (void)i;
        (void)mm;
    }

    long long distanceTo(int i) const {
        // TODO: prefix sum of the first i segments
        (void)i;
        return -1;
    }

    long long totalLength() const { return distanceTo(n_); }

    int segmentAt(long long s) const {
        // TODO: reject s < 0 or s >= total;
        //       pos = 0; for step = highest power of two <= n_ down to 1:
        //           if pos + step <= n_ and tree_[pos + step] <= s:
        //               pos += step; s -= tree_[pos]
        //       pos is now the number of segments that END at or before the
        //       original s -> that is exactly the 0-based answer
        (void)s;
        return -2;
    }

private:
    int n_;
    std::vector<long long> length_;   // current lengths, to compute differences
    std::vector<long long> tree_;     // 1-based Fenwick array
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    CumulativeDistanceIndex idx({2000, 3000, 1000, 4000});
    check(idx.totalLength() == 10000 && idx.distanceTo(3) == 6000 && idx.distanceTo(0) == 0,
          "prefix distances");
    check(idx.segmentAt(0) == 0 && idx.segmentAt(1999) == 0 && idx.segmentAt(2000) == 1,
          "segment boundaries");
    check(idx.segmentAt(5500) == 2 && idx.segmentAt(9999) == 3, "inner segments");
    check(idx.segmentAt(10000) == -1 && idx.segmentAt(-1) == -1, "outside the path");

    idx.setLength(1, 1000);
    check(idx.totalLength() == 8000, "total after re-measure");
    check(idx.segmentAt(3500) == 2 && idx.segmentAt(4000) == 3, "lookup after re-measure");

    // Randomised comparison against a linear scan.
    std::mt19937 rng(99);
    const int n = 77;
    std::vector<long long> len(n);
    for (auto& x : len) x = 1 + static_cast<long long>(rng() % 500);
    CumulativeDistanceIndex big(len);
    bool ok = true;
    for (int step = 0; step < 2000; ++step) {
        if (step % 5 == 0) {
            int i = static_cast<int>(rng() % n);
            len[i] = 1 + static_cast<long long>(rng() % 500);
            big.setLength(i, len[i]);
        } else {
            long long total = 0;
            for (auto x : len) total += x;
            long long s = static_cast<long long>(rng() % static_cast<unsigned long long>(total));
            int expected = 0;
            long long acc = 0;
            while (acc + len[expected] <= s) acc += len[expected++];
            ok = ok && big.segmentAt(s) == expected;
        }
    }
    check(ok, "binary lifting matches linear scan");
    return 0;
}
