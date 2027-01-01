/*
 * =============================================================================
 *  001_Array / Problem 05 : Odometry Distance Queries (Prefix Sums)
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A rover logs its wheel speed v[i] (m/s, negative when reversing) every dt
 *  seconds. The mission planner then fires thousands of queries:
 *
 *    displacement(i, j)    : signed distance covered over samples i..j
 *                            = dt * (v[i] + ... + v[j])
 *    pathLength(i, j)      : distance actually driven over samples i..j
 *                            = dt * (|v[i]| + ... + |v[j]|)
 *    firstIndexReaching(d) : smallest index k such that pathLength(0, k) >= d,
 *                            or -1 if the rover never drove that far
 *    append(v)             : a new sample arrives at runtime
 *
 *  Every query must be O(1) except firstIndexReaching, which must be
 *  O(log n). append must be amortised O(1).
 *
 *  Think about WHY binary search works on pathLength prefixes but would be
 *  wrong on displacement prefixes.
 *  My Answer: 
 *  For binary search you need an array arranged in ascending order. pathlength(0, k) is an accumulation of dt times absolute values of velocities. This means 
 * pathlength(0, k) <= pathlenth(0, k+1). This gives an array in ascending order to which binary search is applicable. Displacement on the other hand is neither 
 * increasing nor decreasing with respect to k. Hence, we cannot apply binary search for displacement.
 *
 *
 *  EXAMPLE  (dt = 0.5)
 *    v = [2, 2, -1, 3, 0, 1]
 *    displacement(0, 3)    = (2 + 2 - 1 + 3) * 0.5 = 3.0
 *    pathLength(0, 3)      = (2 + 2 + 1 + 3) * 0.5 = 4.0
 *    pathLength(4, 5)      = 0.5
 *    firstIndexReaching(4) = 3       (cumulative: 1.0, 2.0, 2.5, 4.0, ...)
 *    firstIndexReaching(10)= -1
 *
 *  CONSTRAINTS
 *    up to 10^6 samples, up to 10^6 queries, 0 <= i <= j < size()
 *
 *  TARGET : O(1) per range query, O(log n) per firstIndexReaching
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class OdometryLog
//       private:
//         double dt_;
//         std::vector<double> signedPrefix_;   // signedPrefix_[k] = sum v[0..k-1]
//         std::vector<double> absPrefix_;      // absPrefix_[k]    = sum |v[0..k-1]|
//       public:
//         explicit OdometryLog(double dt);
//         void   append(double v);
//         std::size_t size() const;
//         double displacement(std::size_t i, std::size_t j) const;
//         double pathLength(std::size_t i, std::size_t j) const;
//         long   firstIndexReaching(double d) const;
//
//  2. Store prefix arrays with a leading 0 (size n + 1). Then any range sum is
//     prefix[j + 1] - prefix[i] with no special case for i == 0.
//
//  3. absPrefix_ is non-decreasing, so std::lower_bound works on it.
//     Convert the iterator position back to a sample index carefully
//     (remember the leading 0 and the dt factor).
//
//  4. Validate ranges: throw std::out_of_range when j >= size() or i > j.
//
//  5. Bonus: add a constructor that takes an initial std::vector<double> of
//     speeds and builds both prefixes in one pass.
//
//  6. main(): run the example above, plus an empty log and a log containing
//     only zero speeds (firstIndexReaching(0.0) should be 0).
// ----------------------------------------------------------------------------

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <limits>
#include <string>

constexpr double kInf = std::numeric_limits<double>::infinity();
constexpr double kEps = 1e-9;
constexpr double kPi = 3.14159;

// Write your code below.
class OdometryLog {
private:
    double dt_;
    std::vector<double> signedPrefix_;
    std::vector<double> absPrefix_;

public: 
    explicit OdometryLog(double dt): dt_(dt), signedPrefix_{0.0}, absPrefix_{0.0} {
        if (!(dt > 0.0)){
            throw std::invalid_argument("Time step must be positive");
        }
    }

    void append(double v){
        signedPrefix_.push_back(signedPrefix_.back() + v*dt_);
        absPrefix_.push_back(absPrefix_.back() + std::abs(v)*dt_);
    }
    
    std::size_t size() const {
        return signedPrefix_.size() - 1;
    }

    double displacement(std::size_t i, std::size_t j) const {
        if (j < i || j >= size()) throw std::out_of_range("Invalid range");
        return signedPrefix_[j+1] - signedPrefix_[i];
    }

    double pathLength(std::size_t i, std::size_t j) const {
        if (j < i || j >= size()) throw std::out_of_range("Invalid range");
        return absPrefix_[j+1] - absPrefix_[i];
    }

    long firstIndexReaching(double d) const {
        const auto itr = std::lower_bound(absPrefix_.begin() + 1, absPrefix_.end(), d);
        const std::size_t idx = itr - absPrefix_.begin() - 1;
        if (idx == size()) return -1;
        return idx;
    }
    
};

// Supporting functions for tests
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

static bool near(double a, double b, double eps = kEps) {
    return (std::fabs(a-b) < eps);
}

int main() {
    double dt = 0.1;
    std::vector<double> V = {0.0, 0.1, 0.4, 0.6, 0.9, 1.1, 1.2, 1.2, 1.0, 0.8, 0.4};
    
    OdometryLog log(dt);
    for (const double& v: V) {
        log.append(v); 
    }
    
    check(near(log.displacement(0, 3), 0.11, kEps), "displacement(0, 3)");
    check(log.firstIndexReaching(10) == -1, "never reaches 10");
    
    bool threw = false;
    try {
        log.pathLength(0, 99);
        //throws  std::out_of_range
        std::cout << "not reached\n";
    }
    catch (const std::out_of_range& e) {
        std::cout << "error:" << e.what() << '\n';
        // the message passed to throw
        threw = true;
    }
    check (threw, "j out of range throws");
}


