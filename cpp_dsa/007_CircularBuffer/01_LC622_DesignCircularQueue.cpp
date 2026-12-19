/*
 * =============================================================================
 *  007_CircularBuffer / Problem 01 : Design Circular Queue
 *  Source : LeetCode 622 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Design your implementation of the circular queue. The circular queue is a
 *  linear data structure in which the operations are performed based on FIFO
 *  principle, and the last position is connected back to the first position
 *  to make a circle ("ring buffer"). Its benefit: the space in front of the
 *  queue freed by dequeues can be reused.
 *
 *    MyCircularQueue(k) : initialise with capacity k
 *    int Front()        : front item, or -1 if empty
 *    int Rear()         : last item, or -1 if empty
 *    bool enQueue(v)    : insert; true if successful
 *    bool deQueue()     : delete the front; true if successful
 *    bool isEmpty(), bool isFull()
 *  You must solve it without using the built-in queue data structure.
 *
 *  EXAMPLE
 *    MyCircularQueue q(3);
 *    q.enQueue(1) -> true   q.enQueue(2) -> true   q.enQueue(3) -> true
 *    q.enQueue(4) -> false  q.Rear() -> 3          q.isFull() -> true
 *    q.deQueue()  -> true   q.enQueue(4) -> true   q.Rear() -> 4
 *
 *  CONSTRAINTS
 *    1 <= k <= 1000, 0 <= value <= 1000, at most 3000 calls
 *
 *  TARGET : O(1) for every operation, using head index + count (no "waste
 *           one slot" trick needed)
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <vector>

class MyCircularQueue {
public:
    explicit MyCircularQueue(int k) : data_(static_cast<std::size_t>(k)) {}

    bool enQueue(int value) {
        // TODO: write at (head_ + count_) % capacity
        (void)value;
        return false;
    }

    bool deQueue() {
        // TODO: advance head_ with wrap-around
        return false;
    }

    int Front() const {
        // TODO
        return -2;
    }

    int Rear() const {
        // TODO: index (head_ + count_ - 1) % capacity
        return -2;
    }

    bool isEmpty() const {
        // TODO
        return false;
    }

    bool isFull() const {
        // TODO
        return false;
    }

private:
    std::vector<int> data_;
    std::size_t head_ = 0;    // index of the front element
    std::size_t count_ = 0;   // number of stored elements
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    MyCircularQueue q(3);
    check(q.isEmpty() && q.Front() == -1 && q.Rear() == -1, "empty queue");
    check(q.enQueue(1) && q.enQueue(2) && q.enQueue(3), "fill to capacity");
    check(!q.enQueue(4), "reject when full");
    check(q.Rear() == 3 && q.isFull(), "rear and full");
    check(q.deQueue() && q.enQueue(4), "dequeue then enqueue");
    check(q.Rear() == 4 && q.Front() == 2, "wrap-around indices");

    check(q.deQueue() && q.deQueue() && q.deQueue(), "drain");
    check(!q.deQueue() && q.isEmpty(), "dequeue on empty");

    bool fifo = true;
    for (int i = 0; i < 100; ++i) {
        fifo = fifo && q.enQueue(i);
        fifo = fifo && q.Front() == i;
        fifo = fifo && q.deQueue();
    }
    check(fifo, "many wrap-arounds keep FIFO order");
    return 0;
}
