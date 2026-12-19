/*
 * =============================================================================
 *  003_LinkedList / Problem 01 : LRU Cache
 *  Source : LeetCode 146 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Design a data structure that follows the constraints of a Least Recently
 *  Used (LRU) cache.
 *    LRUCache(int capacity) : initialise with a positive capacity.
 *    int get(int key)       : return the value of the key if it exists,
 *                             otherwise -1. Marks the key as most recent.
 *    void put(int key, int value) : update the value if the key exists,
 *                             otherwise insert it. If the number of keys
 *                             exceeds capacity, evict the least recently
 *                             used key. Marks the key as most recent.
 *  get and put must each run in O(1) average time.
 *
 *  Motion angle: inverse-kinematics solutions for frequently visited poses
 *  are cached exactly like this on a robot controller.
 *
 *  EXAMPLE
 *    LRUCache c(2);
 *    c.put(1,1); c.put(2,2); c.get(1) -> 1
 *    c.put(3,3)        // evicts key 2
 *    c.get(2) -> -1
 *    c.put(4,4)        // evicts key 1
 *    c.get(1) -> -1;  c.get(3) -> 3;  c.get(4) -> 4
 *
 *  CONSTRAINTS
 *    1 <= capacity <= 3000, 0 <= key <= 10^4, up to 2 * 10^5 calls
 *
 *  TARGET : O(1) get/put using a hash map + doubly linked list with sentinels
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <unordered_map>

class LRUCache {
public:
    explicit LRUCache(int capacity) : capacity_(capacity) {
        head_.next = &tail_;   // sentinel nodes: list is head_ <-> ... <-> tail_
        tail_.prev = &head_;   // most recent sits right after head_
    }

    ~LRUCache() {
        // TODO: delete every real node between head_ and tail_
    }

    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    int get(int key) {
        // TODO: look up in index_; if found move node to front and return value
        (void)key;
        return -1;
    }

    void put(int key, int value) {
        // TODO: existing key -> update value + move to front
        //       new key      -> create node, pushFront, index it;
        //                       if size > capacity_ -> popBack, erase from index_, delete
        (void)key;
        (void)value;
    }

private:
    struct Node {
        int key = 0;
        int value = 0;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    void unlink(Node* n) {
        // TODO: connect n->prev and n->next to each other
        (void)n;
    }

    void pushFront(Node* n) {
        // TODO: insert n right after head_
        (void)n;
    }

    Node* popBack() {
        // TODO: unlink and return the node right before tail_ (never a sentinel)
        return nullptr;
    }

    int capacity_;
    Node head_;
    Node tail_;
    std::unordered_map<int, Node*> index_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    LRUCache c(2);
    c.put(1, 1);
    c.put(2, 2);
    check(c.get(1) == 1, "get existing");
    c.put(3, 3);
    check(c.get(2) == -1, "key 2 evicted");
    c.put(4, 4);
    check(c.get(1) == -1, "key 1 evicted");
    check(c.get(3) == 3, "key 3 present");
    check(c.get(4) == 4, "key 4 present");

    c.put(3, 30);
    check(c.get(3) == 30, "update existing key");
    c.put(5, 5);              // 4 is least recent now
    check(c.get(4) == -1, "update refreshed recency");
    check(c.get(3) == 30 && c.get(5) == 5, "survivors intact");

    LRUCache one(1);
    one.put(7, 7);
    one.put(8, 8);
    check(one.get(7) == -1 && one.get(8) == 8, "capacity 1");
    return 0;
}
