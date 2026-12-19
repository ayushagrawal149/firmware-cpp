/*
 * =============================================================================
 *  014_UnionFind / Problem 03 : Robot Communication Cluster Tracker
 *  Source : Motion Planning / Multi-Robot Systems (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A swarm of exploration robots uses short-range radios with range R. Two
 *  robots whose distance is <= R can talk directly; messages can be RELAYED,
 *  so robots in the same connected group (cluster) can all reach each other.
 *
 *  Robots are deployed one at a time and stay where they are deployed.
 *  Implement CommClusterTracker(range):
 *    addRobot(id, x, y)       ids are unique; link it to every robot already
 *                             deployed within range (throw on duplicate id)
 *    clusterCount()
 *    canCommunicate(a, b)     directly or through relays
 *    clusters()               every cluster as a sorted list of ids; clusters
 *                             ordered by their smallest id
 *  Robot ids are arbitrary ints (not 0..n-1): map them to dense indices.
 *
 *  EXAMPLE  (range 10)
 *    0 at (0,0)   1 at (6,8)   (distance exactly 10 -> linked)
 *    2 at (20,0)  3 at (26,0)  4 at (100,100)
 *    clusters() = [0,1] [2,3] [4]          canCommunicate(0, 2) = false
 *    add 5 at (13,4)  (8.06 from robot 1 and from robot 2: a relay)
 *    clusters() = [0,1,2,3,5] [4]          canCommunicate(0, 3) = true
 *
 *  TARGET : addRobot O(n * alpha) (compare with every deployed robot);
 *           queries O(alpha).
 *  FOLLOW-UP : with 10^5 robots, use the spatial hash from
 *              008_HashTable/02 to only compare with nearby robots.
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

class DisjointSet {
public:
    // Grows on demand, because robots arrive one at a time.
    int add() {
        int id = static_cast<int>(parent_.size());
        parent_.push_back(id);
        size_.push_back(1);
        ++components_;
        return id;
    }

    int find(int x) {
        // TODO: path compression
        return x;   // placeholder (safe index) - replace with the real find
    }

    bool unite(int a, int b) {
        // TODO: union by size; keep components_ up to date
        (void)a;
        (void)b;
        return false;
    }

    int components() const { return components_; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    int components_ = 0;
};

class CommClusterTracker {
public:
    explicit CommClusterTracker(double range) : range_(range) {}

    void addRobot(int id, double x, double y) {
        // TODO 1: duplicate id -> throw std::invalid_argument
        // TODO 2: idx = dsu_.add(); remember id <-> idx and the position
        // TODO 3: unite with every earlier robot within range
        //         (compare SQUARED distances with range_ * range_)
        (void)id;
        (void)x;
        (void)y;
    }

    int clusterCount() const { return dsu_.components(); }

    bool canCommunicate(int a, int b) {
        // TODO: unknown ids -> throw std::invalid_argument
        (void)a;
        (void)b;
        return false;
    }

    std::vector<std::vector<int>> clusters() {
        // TODO: group ids by root (std::map<int, std::vector<int>>), sort each
        //       group, then order the groups by their first id
        return {};
    }

private:
    struct Robot {
        int id;
        double x;
        double y;
    };

    double range_;
    DisjointSet dsu_;
    std::vector<Robot> robots_;               // index = dense dsu index
    std::unordered_map<int, int> indexOf_;    // robot id -> dense index
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    using Groups = std::vector<std::vector<int>>;
    CommClusterTracker t(10.0);
    t.addRobot(0, 0, 0);
    t.addRobot(1, 6, 8);
    t.addRobot(2, 20, 0);
    t.addRobot(3, 26, 0);
    t.addRobot(4, 100, 100);

    check(t.clusterCount() == 3, "three clusters");
    check(t.clusters() == Groups{{0, 1}, {2, 3}, {4}}, "cluster contents");
    check(t.canCommunicate(0, 1) && !t.canCommunicate(0, 2), "direct link at exactly R");

    t.addRobot(5, 13, 4);
    check(t.clusterCount() == 2, "relay merges clusters");
    check(t.clusters() == Groups{{0, 1, 2, 3, 5}, {4}}, "merged contents");
    check(t.canCommunicate(0, 3), "communication through relays");

    t.addRobot(-7, 100, 105);
    check(t.clusters() == Groups{{-7, 4}, {0, 1, 2, 3, 5}}, "arbitrary ids, ordered by smallest id");

    bool dup = false;
    try { t.addRobot(3, 0, 0); } catch (const std::invalid_argument&) { dup = true; }
    check(dup, "duplicate id rejected");
    return 0;
}
