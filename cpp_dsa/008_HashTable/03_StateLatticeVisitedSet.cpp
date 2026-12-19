/*
 * =============================================================================
 *  008_HashTable / Problem 03 : State-Lattice Visited Set (Custom Hash)
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Search-based planners for cars (Hybrid A*, state lattices) explore
 *  continuous poses (x, y, theta). To avoid re-expanding nearly identical
 *  poses, each pose is DISCRETISED into a cell (ix, iy, itheta) and the
 *  planner keeps, per discrete cell, the best (lowest) cost seen so far.
 *
 *  Implement StateLattice(xyResolution, thetaBins):
 *    discretize(pose)
 *        ix = floor(x / res), iy = floor(y / res)      (floor, not truncation!)
 *        theta is first wrapped into [0, 2*pi), then
 *        itheta = floor(theta / (2*pi / bins)), clamped to bins - 1
 *    tryInsert(pose, cost)
 *        true if the cell is new or cost is STRICTLY lower than the stored
 *        cost (then store it); false otherwise
 *    bestCost(pose)  stored cost of that pose's cell, or nullopt
 *    size()          number of distinct cells
 *
 *  Write operator== and a hash functor for DiscreteState so it can be the key
 *  of std::unordered_map.
 *
 *  EXAMPLE  (res 0.5, 8 theta bins = 45 degrees each)
 *    discretize(0.2, 0.3, 0)        -> (0, 0, 0)
 *    discretize(-0.2, 0.3, 0)       -> (-1, 0, 0)
 *    discretize(0, 0, -0.01)        -> itheta 7     (wrapped to 2*pi - 0.01)
 *    discretize(0, 0, 2*pi)         -> itheta 0
 *    tryInsert((0.1,0.1,0), 5) -> true;  tryInsert((0.2,0.2,0.1), 6) -> false
 *    tryInsert((0.3,0.4,0.2), 4) -> true (cheaper);  bestCost -> 4;  size 1
 *
 *  TARGET : O(1) average per operation
 * =============================================================================
 */

#include <cmath>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>

struct Pose {
    double x = 0.0;
    double y = 0.0;
    double theta = 0.0;
};

struct DiscreteState {
    int ix = 0;
    int iy = 0;
    int itheta = 0;

    bool operator==(const DiscreteState& o) const {
        // TODO
        (void)o;
        return false;
    }
};

struct DiscreteStateHash {
    std::size_t operator()(const DiscreteState& s) const noexcept {
        // TODO: combine the three ints (see 02_SpatialHashGrid for a combiner)
        (void)s;
        return 0;
    }
};

class StateLattice {
public:
    StateLattice(double xyResolution, int thetaBins)
        : res_(xyResolution), bins_(thetaBins) {}

    DiscreteState discretize(const Pose& p) const {
        // TODO: floor for x/y; wrap theta with std::fmod and fix negatives
        (void)p;
        return {};
    }

    bool tryInsert(const Pose& p, double cost) {
        // TODO: one hash lookup is enough - use find() or try_emplace()
        (void)p;
        (void)cost;
        return false;
    }

    std::optional<double> bestCost(const Pose& p) const {
        // TODO
        (void)p;
        return std::nullopt;
    }

    std::size_t size() const { return best_.size(); }

private:
    double res_;
    int bins_;
    std::unordered_map<DiscreteState, double, DiscreteStateHash> best_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool is(const DiscreteState& s, int ix, int iy, int it) {
    return s.ix == ix && s.iy == iy && s.itheta == it;
}

int main() {
    const double kTwoPi = 2.0 * std::acos(-1.0);
    StateLattice lat(0.5, 8);

    check(is(lat.discretize({0.2, 0.3, 0.0}), 0, 0, 0), "positive coords");
    check(is(lat.discretize({-0.2, 0.3, 0.0}), -1, 0, 0), "negative x uses floor");
    check(lat.discretize({0, 0, -0.01}).itheta == 7, "negative theta wraps");
    check(lat.discretize({0, 0, kTwoPi}).itheta == 0, "2*pi wraps to bin 0");
    check(lat.discretize({0, 0, 0.8}).itheta == 1, "0.8 rad is bin 1");
    check(lat.discretize({0, 0, kTwoPi - 1e-12}).itheta == 7, "just below 2*pi is bin 7");

    check(lat.tryInsert({0.1, 0.1, 0.0}, 5.0), "new cell");
    check(!lat.tryInsert({0.2, 0.2, 0.1}, 6.0), "same cell, not cheaper");
    check(lat.tryInsert({0.3, 0.4, 0.2}, 4.0), "same cell, cheaper");
    auto c = lat.bestCost({0.0, 0.0, 0.0});
    check(c && *c == 4.0 && lat.size() == 1, "best cost kept");
    check(lat.tryInsert({0.6, 0.1, 0.0}, 1.0) && lat.size() == 2, "neighbouring cell");
    check(!lat.bestCost({100, 100, 0}), "unknown cell");

    StateLattice many(1.0, 16);
    for (int x = 0; x < 100; ++x)
        for (int y = 0; y < 100; ++y) many.tryInsert({x + 0.5, y + 0.5, 0.0}, 1.0);
    check(many.size() == 10000, "10k distinct cells");
    return 0;
}
