// =============================================================================
// Drill 5: Thread-safe latest-value buffer                    (25 min budget)
// Prompt: "The estimator writes at 100 Hz and the controller reads at 50 Hz.
//          Share the state safely."
//
// Ask first (and propose):
//   - Every value or newest?    -> newest only (control wants the latest state)
//   - How old is too old?       -> a max age, checked by the reader
//   - May the reader block?     -> not in the control loop; timed wait for others
//
// Design: ONE slot + mutex (not a queue: a FIFO grows and the controller would
//         act on stale data). The value carries a timestamp and a sequence number.
//
// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -pthread p5.cpp -o p5
//        (also try -fsanitize=thread)
// =============================================================================

#undef NDEBUG
#include <cassert>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <optional>
#include <thread>
#include <utility>

using Clock = std::chrono::steady_clock;         // given: monotonic, never jumps back
using namespace std::chrono_literals;            // given: the tests use 5ms, 1h, ...

// ============================================================== YOUR CODE

// TODO: template <class T> class LatestValue
//
//   public:
//     struct Stamped { T value; Clock::time_point stamp; std::uint64_t seq; };
//
//     void store(T value, Clock::time_point stamp);
//       - In a scoped block, take a lock_guard, then
//         slot_ = Stamped{std::move(value), stamp, ++seq_}.
//       - Call cv_.notify_all() AFTER the lock is released, outside the block.
//
//     std::optional<Stamped> load() const;
//       - Lock, then return slot_ BY VALUE (a copy). Never return a reference
//         into shared state.
//       - Planted bug: no lock here. That is a data race: the program hangs at
//         -O2 and TSan flags it.
//
//     std::optional<Stamped> loadFresh(Clock::time_point now, Clock::duration maxAge) const;
//       - s = load(). If s exists and now - s->stamp > maxAge, reset s.
//       - Use strict >: a value exactly at the limit is still fresh (tested).
//       - Time is injected through now, so the tests need no sleeps.
//
//     std::optional<Stamped> waitNewer(std::uint64_t lastSeq, Clock::duration timeout) const;
//       - Take a unique_lock (condition variables need it, not lock_guard).
//       - Call cv_.wait_for(lock, timeout, predicate seq_ > lastSeq).
//         ALWAYS pass a predicate: it handles spurious wake-ups, and a store
//         that lands before the wait begins.
//       - If wait_for returns false (timed out), return nullopt. Otherwise
//         return slot_.
//
//   private:
//     mutable std::mutex m_;                    // mutable, so const readers can lock
//     mutable std::condition_variable cv_;
//     std::optional<Stamped> slot_;             // guarded by m_
//     std::uint64_t seq_{0};                    // guarded by m_

template <class T>
class LatestValue {
  public: 
    struct Stamped {
      T value;
      Clock::time_point stamp;
      std::uint_64 seq;
    };

    void store(T value, Clock::time_point stamp){
      {
        std::lock_guard<std::mutex> lock(m_);
        slot_ = Stamped{std::move(value), stamp, ++seq_};
      }
    }

  private:
    mutable std::mutex m_;
    mutable std::condition_variable cv_;
    std::optional<Stamped> slot_;
    std::uint64_t seq_{0};
}



// ---------------------------------------------------------------- tests
void emptyUntilFirstStore() {
  LatestValue<int> b;
  assert(!b.load() && !b.loadFresh(Clock::now(), 1h));
}
void newestWins() {
  LatestValue<int> b;
  const Clock::time_point t0{};
  b.store(1, t0);
  b.store(2, t0 + 10ms);
  const auto s = b.load();
  assert(s && s->value == 2 && s->seq == 2 && s->stamp == t0 + 10ms);
}
void staleValueIsRefused() {                     // time is injected: no sleeps
  LatestValue<int> b;
  const Clock::time_point t0{};
  b.store(7, t0);
  assert(b.loadFresh(t0 + 50ms, 50ms));          // exactly at the limit: ok
  assert(!b.loadFresh(t0 + 51ms, 50ms));
}
void waitTimesOutWithoutNewData() {
  LatestValue<int> b;
  b.store(1, Clock::now());
  assert(!b.waitNewer(1, 5ms));                  // seq 1 was already seen
  assert(b.waitNewer(0, 5ms)->value == 1);       // already newer: no wait
}
void waitWakesOnStore() {
  LatestValue<int> b;
  std::thread producer([&] { b.store(42, Clock::now()); });
  const auto s = b.waitNewer(0, 5s);
  producer.join();
  assert(s && s->value == 42);
}
void readerNeverSeesTornOrOlderData() {
  struct Pair { std::int64_t a{}, b{}; };        // invariant: b == -a
  LatestValue<Pair> buf;
  constexpr std::int64_t kN = 100000;
  std::thread producer([&] {
    for (std::int64_t i = 1; i <= kN; ++i) buf.store({i, -i}, Clock::time_point{});
  });
  std::int64_t last = 0;
  while (last < kN) {
    if (const auto s = buf.load()) {
      assert(s->value.b == -s->value.a);         // not torn
      assert(s->value.a >= last);                // never goes backwards
      last = s->value.a;
    }
  }
  producer.join();
}

int main() {
  emptyUntilFirstStore();
  newestWins();
  staleValueIsRefused();
  waitTimesOutWithoutNewData();
  waitWakesOnStore();
  readerNeverSeesTornOrOlderData();
  std::cout << "6 tests passed\n";
}
