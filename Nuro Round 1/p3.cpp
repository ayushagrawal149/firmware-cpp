// =============================================================================
// Drill 3: Dead reckoning from speed and yaw rate             (25 min budget)
// Prompt: "Given wheel speed and gyro samples, where is the car?"
//
// Ask first (and propose):
//   - Evenly spaced, in order?  -> use timestamps, reject dt <= 0
//   - A long gap?               -> report it, do not integrate across it
//   - Speed at rear axle?       -> yes, no side slip; velocity along heading
//   - Heading convention?       -> radians, wrapped to [-pi, pi]
//
// Math (trapezoidal means over the interval, then treat the motion as an arc):
//   ds   = (v_k + v_k+1)/2 * dt          dpsi = (w_k + w_k+1)/2 * dt
//   x+   = x + ds * sinc(dpsi/2) * cos(psi + dpsi/2)
//   y+   = y + ds * sinc(dpsi/2) * sin(psi + dpsi/2)
//   sinc(u) = sin(u)/u  ~  1 - u^2/6 for small u
//   Exact for constant v and w, however large the step.
//
// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow p3.cpp -o p3
// =============================================================================

#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>
#include <optional>

constexpr double kPi = 3.14159265358979323846;   // given: the tests use it

// ============================================================== YOUR CODE

// TODO 1: struct Sample { t, v, w }   (s, m/s, rad/s), aggregate, members {} init
// TODO 2: struct Pose   { x, y, psi } (m, m, rad in [-pi, pi]), same rules
struct Sample{
  double t{}, v{}, w{};
};

struct Pose {
  double x{}, y{}, psi{};
};

// TODO 3: double wrap(double a)
//   - Wrap to [-pi, pi] in one line: std::remainder(a, 2*pi).
double wrap (double a){
  return std::remainder(a, 2*kPi);
}

// TODO 4: double sinc(double u)
//   - If |u| < 1e-4, return the series 1 - u^2/6. Otherwise return sin(u)/u.
//   - Planted bug: no guard. Then u = 0 gives 0/0 = NaN when driving straight.
double sinc(const double u){
  if (std::abs(u) < 1e-4){
    return 1 - u*u/6;
  }
  return std::sin(u)/u;
}

// TODO 5: class DeadReckoner
//   public:
//     enum class Status { kInitialised, kOk, kRejected, kGap };
//     explicit DeadReckoner(Pose start = {}, double maxGap = 0.1);
//     Status update(const Sample& s);
//     const Pose& pose() const;
//   private:
//     Pose pose_;  double maxGap_;  std::optional<Sample> last_;
//
//   update(s), with the checks in this order:
//     1. If t, v or w is not finite, return kRejected (state untouched).
//     2. If there is no last_ sample yet, store s and return kInitialised (no motion).
//     3. dt = s.t - last_->t. If dt <= 0 (duplicate or out of order), return
//        kRejected. Do NOT overwrite last_.
//     4. If dt > maxGap_, set last_ = s and return kGap. Do not invent motion.
//     5. Otherwise:
//          ds    = mean v * dt,  dpsi = mean w * dt
//          chord = ds * sinc(dpsi/2)
//          dir   = psi + dpsi/2      <- chord points along the MID heading
//          x += chord cos(dir); y += chord sin(dir); psi = wrap(psi + dpsi)
//          last_ = s; return kOk
class DeadReckoner{
public:
  enum class Status{kInitialised, kOk, kRejected, kGap};
  
  explicit DeadReckoner (const Pose start = {}, double maxGap = 0.1):
      pose_(start), maxGap_(maxGap) {}

