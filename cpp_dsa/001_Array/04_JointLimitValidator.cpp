/*
 * =============================================================================
 *  001_Array / Problem 04 : Joint Limit Validator for a Robot-Arm Trajectory
 *  Source : Motion Planning (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A trajectory for a J-joint robot arm arrives as a 2D array
 *  positions[k][j] (radians), sampled every dt seconds. Before it is executed
 *  the controller must validate it against per-joint limits:
 *      posMin[j] <= p <= posMax[j],   |v| <= vMax[j],   |a| <= aMax[j]
 *
 *  Use finite differences:
 *      v[k] = (p[k] - p[k-1]) / dt          defined for k >= 1
 *      a[k] = (v[k] - v[k-1]) / dt          defined for k >= 2
 *
 *  Implement:
 *    1. firstViolation(traj): the FIRST violation in sample order. At the same
 *       sample, check joints in ascending order, and for one joint check
 *       position, then velocity, then acceleration. Return nothing if clean.
 *    2. requiredTimeScale(traj): if the trajectory is slowed down by a factor
 *       s >= 1 (dt -> s*dt), velocities scale by 1/s and accelerations by
 *       1/s^2. Return the smallest s that fixes every velocity and
 *       acceleration violation (position violations cannot be fixed by
 *       slowing down - ignore them here).
 *
 *  EXAMPLE (one joint, dt = 0.1, posMin = -1, posMax = 1, vMax = 2.5, aMax = 15)
 *    positions  = [0.0, 0.1, 0.3, 0.6]
 *    velocities = [ - , 1.0, 2.0, 3.0]
 *    accels     = [ - ,  - , 10 , 10 ]
 *    firstViolation    -> sample 3, joint 0, VELOCITY (3.0 > 2.5)
 *    requiredTimeScale -> max(3.0/2.5, sqrt(10/15)) = 1.2
 *
 *  CONSTRAINTS
 *    1 <= J <= 7, 1 <= samples <= 10^5, all rows have length J
 *
 *  TARGET : O(samples * J) time, O(J) extra space (no full velocity arrays)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct JointLimits { double posMin, posMax, vMax, aMax; }; - done
//
//  2. enum class ViolationType { Position, Velocity, Acceleration }; - done
//
//  3. struct Violation { std::size_t sample; std::size_t joint;
//                        ViolationType type; double value; }; - done
//
//  4. class TrajectoryValidator - done
//       private:
//         std::vector<JointLimits> limits_;
//         double dt_;
//       public:
//         TrajectoryValidator(std::vector<JointLimits> limits, double dt);
//         std::optional<Violation> firstViolation(
//             const std::vector<std::vector<double>>& traj) const;
//         double requiredTimeScale(
//             const std::vector<std::vector<double>>& traj) const;
//
//  5. You only ever need the PREVIOUS velocity of each joint to get the
//     acceleration -> keep a std::vector<double> prevVel(J), not a full table.
//
//  6. requiredTimeScale: track worstVelRatio = max(|v|/vMax) and
//     worstAccRatio = max(|a|/aMax), then
//     s = max(1.0, worstVelRatio, sqrt(worstAccRatio)).
//
//  7. Make the constructor throw std::invalid_argument when dt <= 0 or limits
//     is empty; make firstViolation throw when a row has the wrong length. - done
//
//  8. main(): test the example above, a clean trajectory (nullopt, scale 1.0),
//     a position violation at sample 0, and an acceleration-only violation.
// ----------------------------------------------------------------------------

#include <cmath>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <vector>
#include <string>

// Write your code below.
struct JointLimits{
    double posMin, posMax, vMax, aMax;
};

enum class ViolationType { Position, Velocity, Acceleration};

struct Violation {
    std::size_t sample;
    std::size_t joint;
    ViolationType type;
    double value;
};

// Here we are dealing with two private variables
// So, we will not use explicit
// We will use std::move to avoid copying vectors otherwuse all three points inside vector will be copied
class TrajectoryValidator{
public:
    TrajectoryValidator( std::vector<JointLimits> jointLims, const double dt ) : jointLims_(std::move(jointLims)), dt_(dt) {
        if ( jointLims_.empty() ){
            throw std::invalid_argument("Joint limits vector is empty");
        }
        if (!(dt > 0.0)){
            throw std::invalid_argument("dt should be greater than 0.0");
        }
        // all limits should be finite
        for (std::size_t i = 0; i < jointLims_.size(); i++){ // for every joint
            // posMin should be less than posMax
            // vMax and aMax should be positive
            if (!std::isfinite(jointLims_[i].posMin)){
                throw std::invalid_argument("posMin for joint " + std::to_string(i) + " is not finite");
            }
            if (!std::isfinite(jointLims_[i].posMax)){
                throw std::invalid_argument("posMax for joint " + std::to_string(i) + " is not finite");
            }
            if (!std::isfinite(jointLims_[i].vMax) || jointLims_[i].vMax <= 0){
                throw std::invalid_argument("vMax for joint " + std::to_string(i) + " should be finite and positive");
            }
            if (!std::isfinite(jointLims_[i].aMax) || jointLims_[i].aMax <= 0){
                throw std::invalid_argument("aMax for joint " + std::to_string(i) + " should be finite and positive");
            }
            if (jointLims_[i].posMin >= jointLims_[i].posMax){
                throw std::invalid_argument("Joint " + std::to_string(i) + " posMin >= posMax, which is not a valid pair of position limits");
            }
        }
    }

    std::optional<Violation> firstViolation(const std::vector<std::vector<double>>& traj) const {
        std::vector<double> prevVel(jointLims_.size(), 0.0);
        for (std::size_t k = 0; k < traj.size(); k++) {
            if( traj[k].size() != jointLims_.size() ){
                throw std::invalid_argument("The row size of traj is not equal to number of joints, which is not valid");
            }
            for (std::size_t j = 0; j < traj[k].size(); j++){
                // Position
                if ( traj[k][j] < jointLims_[j].posMin || traj[k][j] > jointLims_[j].posMax ){
                    return Violation{k, j, ViolationType::Position, traj[k][j]};
                }
                // Velocity 
                if ( k > 0 ){
                    double v_kj = (traj[k][j] - traj[k-1][j]) / dt_;   
                    if ( std::abs(v_kj) > jointLims_[j].vMax ){
                        return Violation{k, j, ViolationType::Velocity, v_kj};
                    }
                    // Acceleration
                    if (k > 1){
                        double acc_kj = (v_kj - prevVel[j]) / dt_;
                        if ( std::abs(acc_kj) > jointLims_[j].aMax ){
                            return Violation{k, j, ViolationType::Acceleration, acc_kj};
                        }
                    }
                    prevVel[j] = v_kj;
                }
            }
        }
        return std::nullopt;
    }

    double requiredTimeScale(const std::vector<std::vector<double>>& traj) const {
        double worstVelRatio = 0.0, worstAccRatio = 0.0;
        std::vector<double> prevVel(jointLims_.size(), 0.0);
        for (std::size_t k = 0; k < traj.size(); k++) {
            if( traj[k].size() != jointLims_.size() ){
                throw std::invalid_argument("The row size of traj is not equal to number of joints, which is not valid");
            }
            for (std::size_t j = 0; j < traj[k].size(); j++){
                // Velocity 
                if ( k > 0 ){
                    double v_kj = (traj[k][j] - traj[k-1][j]) / dt_;   
                    double velRatio = std::abs(v_kj)/jointLims_[j].vMax;
                    if ( worstVelRatio < velRatio){
                        worstVelRatio = velRatio;
                    }
                    // Acceleration
                    if ( k > 1 ){
                        double acc_kj = (v_kj - prevVel[j]) / dt_;
                        double accRatio = std::abs(acc_kj)/jointLims_[j].aMax;
                        if ( worstAccRatio < accRatio){
                            worstAccRatio = accRatio;
                        }
                    }
                    prevVel[j] = v_kj; 
                } 
            }
        }
        return std::max( std::max(1.0, worstVelRatio), std::sqrt(worstAccRatio)); 
    }

private:
    std::vector<JointLimits> jointLims_;
    double dt_;
    // During testing, the member variables will carry forward the values
};

// static void check(bool ok, const std::string& name) {
//     std::cout << (ok ? "[PASS]" : "[FAIL]") << name << '\n';
// }
// static bool near( double a, double b, double eps = 1e-9) { return std::fabs(a - b) < eps;}

// ----------------------------------------------------------------------------
// Test helpers
//   Violation::value is compared by absolute value, so reporting either the
//   signed or the absolute velocity / acceleration is accepted.
// ----------------------------------------------------------------------------
using Traj = std::vector<std::vector<double>>;

static int g_failures = 0;

static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    if (!ok) ++g_failures;
}

static bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) < eps; }

static bool isViolation(const std::optional<Violation>& v, std::size_t sample, std::size_t joint,
                        ViolationType type, double absValue) {
    return v.has_value() && v->sample == sample && v->joint == joint && v->type == type &&
           near(std::fabs(v->value), absValue, 1e-6);
}

template <typename F>
static bool throwsInvalidArgument(F&& f) {
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

int main() {
    std::vector<std::vector<double>> traj = {{0.1, 0.2, 0.4, 0.55, 0.8, 1.0},
                                             {-0.15, 0.2, 0.4, 0.55, 1.0, 2.2},
                                             {-0.1, -0.2, 0.4, 0.55, 0.55, 3.0},
                                             {0.2, -0.2, 0.4, 0.55, 0.8, 1.57},
                                             {-0.3, 0.2, 0.6, 0.55, 0.8, 1.4},
                                             {0.3, -0.5, 0.5, 0.55, 0.8, 1.2}};
    std::vector<JointLimits> jointLims = {JointLimits{-3.14, 3.14, 40, 100}, 
                                          JointLimits{-3.14, 3.14, 12, 80},
                                          JointLimits{-3.14, 3.14, 11, 123},
                                          JointLimits{-3.14, 3.14, 56, 100},
                                          JointLimits{-3.14, 3.14, 34, 100},
                                          JointLimits{-3.14, 3.14, 56, 100}};
    double dt = 0.1;

    TrajectoryValidator validate(jointLims, dt);
    std::optional<Violation> violation = validate.firstViolation( traj );
    if (violation){
        std::cout << "value" << violation->value << std::endl;
        std::cout << "Sample" << violation->sample << std::endl;
        std::cout << "Joint" << violation->joint << std::endl;
        std::cout << "Violation Type" << static_cast<int>(violation->type) << std::endl;
    } else {
        std::cout << "no violation\n";
    }
    double req_dt = validate.requiredTimeScale( traj );
    std::cout << "req_dt" << req_dt << std::endl;

    // Test cases
    std::cout << "\n--- Tests ---\n";

    // --- 1. Example from the problem statement ----------------------------------
    const std::vector<JointLimits> exLimits = {{-1.0, 1.0, 2.5, 15.0}};
    const Traj exTraj = {{0.0}, {0.1}, {0.3}, {0.6}};  // v = 1, 2, 3   a = 10, 10
    TrajectoryValidator ex(exLimits, 0.1);
    check(isViolation(ex.firstViolation(exTraj), 3, 0, ViolationType::Velocity, 3.0),
          "example: velocity 3.0 at sample 3, joint 0");
    check(near(ex.requiredTimeScale(exTraj), 1.2), "example: time scale = max(3/2.5, sqrt(10/15)) = 1.2");

    // --- 2. Clean trajectories --------------------------------------------------
    const std::vector<JointLimits> twoLimits = {{-1.0, 1.0, 2.0, 50.0}, {-2.0, 2.0, 3.0, 50.0}};
    TrajectoryValidator two(twoLimits, 0.1);
    const Traj clean = {{0.0, 0.0}, {0.1, -0.1}, {0.2, -0.2}, {0.25, -0.3}};
    check(!two.firstViolation(clean).has_value(), "clean 2-joint trajectory: no violation");
    check(near(two.requiredTimeScale(clean), 1.0), "clean trajectory: time scale 1.0");

    const Traj single = {{0.5}};
    check(!ex.firstViolation(single).has_value(), "single sample inside limits: no violation");
    check(near(ex.requiredTimeScale(single), 1.0), "single sample: time scale 1.0");

    // Values exactly ON a limit are allowed (<=). dt = 0.5 keeps the arithmetic exact.
    const std::vector<JointLimits> edgeLimits = {{-2.0, 2.0, 2.0, 4.0}};
    TrajectoryValidator edge(edgeLimits, 0.5);
    const Traj onLimits = {{-2.0}, {-2.0}, {-1.0}, {0.0}, {1.0}, {2.0}};  // v = 0,2,2,2,2  a = 4,0,0,0
    check(!edge.firstViolation(onLimits).has_value(),
          "position, velocity and acceleration exactly on the limit are allowed");
    check(near(edge.requiredTimeScale(onLimits), 1.0), "exactly on the limit: time scale 1.0");

    // --- 3. Position violations -------------------------------------------------
    const std::vector<JointLimits> unitLimits = {{-1.0, 1.0, 10.0, 100.0}, {-1.0, 1.0, 10.0, 100.0}};
    TrajectoryValidator twoUnit(unitLimits, 0.1);
    const Traj posAtStart = {{0.5, 1.5}, {0.5, 0.5}};
    check(isViolation(twoUnit.firstViolation(posAtStart), 0, 1, ViolationType::Position, 1.5),
          "position violation at sample 0, joint 1");

    const std::vector<JointLimits> fastLimits = {{-1.0, 1.0, 100.0, 1000.0}};
    TrajectoryValidator fast(fastLimits, 0.1);
    const Traj belowMin = {{0.0}, {-1.25}};
    check(isViolation(fast.firstViolation(belowMin), 1, 0, ViolationType::Position, 1.25),
          "position below posMin detected");

    const Traj parkedOutside = {{2.0}, {2.0}, {2.0}};
    check(near(fast.requiredTimeScale(parkedOutside), 1.0),
          "position-only violation: time scale stays 1.0 (slowing down cannot fix it)");

    const std::vector<JointLimits> posFirstLimits = {{-1.0, 1.0, 2.0, 1000.0}};
    TrajectoryValidator posFirst(posFirstLimits, 0.1);
    const Traj posAndVel = {{0.9}, {1.2}};  // p = 1.2 > 1 AND v = 3 > 2 at the same sample
    check(isViolation(posFirst.firstViolation(posAndVel), 1, 0, ViolationType::Position, 1.2),
          "same joint and sample: position reported before velocity");

    // --- 4. Velocity violations -------------------------------------------------
    const std::vector<JointLimits> revLimits = {{-5.0, 5.0, 1.5, 1000.0}};
    TrajectoryValidator rev(revLimits, 0.5);
    const Traj reverse = {{0.0}, {-1.0}};  // v = -2
    check(isViolation(rev.firstViolation(reverse), 1, 0, ViolationType::Velocity, 2.0),
          "negative velocity is checked with |v|");
    check(near(rev.requiredTimeScale(reverse), 2.0 / 1.5), "negative velocity counts toward the time scale");

    const std::vector<JointLimits> velFirstLimits = {{-10.0, 10.0, 2.0, 5.0}};
    TrajectoryValidator velFirst(velFirstLimits, 0.5);
    const Traj velAndAcc = {{0.0}, {0.0}, {2.0}};  // v = 0, 4   a = 8
    check(isViolation(velFirst.firstViolation(velAndAcc), 2, 0, ViolationType::Velocity, 4.0),
          "same joint and sample: velocity reported before acceleration");
    check(near(velFirst.requiredTimeScale(velAndAcc), 2.0), "time scale = max(4/2, sqrt(8/5)) = 2");

    // --- 5. Acceleration-only violations ----------------------------------------
    const std::vector<JointLimits> accLimits = {{-10.0, 10.0, 5.0, 20.0}};
    TrajectoryValidator acc(accLimits, 0.1);
    const Traj speedUp = {{0.0}, {0.0}, {0.3}};  // v = 0, 3   a = 30
    check(isViolation(acc.firstViolation(speedUp), 2, 0, ViolationType::Acceleration, 30.0),
          "acceleration-only violation at sample 2");
    check(near(acc.requiredTimeScale(speedUp), std::sqrt(1.5)), "acceleration-only: time scale sqrt(30/20)");

    const Traj slowDown = {{0.0}, {0.3}, {0.3}};  // v = 3, 0   a = -30
    check(isViolation(acc.firstViolation(slowDown), 2, 0, ViolationType::Acceleration, 30.0),
          "deceleration is checked with |a|");
    check(near(acc.requiredTimeScale(slowDown), std::sqrt(1.5)), "deceleration counts toward the time scale");

    // --- 6. Reporting order across joints and samples ---------------------------
    const std::vector<JointLimits> mixedLimits = {{-5.0, 5.0, 1.0, 1000.0}, {-1.0, 1.0, 100.0, 1000.0}};
    TrajectoryValidator mixed(mixedLimits, 0.5);
    const Traj sameSample = {{0.0, 0.0}, {1.0, 2.0}};  // joint 0: v = 2 > 1   joint 1: p = 2 > 1
    check(isViolation(mixed.firstViolation(sameSample), 1, 0, ViolationType::Velocity, 2.0),
          "same sample: lower joint reported first, whatever the violation type");

    const Traj earlierSample = {{0.0, 0.0}, {0.0, 1.5}, {1.5, 0.0}};
    check(isViolation(twoUnit.firstViolation(earlierSample), 1, 1, ViolationType::Position, 1.5),
          "earlier sample reported before lower joint");

    const std::vector<JointLimits> sevenLimits(7, JointLimits{-1.0, 1.0, 10.0, 1000.0});
    TrajectoryValidator seven(sevenLimits, 0.1);
    Traj sevenTraj(3, std::vector<double>(7, 0.0));
    sevenTraj[2][6] = 1.5;
    check(isViolation(seven.firstViolation(sevenTraj), 2, 6, ViolationType::Position, 1.5),
          "7 joints, 3 samples: violation in the last joint is found");

    // --- 7. Time scale: worst joint, and slowing down really fixes it -----------
    const std::vector<JointLimits> multiLimits = {{-10.0, 10.0, 2.0, 1000.0}, {-10.0, 10.0, 100.0, 1.0}};
    TrajectoryValidator multi(multiLimits, 0.5);
    const Traj multiTraj = {{0.0, 0.0}, {1.5, 0.0}, {3.0, 1.0}};  // j0: v = 3 (ratio 1.5)  j1: a = 4 (ratio 4)
    const double s = multi.requiredTimeScale(multiTraj);
    check(near(s, 2.0), "time scale takes the worst joint: max(3/2, sqrt(4/1)) = 2");
    check(!TrajectoryValidator(multiLimits, 0.5 * s * (1 + 1e-9)).firstViolation(multiTraj).has_value(),
          "running with dt * scale removes every violation");
    check(TrajectoryValidator(multiLimits, 0.5 * s * (1 - 1e-6)).firstViolation(multiTraj).has_value(),
          "the returned scale is the smallest one that works");
    const double sEx = ex.requiredTimeScale(exTraj);
    check(!TrajectoryValidator(exLimits, 0.1 * sEx * (1 + 1e-9)).firstViolation(exTraj).has_value(),
          "example: running with dt * 1.2 removes the violation");

    // The same validator must give fresh answers on every call (no leftover state).
    const Traj multiClean = {{0.0, 0.0}, {0.5, 0.0}, {1.0, 0.0}};
    check(near(multi.requiredTimeScale(multiClean), 1.0), "no state kept between calls: scale back to 1.0");
    check(!multi.firstViolation(multiClean).has_value(), "no state kept between calls: no violation");

    // --- 8. Your 6-joint data (traj, jointLims, validate from above) ------------
    // joint 5: v = 12, 8, -14.3 -> a at sample 3 = (-14.3 - 8) / 0.1 = -223, |a| > 100
    check(isViolation(validate.firstViolation(traj), 3, 5, ViolationType::Acceleration, 223.0),
          "your 6-joint data: acceleration -223 at sample 3, joint 5");
    check(near(validate.requiredTimeScale(traj), std::sqrt(2.23)),
          "your 6-joint data: time scale sqrt(223/100), worst is joint 5's acceleration");

    // --- 9. Input validation ----------------------------------------------------
    check(throwsInvalidArgument([&] { TrajectoryValidator t(exLimits, 0.0); }), "dt = 0 rejected");
    check(throwsInvalidArgument([&] { TrajectoryValidator t(exLimits, -0.1); }), "negative dt rejected");
    check(throwsInvalidArgument([&] { TrajectoryValidator t(std::vector<JointLimits>{}, 0.1); }),
          "empty limits rejected");
    const Traj longRow = {{0.0}, {0.1, 0.2}};
    check(throwsInvalidArgument([&] { ex.firstViolation(longRow); }), "firstViolation: row longer than J rejected");
    const Traj shortRow = {{0.0, 0.0}, {0.1}};
    check(throwsInvalidArgument([&] { two.firstViolation(shortRow); }), "firstViolation: row shorter than J rejected");
    // Beyond the spec: inputs that would otherwise give NaN or read past the end of a row.
    check(throwsInvalidArgument([&] { TrajectoryValidator t(exLimits, std::nan("")); }),
          "(robustness) NaN dt rejected");
    check(throwsInvalidArgument([&] { two.requiredTimeScale(shortRow); }),
          "(robustness) requiredTimeScale also rejects a short row");

    // --- 10. Large input: 7 joints x 100000 samples at 1 kHz ---------------------
    // Should finish in well under a second; if it hangs, something is not O(samples * J).
    const std::size_t N = 100000;
    const double pi = std::acos(-1.0);
    const std::vector<JointLimits> armLimits(7, JointLimits{-1.0, 1.0, 2.0, 10.0});
    TrajectoryValidator arm(armLimits, 0.001);
    Traj big(N, std::vector<double>(7));
    for (std::size_t k = 0; k < N; ++k)
        for (std::size_t j = 0; j < 7; ++j)
            big[k][j] = 0.5 * std::sin(pi * static_cast<double>(k) * 0.001 + static_cast<double>(j));  // |v| <= 1.58, |a| <= 4.94
    check(!arm.firstViolation(big).has_value(), "100000 x 7 smooth trajectory: no violation");
    check(near(arm.requiredTimeScale(big), 1.0), "100000 x 7 smooth trajectory: time scale 1.0");
    big[N - 1][6] = 1.5;
    check(isViolation(arm.firstViolation(big), N - 1, 6, ViolationType::Position, 1.5),
          "100000 x 7: spike in the last sample of the last joint is found");

    if (g_failures == 0) {
        std::cout << "\nAll tests passed\n";
    } else {
        std::cout << '\n' << g_failures << " test(s) failed\n";
    }
    return g_failures == 0 ? 0 : 1;

}