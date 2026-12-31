// =============================================================================
// Drill 2: Discrete LQR by Riccati iteration                  (25 min budget)
// Prompt: "Compute the LQR gain for this lateral model. No Eigen."
//
// Ask first (and propose):
//   - How many inputs?          -> one (steering), so the inverse is a scalar
//   - If it doesn't converge?   -> return std::optional, never a bad gain
//   - Offline or in the loop?   -> offline, then schedule K over speed
//
// Math: minimise sum x'Qx + r u^2, subject to x+ = A x + B u, with u = -K x
//   K  = (B' P A) / (r + B' P B)
//   P+ = Q + A' P (A - B K)
//   Start at P = Q and iterate to a fixed point.
//   Hand check: a = b = q = r = 1  ->  P = (1 + sqrt5)/2,  K = P - 1
//
// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow p2.cpp -o p2
// =============================================================================

#undef NDEBUG
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <optional>

// ============================================================== YOUR CODE

// TODO 1: template <std::size_t R, std::size_t C> struct Mat
//   - PUBLIC member named d: std::array<std::array<double, C>, R>, zero-init {}.
//     (The tests assign p.A.d = {{{...}}} and loop over K.d[0].)
//   - operator()(i, j): a non-const version returning double&, and a
//     const version returning double.
template <std::size_t R, std::size_t C> 
struct Mat {
  std::array<std::array<double, C>, R> d{};

  double& operator()(const std::size_t i, const std::size_t j) {
    return d[i][j];
  }

  double operator()(const std::size_t i, const std::size_t j) const {
    return d[i][j];
  }
};

// TODO 2: template <R, K, C> Mat<R, C> operator*(const Mat<R, K>&, const Mat<K, C>&)
//   - Triple loop over i, k, j, accumulating into a zeroed result.
//   - The sizes are template parameters, so a size mismatch fails to compile.
template <std::size_t R, std::size_t K, std::size_t C> 
Mat<R, C> operator*(const Mat<R, K>& A, const Mat<K, C>& B) {
    Mat<R, C> M;
    for (std::size_t i = 0; i < R; i++){
      for (std::size_t j = 0; j < C; j++){
        for (std::size_t k = 0; k < K; k++){
            M(i, j) += A(i, k) * B(k, j);
        }
      }
    }
    return M;
} 

template <std::size_t R, std::size_t C>
Mat<R, C> operator/(const Mat<R, C>& A, double s) {
    Mat<R, C> M;
    for (std::size_t i = 0; i < R; i++){
      for (std::size_t j = 0; j < C; j++){
          M(i, j) = A(i, j) / s;
      }
    }
    return M;
}


// TODO 3: template <R, C> Mat<R, C> axpy(const Mat<R, C>& a, double s, const Mat<R, C>& b)
//   - Returns a + s*b element-wise. Use s = -1 for subtraction, s = 1 for addition.
template<std::size_t R, std::size_t C>
Mat<R, C> axpy(const Mat<R, C>& A, double s, const Mat<R, C>& B){
    Mat<R, C> M;
    for (std::size_t i = 0; i < R; i++){
      for (std::size_t j = 0; j < C; j++){
          M(i, j) = A(i, j) + s*B(i, j);
      }
    }
    return M;
}


// TODO 4: template <R, C> Mat<C, R> transpose(const Mat<R, C>& a)
template<std::size_t R, std::size_t C>
Mat<C, R> transpose(const Mat<R, C>& A){
    Mat<C, R> At;
    for (std::size_t i = 0; i < R; i++){
      for (std::size_t j = 0; j < C; j++){
          At(j, i) = A(i, j);  
      }
    }
    return At;
}

// TODO 5: template <R, C> double maxAbs(const Mat<R, C>& a)
//   - Largest |element|. You need it for the convergence check.
template <std::size_t R, std::size_t C>
double maxAbs(const Mat<R, C>& A) {
    double maxElem = 0.0;
    for (std::size_t i = 0; i < R; i++){
      for (std::size_t j = 0; j < C; j++){
          maxElem = std::max(maxElem, std::abs(A(i, j)));  
      }
    }
    return maxElem;
}

// TODO 6: template <std::size_t N> struct Lqr { Mat<1, N> K; Mat<N, N> P; int iters{}; };
template <std::size_t N>
struct Lqr { Mat<1, N> K; Mat<N, N> P; int iters{}; };

