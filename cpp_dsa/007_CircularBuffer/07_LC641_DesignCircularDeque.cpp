/*
 * =============================================================================
 *  007_CircularBuffer / Problem 07 : Design Circular Deque
 *  Source : LeetCode 641 (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Design your implementation of the circular double-ended queue (deque).
 *
 *  Implement the MyCircularDeque class:
 *    MyCircularDeque(int k)    initialise the deque with a maximum size of k
 *    bool insertFront(int v)   add an item at the front; true if successful
 *    bool insertLast(int v)    add an item at the rear;  true if successful
 *    bool deleteFront()        delete an item from the front; true if successful
 *    bool deleteLast()         delete an item from the rear;  true if successful
 *    int getFront()            front item, or -1 if empty
 *    int getRear()             last item,  or -1 if empty
 *    bool isEmpty()
 *    bool isFull()
 *  Do not use std::deque or any other built-in queue.
 *
 *  EXAMPLE
 *    MyCircularDeque d(3);
 *    d.insertLast(1)  -> true      d.insertLast(2)  -> true
 *    d.insertFront(3) -> true      d.insertFront(4) -> false (full)
 *    d.getRear()      -> 2         d.isFull()       -> true
 *    d.deleteLast()   -> true      d.insertFront(4) -> true
 *    d.getFront()     -> 4
 *
 *  CONSTRAINTS
 *    1 <= k <= 1000, 0 <= value <= 1000, at most 2000 calls
 *
 *  TARGET : O(1) per operation. Watch the decrement-with-wrap on the front
 *           index: (head + k - 1) % k, never (head - 1) % k with unsigned types.
 * =============================================================================
 */
