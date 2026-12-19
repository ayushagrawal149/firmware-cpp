/*
 * =============================================================================
 *  003_LinkedList / Problem 02 : Mission Waypoint List
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A drone mission is an ordered list of waypoints that the operator edits
 *  while the mission is being planned: waypoints are appended, inserted after
 *  an existing one, and removed. When the mission is aborted the drone must
 *  fly the same waypoints back in reverse order.
 *
 *  Implement a singly linked list WaypointList (raw pointers, you own the
 *  memory) that supports:
 *    pushBack(wp)            O(1)  (keep a tail pointer!)
 *    insertAfter(id, wp)     O(n)  false if id is not found
 *    remove(id)              O(n)  false if id is not found
 *    reverse()               O(n), O(1) extra memory, in place
 *    pathLength()            sum of Euclidean distances between neighbours
 *    nearest(x, y)           waypoint closest to (x, y), nullopt if empty
 *    ids(), size()
 *
 *  The classic bugs this problem is designed to expose: forgetting to update
 *  tail_ when removing the last node, after reverse(), or when inserting
 *  after the tail.
 *
 *  EXAMPLE
 *    pushBack 1(0,0), 2(3,0), 3(3,4)        pathLength = 7
 *    insertAfter(1, 9(0,4))  -> 1 9 2 3     pathLength = 4 + 5 + 4 = 13
 *    remove(3)               -> 1 9 2
 *    pushBack 4(6,0)         -> 1 9 2 4
 *    reverse()               -> 4 2 9 1
 *
 *  TARGET : complexities listed above
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct Waypoint {
    int id;
    double x;
    double y;
};

class WaypointList {
public:
    WaypointList() = default;

    ~WaypointList() {
        // TODO: free every node
    }

    WaypointList(const WaypointList&) = delete;
    WaypointList& operator=(const WaypointList&) = delete;

    void pushBack(const Waypoint& wp) {
        // TODO
        (void)wp;
    }

    bool insertAfter(int afterId, const Waypoint& wp) {
        // TODO: use find(); remember tail_ if inserting after the last node
        (void)afterId;
        (void)wp;
        return false;
    }

    bool remove(int id) {
        // TODO: track the previous node; handle head, middle and tail removal
        (void)id;
        return false;
    }

    void reverse() {
        // TODO: three-pointer reversal (prev, cur, next); swap head_/tail_ roles
    }

    double pathLength() const {
        // TODO
        return 0.0;
    }

    std::optional<Waypoint> nearest(double x, double y) const {
        // TODO
        (void)x;
        (void)y;
        return std::nullopt;
    }

    std::vector<int> ids() const {
        std::vector<int> out;
        for (Node* n = head_; n != nullptr; n = n->next) out.push_back(n->wp.id);
        return out;
    }

    std::size_t size() const { return size_; }

private:
    struct Node {
        Waypoint wp;
        Node* next = nullptr;
    };

    Node* find(int id) const {
        // TODO
        (void)id;
        return nullptr;
    }

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    WaypointList m;
    m.pushBack({1, 0, 0});
    m.pushBack({2, 3, 0});
    m.pushBack({3, 3, 4});
    check(m.ids() == std::vector<int>{1, 2, 3}, "pushBack order");
    check(near(m.pathLength(), 7.0), "path length");

    check(m.insertAfter(1, {9, 0, 4}), "insertAfter found");
    check(m.ids() == std::vector<int>{1, 9, 2, 3}, "insertAfter order");
    check(near(m.pathLength(), 13.0), "path length after insert");
    check(!m.insertAfter(42, {10, 0, 0}), "insertAfter missing id");

    check(m.remove(3), "remove tail");
    m.pushBack({4, 6, 0});
    check(m.ids() == std::vector<int>{1, 9, 2, 4}, "tail updated after removing tail");

    m.reverse();
    check(m.ids() == std::vector<int>{4, 2, 9, 1}, "reverse");
    m.pushBack({5, 10, 10});
    check(m.ids() == std::vector<int>{4, 2, 9, 1, 5}, "tail updated after reverse");

    check(m.remove(4), "remove head");
    check(m.ids() == std::vector<int>{2, 9, 1, 5} && m.size() == 4, "head removed");
    check(!m.remove(42), "remove missing id");

    auto n = m.nearest(3.1, 0.2);
    check(n && n->id == 2, "nearest waypoint");

    WaypointList empty;
    empty.reverse();
    check(!empty.nearest(0, 0) && near(empty.pathLength(), 0.0), "empty list is safe");
    return 0;
}
