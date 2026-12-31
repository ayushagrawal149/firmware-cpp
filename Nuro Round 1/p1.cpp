// =============================================================================
// Drill 1: RK4 step of the bicycle model                      (25 min budget)
// Prompt: "Implement this differential equation and simulate the car for T s."
//
// Ask first (and propose):
//   - Reference point?        -> rear axle (no slip-angle term)
//   - Input held over a step? -> yes, zero-order hold
//   - Steering angle?         -> road wheel, radians, left positive
//
// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow p1.cpp -o p1
// =============================================================================

#undef NDEBUG            // keep assert() alive even in a release build
#include <cassert>
#include <cmath>
#include <iostream>

// ============================================================== YOUR CODE

// TODO 1: struct State  -> fields x, y, psi, v  (m, m, rad, m/s, rear axle)
//   - Keep it a plain aggregate (no constructors), in exactly that order:
//     the tests build it as {x, y, psi, v}.
//   - Default-initialise every member with {} so State{} is all zeros.
struct State { double x{}, y{}, psi{}, v{}; };

// TODO 2: struct Input  -> fields a, delta  (m/s^2, rad road wheel)
//   - Same rules: aggregate, order {a, delta}, members default to 0.
struct Input { double a{}, delta{}; };

// TODO 3: State operator+(const State& s, const State& d)
//   - Add field by field. RK4 needs it to form s + h*k.
State operator+(const State& s, const State& d) {
    return {s.x + d.x, s.y + d.y, s.psi + d.psi, s.v + d.v};
}

// TODO 4: State operator*(double k, const State& s)
//   - Scale every field by k. The scalar goes on the LEFT (k * state).
State operator*(double k, const State& s) {
    return {k*s.x, k*s.y, k*s.psi, k*s.v};
}

// TODO 5: State bicycle(const State& s, const Input& u, double L)
//   - Continuous dynamics x_dot = f(x, u). Return the DERIVATIVE as a State:
//       x_dot   = v cos(psi)
//       y_dot   = v sin(psi)
//       psi_dot = v tan(delta) / L
//       v_dot   = a
State bicycle(const State& s, const Input& u, double L) {
    State s_dot;
    s_dot.x = s.v*std::cos(s.psi);
    s_dot.y = s.v*std::sin(s.psi);
    s_dot.psi = s.v * std::tan( u.delta ) / L;
    s_dot.v = u.a;
    return s_dot;
}

// TODO 6: template <class F> State rk4(const State& s, double h, F f)
//   - f is any callable State -> State (the input is captured inside it).
//   - k1 = f(s)
//     k2 = f(s + h/2 * k1)
//     k3 = f(s + h/2 * k2)
//     k4 = f(s + h   * k3)   <-- FULL step here (planted bug: half step)
//   - return s + h/6 * (k1 + 2 k2 + 2 k3 + k4)
//   - Make each k const. Write it only with your operator+ and operator*.
template <typename F>
State rk4(const State& s, double h, F f) {
    const State k1 = f(s);
    const State k2 = f(s + h/2 * k1);
    const State k3 = f(s + h/2 * k2);
    const State k4 = f(s + h * k3);
    return s + h/6 * (k1 + 2*k2 + 2*k3 + k4);
}

// TODO 7: State simulate(State s, const Input& u, double L, double T, int n)
//   - Assert the preconditions: L > 0 and n > 0.
//   - h = T / n; run n RK4 steps.
//   - Pass rk4 a lambda that captures u and L and calls bicycle(q, u, L).
//     This holds the input constant over the step (ZOH) and keeps the
//     integrator separate from the dynamics.
//   - Return the final state.
State simulate(State s, const Input& u, double L, double T, int n) {
    assert ( L > 0 && n > 0);
    double h = T/n;
    for (int i = 0; i < n; i++) {
        s = rk4(s, h, [&](const State& q) {return bicycle(q, u, L);});
    }
    return s;
}

// ---------------------------------------------------------------- tests
bool near(double a, double b, double tol) { return std::abs(a - b) <= tol; }

// Exact answer for constant a and delta: an arc of length s = v0 T + a T^2 / 2.
State exactArc(double v0, const Input& u, double L, double T) {
  const double s = v0 * T + 0.5 * u.a * T * T;
  const double k = std::tan(u.delta) / L;        // curvature
  return {std::sin(k * s) / k, (1.0 - std::cos(k * s)) / k, k * s, v0 + u.a * T};
}
double posError(int n) {
  const Input u{1.0, 0.2};
  const State e = exactArc(10.0, u, 3.0, 2.0);
  const State r = simulate({0, 0, 0, 10.0}, u, 3.0, 2.0, n);
  return std::hypot(r.x - e.x, r.y - e.y);
}

void straightLineIsExact() {
  const State r = simulate({0, 0, 0, 10.0}, {2.0, 0.0}, 3.0, 3.0, 30);
  assert(near(r.x, 39.0, 1e-9));                 // 10*3 + 0.5*2*9
  assert(near(r.y, 0.0, 1e-12) && near(r.v, 16.0, 1e-9));
}
void matchesClosedFormArc() { assert(posError(200) < 1e-6); }
void isFourthOrder() {                           // halve h, error falls ~2^4
  const double ratio = posError(20) / posError(40);
  assert(ratio > 14.0 && ratio < 18.0);
}
void standstillStaysPut() {
  const State r = simulate({1, 2, 0.3, 0}, {0.0, 0.5}, 3.0, 5.0, 50);
  assert(r.x == 1.0 && r.y == 2.0 && r.psi == 0.3);
}
void leftSteerTurnsLeft() {                      // sign check, ISO axes
  const State r = simulate({0, 0, 0, 5.0}, {0.0, 0.1}, 3.0, 1.0, 10);
  assert(r.y > 0.0 && r.psi > 0.0);
}
void reverseUndoesForward() {
  const State a = simulate({0, 0, 0, 5.0}, {0.0, 0.2}, 3.0, 2.0, 100);
  const State b = simulate({a.x, a.y, a.psi, -5.0}, {0.0, 0.2}, 3.0, 2.0, 100);
  assert(near(b.x, 0, 1e-6) && near(b.y, 0, 1e-6) && near(b.psi, 0, 1e-9));
}

int main() {
  straightLineIsExact();
  matchesClosedFormArc();
  isFourthOrder();
  standstillStaysPut();
  leftSteerTurnsLeft();
  reverseUndoesForward();
  std::cout << "6 tests passed\n";
}
