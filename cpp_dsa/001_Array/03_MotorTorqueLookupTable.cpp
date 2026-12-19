/*
 * =============================================================================
 *  001_Array / Problem 03 : Motor Torque-Speed Lookup Table
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  An electric motor can only produce its rated torque up to a base speed;
 *  above that the available torque falls off. Firmware stores this curve as two
 *  parallel arrays of breakpoints:
 *
 *      speedRpm  : 0     1000   2000   3000
 *      maxTorque : 10    10     6      2       (N*m)
 *
 *  1. LookupTable1D
 *     - Validate in the constructor: same length, at least 2 points, x values
 *       strictly increasing. Otherwise throw std::invalid_argument.
 *     - evaluate(x): linear interpolation between neighbouring breakpoints.
 *       Clamp to the first / last y value outside the table range.
 *     - Locate the segment with BINARY SEARCH (tables can have 1000+ points
 *       and evaluate() runs inside a 10 kHz current loop).
 *
 *  2. TorqueLimiter
 *     - The curve is symmetric for reverse rotation: use |speed|.
 *     - limit(speed, requested) returns requested torque clamped to
 *       [-maxTorque(|speed|), +maxTorque(|speed|)].
 *
 *  EXAMPLE
 *    evaluate(1500) = 8.0      evaluate(5000) = 2.0      evaluate(-10) = 10.0
 *    limit(2500,  5.0) = 4.0   limit(-2500, -5.0) = -4.0  limit(500, 3.0) = 3.0
 *
 *  TARGET : O(log n) per evaluate(), O(n) validation
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class LookupTable1D {
public:
    LookupTable1D(std::vector<double> xs, std::vector<double> ys)
        : xs_(std::move(xs)), ys_(std::move(ys)) {
        // TODO: validate sizes and strict monotonicity; throw std::invalid_argument
    }

    double evaluate(double x) const {
        // TODO: clamp below/above the table, otherwise interpolate inside
        //       the segment returned by findSegment(x).
        (void)x;
        return 0.0;
    }

    std::size_t size() const { return xs_.size(); }

private:
    // Returns i such that xs_[i] <= x < xs_[i + 1]. Assumes x is inside the table.
    std::size_t findSegment(double x) const {
        // TODO: binary search (std::upper_bound is allowed, but try writing it yourself)
        (void)x;
        return 0;
    }

    std::vector<double> xs_;
    std::vector<double> ys_;
};

class TorqueLimiter {
public:
    explicit TorqueLimiter(LookupTable1D curve) : curve_(std::move(curve)) {}

    double maxTorqueAt(double speedRpm) const {
        // TODO: use |speed|
        (void)speedRpm;
        return 0.0;
    }

    double limit(double speedRpm, double requestedTorque) const {
        // TODO: clamp requestedTorque into [-max, +max]
        (void)speedRpm;
        (void)requestedTorque;
        return 0.0;
    }

private:
    LookupTable1D curve_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) < eps; }

int main() {
    LookupTable1D curve({0, 1000, 2000, 3000}, {10, 10, 6, 2});
    check(near(curve.evaluate(1500), 8.0), "interpolate mid segment");
    check(near(curve.evaluate(2000), 6.0), "exact breakpoint");
    check(near(curve.evaluate(5000), 2.0), "clamp above range");
    check(near(curve.evaluate(-10), 10.0), "clamp below range");

    TorqueLimiter limiter(curve);
    check(near(limiter.limit(2500, 5.0), 4.0), "positive torque clamped");
    check(near(limiter.limit(-2500, -5.0), -4.0), "reverse rotation symmetric");
    check(near(limiter.limit(500, 3.0), 3.0), "request within limit untouched");

    bool threwSize = false, threwOrder = false;
    try { LookupTable1D bad({0, 1}, {1}); } catch (const std::invalid_argument&) { threwSize = true; }
    try { LookupTable1D bad({0, 2, 1}, {1, 2, 3}); } catch (const std::invalid_argument&) { threwOrder = true; }
    check(threwSize, "size mismatch rejected");
    check(threwOrder, "non-increasing breakpoints rejected");
    return 0;
}
