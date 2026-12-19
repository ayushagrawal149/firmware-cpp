/*
 * =============================================================================
 *  007_CircularBuffer / Problem 02 : Lock-Free SPSC Ring Buffer (ISR -> Loop)
 *  Source : Motion Control firmware (Medium-Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  An encoder interrupt (the single PRODUCER) hands samples to the motion
 *  control loop (the single CONSUMER). An interrupt may never block or take
 *  a mutex, so the hand-off is a lock-free single-producer single-consumer
 *  (SPSC) ring buffer.
 *
 *  Design rules
 *    - template <typename T, std::size_t N>; N must be a power of two
 *      (static_assert) so that "index % N" becomes "index & (N - 1)".
 *    - head_ (next write) and tail_ (next read) are std::atomic<std::size_t>
 *      that only ever INCREASE; the slot is index & kMask. Then
 *          size = head - tail       full  = size == N      empty = size == 0
 *      and all N slots are usable (no wasted slot).
 *    - Only the producer writes head_; only the consumer writes tail_.
 *    - Memory ordering:
 *        producer: load tail_ (acquire) -> write slot -> store head_ (release)
 *        consumer: load head_ (acquire) -> read slot  -> store tail_ (release)
 *      Each side may load ITS OWN index with relaxed ordering.
 *
 *  API
 *    bool tryPush(const T& item)      false when full
 *    std::optional<T> tryPop()        nullopt when empty
 *    std::size_t size() const, bool empty() const, bool full() const
 *
 *  EXAMPLE  (SpscRingBuffer<int, 4>)
 *    push 1, 2, 3, 4 -> true;  push 5 -> false
 *    pop -> 1;  push 5 -> true;  pop x4 -> 2, 3, 4, 5;  pop -> nullopt
 *
 *  TARGET : O(1) wait-free push/pop, no locks, no dynamic allocation
 * =============================================================================
 */

#include <atomic>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <thread>

template <typename T, std::size_t N>
class SpscRingBuffer {
    static_assert(N > 0 && (N & (N - 1)) == 0, "N must be a power of two");

public:
    bool tryPush(const T& item) {
        // TODO: head = head_ (relaxed), tail = tail_ (acquire)
        //       full? -> false
        //       slots_[head & kMask] = item; head_.store(head + 1, release)
        (void)item;
        return false;
    }

    std::optional<T> tryPop() {
        // TODO: mirror image of tryPush
        return std::nullopt;
    }

    std::size_t size() const {
        // TODO: head_ - tail_ (both acquire)
        return 0;
    }

    bool empty() const { return size() == 0; }
    bool full() const { return size() == N; }

private:
    static constexpr std::size_t kMask = N - 1;
    T slots_[N]{};
    std::atomic<std::size_t> head_{0};
    std::atomic<std::size_t> tail_{0};
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    SpscRingBuffer<int, 4> rb;
    check(rb.empty() && !rb.tryPop(), "starts empty");
    check(rb.tryPush(1) && rb.tryPush(2) && rb.tryPush(3) && rb.tryPush(4), "fill all N slots");
    check(rb.full() && !rb.tryPush(5), "full rejects");
    auto first = rb.tryPop();
    check(first && *first == 1 && rb.tryPush(5), "pop frees a slot");

    bool order = true;
    for (int expected = 2; expected <= 5; ++expected) {
        auto v = rb.tryPop();
        order = order && v && *v == expected;
    }
    check(order && rb.empty(), "FIFO across the wrap");

    // Two threads: producer pushes 0..kCount-1, consumer checks the order.
    // Both threads give up after 5 s, so a broken buffer fails instead of hanging.
    constexpr int kCount = 200000;
    SpscRingBuffer<int, 64> shared;
    long long sum = 0;
    bool inOrder = true;
    std::atomic<bool> timedOut{false};
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    auto expired = [&] {
        if (std::chrono::steady_clock::now() > deadline) timedOut = true;
        return timedOut.load();
    };
    std::thread consumer([&] {
        int expected = 0;
        while (expected < kCount && !expired()) {
            if (auto v = shared.tryPop()) {
                inOrder = inOrder && (*v == expected);
                sum += *v;
                ++expected;
            }
        }
    });
    std::thread producer([&] {
        for (int i = 0; i < kCount; ++i) {
            while (!shared.tryPush(i)) {  // spin: buffer full
                if (expired()) return;
            }
        }
    });
    producer.join();
    consumer.join();
    check(!timedOut && inOrder && sum == static_cast<long long>(kCount) * (kCount - 1) / 2,
          "two-thread stress test (5 s limit)");
    return 0;
}