  Status update(const Sample& s){
      if (!std::isfinite(s.t) || !std::isfinite(s.v) || !std::isfinite(s.w)){
          return Status::kRejected;
      }
      if (!last_) { 
          last_ = s;
          return Status::kInitialised; 
      }
      const double dt = s.t - last_->t;
      if (dt <= 0.0) return Status::kRejected;
      if (dt > maxGap_){
          last_ = s;
          return Status::kGap;
      }
      const double dS = dt * (s.v + last_->v) / 2;
      const double dpsi = dt * (s.w + last_->w) / 2;

      pose_.x += dS * sinc(0.5*dpsi) * std::cos(pose_.psi + 0.5*dpsi);
      pose_.y += dS * sinc(0.5*dpsi) * std::sin(pose_.psi + 0.5*dpsi);
      pose_.psi = wrap( pose_.psi + dpsi); 
      last_ = s;
      return Status::kOk;
  }

  const Pose& pose() const {return pose_;}

private: 
  Pose pose_;
  double maxGap_;
  std::optional<Sample> last_;
};


// ---------------------------------------------------------------- tests
using St = DeadReckoner::Status;
bool near(double a, double b, double tol) { return std::abs(a - b) <= tol; }

Pose drive(double v, double w, double T, int n) {
  DeadReckoner dr({}, 10.0);
  for (int i = 0; i <= n; ++i) dr.update({T * i / n, v, w});
  return dr.pose();
}

void firstSampleOnlyInitialises() {
  DeadReckoner dr;
  assert(dr.update({5.0, 10.0, 0.0}) == St::kInitialised && dr.pose().x == 0.0);
}
void straightLine() {
  const Pose p = drive(10.0, 0.0, 3.0, 300);
  assert(near(p.x, 30.0, 1e-9) && p.y == 0.0 && p.psi == 0.0);
}
void quarterCircleIsExactEvenWithBigSteps() {    // R = v/w = 20 m, 3 steps
  const double w = 0.5;
  const Pose p = drive(10.0, w, (kPi / 2) / w, 3);
  assert(near(p.x, 20.0, 1e-9) && near(p.y, 20.0, 1e-9) && near(p.psi, kPi / 2, 1e-12));
}
void tinyYawRateMatchesStraight() {              // no 0/0 near w = 0
  const Pose p = drive(10.0, 1e-12, 1.0, 10);
  assert(near(p.x, 10.0, 1e-9) && std::isfinite(p.y));
}
void rampInSpeedUsesTheMean() {                  // v = 2t, distance t^2 = 4
  DeadReckoner dr({}, 1.0);
  for (int i = 0; i <= 4; ++i) dr.update({0.5 * i, 2.0 * 0.5 * i, 0.0});
  assert(near(dr.pose().x, 4.0, 1e-12));
}
void headingWraps() {                            // 1.5 turns ends at +-pi
  const Pose p = drive(0.0, 1.0, 3.0 * kPi, 1000);
  assert(near(std::abs(p.psi), kPi, 1e-9));
}
void badSamplesLeavePoseUntouched() {
  DeadReckoner dr;
  dr.update({0.0, 10.0, 0.0});
  dr.update({0.1, 10.0, 0.0});
  assert(dr.update({0.1, 10.0, 0.0}) == St::kRejected);     // duplicate
  assert(dr.update({0.05, 99.0, 0.0}) == St::kRejected);    // out of order
  assert(dr.update({0.15, std::nan(""), 0.0}) == St::kRejected);
  assert(near(dr.pose().x, 1.0, 1e-12));
  assert(dr.update({0.2, 10.0, 0.0}) == St::kOk && near(dr.pose().x, 2.0, 1e-12));
}
void gapIsReportedNotIntegrated() {
  DeadReckoner dr;
  dr.update({0.0, 10.0, 0.0});
  assert(dr.update({1.0, 10.0, 0.0}) == St::kGap && dr.pose().x == 0.0);
  assert(dr.update({1.05, 10.0, 0.0}) == St::kOk && near(dr.pose().x, 0.5, 1e-9));
}

int main() {
  firstSampleOnlyInitialises();
  straightLine();
  quarterCircleIsExactEvenWithBigSteps();
  tinyYawRateMatchesStraight();
  rampInSpeedUsesTheMean();
  headingWraps();
  badSamplesLeavePoseUntouched();
  gapIsReportedNotIntegrated();
  std::cout << "8 tests passed\n";
}
