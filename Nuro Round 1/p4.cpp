// =============================================================================
// Drill 4: K-way merge of timestamped records                 (25 min budget)
// Prompt: "Merge several sensor logs into one time-ordered replay."
//
// Ask first (and propose):
//   - Each stream sorted?       -> yes, and verify it once
//   - Equal timestamps?         -> lower stream id first (deterministic replay)
//   - In memory or streamed?    -> a next() interface works for both
//   - Time type?                -> int64_t nanoseconds (doubles make ties unreliable)
//
// Algorithm: a min-heap holding one head per non-empty stream. Pop the
// smallest, then push that stream's next record.
// Invariant: the heap holds the earliest remaining record of every stream.
// Cost: O(N log k) time, O(k) extra space.
//
// Build: g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow p4.cpp -o p4
// =============================================================================

#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <queue>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ============================================================== YOUR CODE

// TODO 1: struct Record { std::int64_t tNs{}; std::string payload; };
//   - Aggregate in the order {tNs, payload}. The tests write {1, "a"}.
struct Record {
  std::int64_t tNs{};
  std::string payload;
};

// TODO 2: struct Merged { std::size_t stream{}; Record record; };
//   - stream = which log the record came from.
struct Merged {
    std::size_t stream{};
    Record record;
};

// TODO 3: class StreamMerger
//   public:
//     explicit StreamMerger(std::vector<std::vector<Record>> streams);
//       - Take the streams by value and std::move them into the member.
//       - For each stream, check std::is_sorted by tNs (use a lambda).
//         If one is not sorted, throw std::invalid_argument.
//       - If the stream is non-empty, push the head {v[0].tNs, s, 0} onto the heap.
//
//     std::optional<Merged> next();
//       - If the heap is empty, return nullopt. Keep returning nullopt after
//         that (the tests call it twice).
//       - Copy top(), then pop().
//       - Build Merged{stream, std::move(record)}. Move the payload out once.
//       - If that stream has a record at index + 1, push its head.
//
//   private:
//     struct Head { std::int64_t tNs; std::size_t stream, index; };
//       - Store INDICES in the heap, not records, so heap moves never copy
//         payloads.
//     struct Later { bool operator()(const Head& a, const Head& b) const; };
//       - std::priority_queue is a MAX-heap, so the comparator must mean
//         "a comes later than b":
//           if the times differ, return a.tNs > b.tNs
//           otherwise return a.stream > b.stream   <- tie-break
//                                     (planted bug: leaving out this tie-break)
//       - Use strict > only, never >= (strict weak ordering, or it is UB).
//     std::vector<std::vector<Record>> streams_;
//     std::priority_queue<Head, std::vector<Head>, Later> heap_;
class StreamMerger {
  
}



// ---------------------------------------------------------------- tests
std::string drain(StreamMerger m) {
  std::string s;
  while (auto r = m.next()) s += r->record.payload;
  return s;
}

void noStreamsAndEmptyStreams() {
  assert(drain(StreamMerger({})).empty());
  assert(drain(StreamMerger({{}, {}, {}})).empty());
}
void interleavesByTime() {
  assert(drain(StreamMerger({{{1, "a"}, {4, "d"}, {5, "e"}},
                             {{2, "b"}, {6, "f"}},
                             {{3, "c"}}})) == "abcdef");
}
void emptyStreamAmongFullOnes() {
  assert(drain(StreamMerger({{}, {{2, "b"}}, {}, {{1, "a"}}})) == "ab");
}
void tiesGoToLowerStreamAndStayStable() {
  assert(drain(StreamMerger({{{7, "a"}, {7, "b"}}, {{7, "c"}}, {{7, "d"}}})) == "abcd");
}
void reportsSourceStream() {
  StreamMerger m({{{5, "x"}}, {{1, "y"}}});
  assert(m.next()->stream == 1);
  assert(m.next()->stream == 0);
  assert(!m.next() && !m.next());                // stays exhausted
}
void unsortedInputThrows() {
  bool threw = false;
  try { StreamMerger m({{{2, "b"}, {1, "a"}}}); }
  catch (const std::invalid_argument&) { threw = true; }
  assert(threw);
}
void matchesStableSortOnRandomData() {           // brute-force oracle
  std::mt19937 rng(42);
  for (int trial = 0; trial < 200; ++trial) {
    std::vector<std::vector<Record>> in(rng() % 6);
    std::vector<Record> all;
    for (std::size_t s = 0; s < in.size(); ++s) {
      std::int64_t t = 0;
      const std::size_t n = rng() % 20;
      for (std::size_t i = 0; i < n; ++i) {
        t += static_cast<std::int64_t>(rng() % 3);          // many ties
        in[s].push_back({t, std::to_string(s) + ":" + std::to_string(i) + " "});
      }
      all.insert(all.end(), in[s].begin(), in[s].end());
    }
    std::stable_sort(all.begin(), all.end(), [](const Record& a, const Record& b) {
      return a.tNs < b.tNs; });
    std::string want;
    for (const auto& r : all) want += r.payload;
    assert(drain(StreamMerger(in)) == want);
  }
}

int main() {
  noStreamsAndEmptyStreams();
  interleavesByTime();
  emptyStreamAmongFullOnes();
  tiesGoToLowerStreamAndStayStable();
  reportsSourceStream();
  unsortedInputThrows();
  matchesStableSortOnRandomData();
  std::cout << "7 tests passed\n";
}
