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
    TrajectoryValidator( const std::vector<JointLimits> jointLims, const double dt ) : jointLims_(std::move(jointLims)), dt_(dt) {
        if ( jointLims_.empty() ){
            throw std::invalid_argument("Joint limits vector is empty");
        }
        if (dt_ <= 0.0){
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
                throw std::invalid_argument("posMan for joint " + std::to_string(i) + " is not finite");
            }
            if (!std::isfinite(jointLims_[i].vMax) || jointLims_[i].vMax < 0){
                throw std::invalid_argument("vMax for joint " + std::to_string(i) + " should be finite and non-positive");
            }
            if (!std::isfinite(jointLims_[i].aMax) || jointLims_[i].aMax < 0){
                throw std::invalid_argument("aMax for joint " + std::to_string(i) + " should be finite and non-positive");
            }
            if (jointLims_[i].posMin >= jointLims_[i].posMax){
                throw std::invalid_argument("Joint " + std::to_string(i) + " posMin >= posMax, which is not a valid pair of position limits");
            }
        }
    }

    void computeKinematics( std::vector<std::vector<double>> traj ){
        for (std::size_t k = 0; k < traj.size(); k++){
            for (std::size_t j = 0; j < traj[k].size(); j++){
                if(k == 0) {
                    vel_[k][j] = 0.0;
                    acc_[k][j] = 0.0;
                }
                else {
                    vel_[k][j] = (traj[k][j] - traj[k-1][j]) / dt_;
                }
                if (k == 1) {
                    acc_[k][j] = 0.0;
                }
                else {
                    acc_[k][j] = (vel_[k][j] - vel_[k-1][j]) / dt_;
                } 
            }
        }
    }

    std::optional<Violation> firstViolation(const std::vector<std::vector<double>>& traj) const {
        Violation violation;
        for (std::size_t k = 0; k < traj.size(); k++) {
            if( traj[k].size() != jointLims_.size() ){
                throw std::invalid_argument("The row size of traj is not equal to number of joints, which is not valid");
            }
            for (std::size_t j = 0; j < traj.size(); j++){
                if ( traj[k][j] < jointLims_[j].posMin || traj[k][j] > jointLims_[j].posMax ){
                    return Violation{k, j, ViolationType::Position, traj[k][j]};
                }
                if ( std::abs(vel_[k][j]) > jointLims_[j].vMax ){
                    return Violation{k, j, ViolationType::Velocity, traj[k][j]};
                }
                if ( std::abs(acc_[k][j]) > jointLims_[j].aMax ){
                    return Violation{k, j, ViolationType::Acceleration, traj[k][j]};
                }
            }
        }
    }

    double requiredTimeScale(const std::vector<std::vector<double>>& traj) {
        for (std::size_t k = 0; k < traj.size(); k++) {
            for (std::size_t j = 0; j < traj[k].size(); j++){
                double velRatio = vel_[k][j]/jointLims_[j].vMax;
                if ( worstVelRatio_ < velRatio){
                    worstVelRatio_ = velRatio;
                } 
            }
        } 
    }

private:
    std::vector<JointLimits> jointLims_;
    double dt_;
    std::vector<std::vector<double>> vel_;
    std::vector<std::vector<double>> acc_;
    double worstVelRatio_ = 1.0;
    double worstAccRatio_ = 1.0;
};

static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS]" : "[FAIL]") << name << '\n';
}
static bool near( double a, double b, double eps = 1e-9) { return std::fabs(a - b) < eps;}

int main() {
    
}