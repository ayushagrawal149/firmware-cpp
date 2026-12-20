/*
 * =============================================================================
 *  001_Array / Problem 02 : Trapezoidal Velocity Profile Generator
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A single-axis point-to-point move of `distance` (mm) must respect a maximum
 *  velocity vMax (mm/s) and a maximum acceleration aMax (mm/s^2). The standard
 *  answer is a trapezoidal velocity profile:
 *
 *      vel ^      ______________
 *          |     /              \
 *          |    /                \
 *          +---+----------------+---+--> t
 *           accel     cruise     decel
 *
 *  If the move is too short to ever reach vMax, the profile collapses into a
 *  TRIANGLE with peak velocity vPeak = sqrt(distance * aMax).
 *
 *  Implement the TrapezoidalProfile class so that it can:
 *    1. plan the phase durations (accel, cruise, decel) in the constructor,
 *    2. evaluate position / velocity / acceleration at any time t (closed form),
 *    3. generate an ARRAY of samples every dt seconds for the servo loop.
 *       The array must start at t = 0 and its last sample must be exactly at
 *       t = totalTime() with pos == distance and vel == 0.
 *
 *  EXAMPLE 1 (trapezoid)
 *    distance = 100, vMax = 50, aMax = 100
 *    tAccel = 0.5 s, dAccel = 12.5 mm, cruise distance = 75 mm -> 1.5 s
 *    totalTime = 2.5 s, sampleAt(1.25).pos = 50
 *  EXAMPLE 2 (triangle)
 *    distance = 10, vMax = 50, aMax = 100
 *    vPeak = sqrt(1000) = 31.62 mm/s, totalTime = 0.6325 s
 *
 *  CONSTRAINTS
 *    distance > 0, vMax > 0, aMax > 0, dt > 0
 *
 *  TARGET : O(1) planning, O(1) per sample, O(T/dt) for generate()
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct ProfileSample {
    double t   = 0.0;
    double pos = 0.0;
    double vel = 0.0;
    double acc = 0.0;
};

class TrapezoidalProfile {
public:
    TrapezoidalProfile(double distance, double vMax, double aMax)
        : distance_(distance), vMax_(vMax), aMax_(aMax) {
        if (distance <= 0 ||
            vMax_ <= 0 ||
        aMax_ <= 0) {
            throw std::invalid_argument("distance, vMax and aMax must be positive");
        }
        plan();
    }

    bool isTriangular() const {
        // TODO: true when the move never reaches vMax
        return (vMax_ > std::sqrt( distance_*aMax_ ));
    }

    double peakVelocity() const { return vPeak_; }

    double totalTime() const {
        // TODO: accel + cruise + decel durations
        return 2*tAccel_ + tCruise_;
    }

    ProfileSample sampleAt(double t) const {
        // TODO: clamp t to [0, totalTime()], then evaluate the phase t falls in.
        //       accel : pos = 0.5*a*t^2
        //       cruise: pos = dAccel + vPeak*(t - tAccel)
        //       decel : mirror of accel, measured back from the end
        const double T = totalTime(); //Use the function once, no need to use it again and again
        if (t < 0.0) return {t, 0.0, 0.0, 0.0};
        if (t >= T) return {T, distance_, 0.0, 0.0};
        if (t <= tAccel_) return {t, 0.5*aMax_*t*t, aMax_*t, aMax_};
        if (t >= tAccel_ + tCruise_ ) {
            const double r = T - t;
            return {t, distance_ - 0.5*aMax_*r*r, vPeak_ - aMax_*(tAccel_ - r), -aMax_};
        }      
        return {t, vPeak_*t - 0.5*vPeak_*vPeak_/aMax_, vPeak_, 0.0};
    }

    std::vector<ProfileSample> generate(double dt) const {
        // TODO: push sampleAt(k*dt) while k*dt < totalTime(), then push the
        //       exact final sample at totalTime().
        if (dt <= 0) throw std::invalid_argument("dt must be positive");

        // Nominal case
        const double T = totalTime();
        const double eps = 1e-9 * dt;
        std::vector<ProfileSample> samples;
        samples.reserve( static_cast<std::size_t>(T / dt) + 2);
        for (std::size_t i = 0; i*dt < T - eps; i++){
            samples.push_back( sampleAt(i*dt) );
        }
        samples.push_back( sampleAt(T) );
        return samples;
    }

private:
    void plan() {
        // TODO: compute vPeak_, tAccel_ and tCruise_.
        //       Hint: distance needed to reach vMax and stop again = vMax^2 / aMax
        if (isTriangular()){
            vPeak_ = std::sqrt(distance_*aMax_);
            tCruise_ = 0.0;
        }
        else {
            vPeak_ = vMax_; 
            tCruise_ = distance_/vPeak_ - vPeak_/aMax_; 
        }
        tAccel_ = vPeak_/aMax_;
    }

    double distance_;
    double vMax_;
    double aMax_;
    double vPeak_   = 0.0;
    double tAccel_  = 0.0;
    double tCruise_ = 0.0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b, double eps = 1e-3) { return std::fabs(a - b) < eps; }

int main() {
    TrapezoidalProfile trap(100.0, 50.0, 100.0);
    check(!trap.isTriangular(), "trapezoid detected");
    check(near(trap.totalTime(), 2.5), "trapezoid total time");
    check(near(trap.sampleAt(1.25).pos, 50.0), "midpoint position");
    check(near(trap.sampleAt(1.25).vel, 50.0), "cruise velocity");
    check(near(trap.sampleAt(0.25).acc, 100.0), "accel phase acceleration");

    auto samples = trap.generate(0.01);
    check(samples.size() == 251, "sample count");
    check(!samples.empty() && near(samples.back().pos, 100.0), "ends at target");
    check(!samples.empty() && near(samples.back().vel, 0.0), "ends at rest");
    bool withinLimit = !samples.empty();
    for (const auto& s : samples) withinLimit = withinLimit && s.vel <= 50.0 + 1e-9;
    check(withinLimit, "velocity never exceeds vMax");

    TrapezoidalProfile tri(10.0, 50.0, 100.0);
    check(tri.isTriangular(), "triangle detected");
    check(near(tri.peakVelocity(), 31.6228), "triangle peak velocity");
    check(near(tri.totalTime(), 0.63246), "triangle total time");
    return 0;
}
