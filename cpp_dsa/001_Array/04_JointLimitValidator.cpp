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
//  1. struct JointLimits { double posMin, posMax, vMax, aMax; };
//
//  2. enum class ViolationType { Position, Velocity, Acceleration };
//
//  3. struct Violation { std::size_t sample; std::size_t joint;
//                        ViolationType type; double value; };
//
//  4. class TrajectoryValidator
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
//     is empty; make firstViolation throw when a row has the wrong length.
//
//  8. main(): test the example above, a clean trajectory (nullopt, scale 1.0),
//     a position violation at sample 0, and an acceleration-only violation.
// ----------------------------------------------------------------------------

#include <cmath>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <vector>

// Write your code below.