// TODO 7: template <std::size_t N>
//         std::optional<Lqr<N>> dlqr(const Mat<N,N>& A, const Mat<N,1>& B,
//                                    const Mat<N,N>& Q, double r,
//                                    double tol = 1e-10, int maxIter = 10000)
//   - Reject r unless r > 0. Write it as !(r > 0), which also rejects NaN.
//   - Precompute A' and B'. Set P = Q.
//   - Loop it = 1 .. maxIter:
//       BtP = B' P                     (1xN)
//       s   = r + (BtP * B)(0,0)       scalar, so no matrix inverse
//                                      (planted bug: forgetting r here)
//       K   = (BtP * A) / s            (divide each entry of row 0 by s)
//       Pn  = Q + A' P (A - B K)
//       Symmetrise: Pn = 0.5 (Pn + Pn')   removes round-off asymmetry
//       change = maxAbs(Pn - P); if it is not finite, return nullopt (diverged)
//       P = Pn
//       if change <= tol * max(1, maxAbs(P)), return Lqr{K, P, it}
//   - Running out of iterations means it did not converge: return nullopt.
template <std::size_t N>
std::optional<Lqr<N>> dlqr(const Mat<N, N>& A, const Mat<N, 1>& B, const Mat<N, N>& Q, double r, double tol = 1e-10, int maxIter = 10000 )  {
    if ( !(r > 0) ) return std::nullopt;
    const Mat<N, N> At = transpose(A);
    const Mat<1, N> Bt = transpose(B);
    
    // defining P
    Mat<N, N> P = Q;

    for(int itr = 1; itr <= maxIter; itr++) {
        Mat<1, N> BtP = Bt*P;
        double s = r + (BtP * B)(0, 0);
        Mat<1, N> K = (BtP * A) / s;
        Mat<N, N> Pn = axpy(Q, 1, At*P*axpy(A, -1, B*K));
        Pn = axpy(Pn, 1, transpose(Pn))/2;
        const double change = maxAbs(axpy(Pn, -1, P));
        if (!std::isfinite(change)) return std::nullopt;
        P = Pn;
        if (change <= tol * std::max(1.0, maxAbs(P))) return Lqr<N>{K, P, itr};
    }
    return std::nullopt;
}

// ---------------------------------------------------------------- tests
bool near(double a, double b, double tol) { return std::abs(a - b) <= tol; }

struct Plant { Mat<2, 2> A; Mat<2, 1> B; Mat<2, 2> Q; };
Plant lateral(double V) {                        // state: e_y, e_psi; input: delta
  const double Ts = 0.02, L = 3.0;
  Plant p;
  p.A.d = {{{1.0, V * Ts}, {0.0, 1.0}}};
  p.B.d = {{{0.5 * V * V * Ts * Ts / L}, {V * Ts / L}}};
  p.Q.d = {{{1.0, 0.0}, {0.0, 1.0}}};
  return p;
}

void scalarCaseIsGoldenRatio() {                 // a=b=q=r=1: P^2 = P + 1
  Mat<1, 1> one; one(0, 0) = 1.0;
  const auto s = dlqr<1>(one, one, one, 1.0);
  const double phi = 0.5 * (1.0 + std::sqrt(5.0));
  assert(s && near(s->P(0, 0), phi, 1e-8) && near(s->K(0, 0), phi - 1.0, 1e-8));
}
void closedLoopIsStable() {                      // Jury test for a 2x2 matrix
  for (double V : {2.0, 10.0, 30.0}) {
    const Plant p = lateral(V);
    const auto s = dlqr<2>(p.A, p.B, p.Q, 10.0);
    assert(s);
    const auto M = axpy(p.A, -1.0, p.B * s->K);
    const double tr = M(0, 0) + M(1, 1);
    const double det = M(0, 0) * M(1, 1) - M(0, 1) * M(1, 0);
    assert(std::abs(det) < 1.0 && std::abs(tr) < 1.0 + det);
  }
}
void costToGoMatchesSimulation() {               // sum of stage costs = x0' P x0
  const Plant p = lateral(10.0);
  const double r = 10.0;
  const auto s = dlqr<2>(p.A, p.B, p.Q, r);
  assert(s);
  Mat<2, 1> x; x(0, 0) = 1.0; x(1, 0) = -0.1;
  const double predicted = (transpose(x) * s->P * x)(0, 0);
  double J = 0.0;
  for (int k = 0; k < 5000; ++k) {
    const double u = -(s->K * x)(0, 0);
    J += (transpose(x) * p.Q * x)(0, 0) + r * u * u;
    x = axpy(p.A * x, u, p.B);
  }
  assert(near(J, predicted, 1e-6 * predicted));
}
void moreInputCostMeansLessGain() {
  const Plant p = lateral(10.0);
  const auto lo = dlqr<2>(p.A, p.B, p.Q, 1.0);
  const auto hi = dlqr<2>(p.A, p.B, p.Q, 100.0);
  assert(lo && hi && hi->K(0, 0) < lo->K(0, 0) && hi->K(0, 1) < lo->K(0, 1));
}
void reportsFailureInsteadOfGarbage() {
  Mat<1, 1> a, b, q; a(0, 0) = 2.0; q(0, 0) = 1.0;   // b = 0: unstable, no control
  assert(!dlqr<1>(a, b, q, 1.0));
  b(0, 0) = 1.0;
  assert(!dlqr<1>(a, b, q, 0.0));                // r must be positive
  assert(!dlqr<1>(a, b, q, std::nan("")));
}

int main() {
  scalarCaseIsGoldenRatio();
  closedLoopIsStable();
  costToGoMatchesSimulation();
  moreInputCostMeansLessGain();
  reportsFailureInsteadOfGarbage();
  const Plant p = lateral(10.0);
  const auto s = dlqr<2>(p.A, p.B, p.Q, 10.0);
  std::cout << "5 tests passed; K = [" << s->K(0, 0) << ", " << s->K(0, 1)
            << "] in " << s->iters << " iterations\n";
  // Expected: K = [0.301677, 1.37879] in 239 iterations
}
