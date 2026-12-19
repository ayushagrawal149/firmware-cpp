/*
 * =============================================================================
 *  009_BinaryTree / Problem 02 : Bounding Volume Hierarchy for Collision Queries
 *  Source : Motion Planning / Collision Checking (Medium-Hard)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Motion planners spend most of their time asking "does this robot footprint
 *  hit anything?". A BOUNDING VOLUME HIERARCHY (BVH) is a binary tree where
 *  every node stores an axis-aligned bounding box (AABB) that encloses all
 *  obstacles below it. A query descends only into children whose box
 *  overlaps the query box, skipping whole regions at once.
 *
 *  Build (top-down, recursive):
 *    - node bounds = union of all its obstacles' boxes
 *    - if the node has <= maxLeafSize obstacles -> LEAF (store them)
 *    - otherwise split the obstacles in half at the MEDIAN of their box
 *      centres along the LONGEST axis of the node bounds (std::nth_element),
 *      recurse left and right
 *
 *  Query(box): ids of every obstacle whose box overlaps `box`, sorted
 *  ascending. Count every node whose bounds you test (lastVisitedNodes()) so
 *  you can see the pruning.
 *
 *  Also: height() (a single leaf has height 1, empty tree 0) and nodeCount().
 *
 *  EXAMPLE
 *    8 obstacles, id i has box x [10i, 10i+5], y [0, 5]   (i = 0..7)
 *    maxLeafSize 2 -> nodeCount 7, height 3
 *    query x [12, 33] y [1, 2]  -> [1, 2, 3]
 *    query x [0, 1]   y [0, 1]  -> [0]   (visits 5 of the 7 nodes)
 *
 *  TARGET : O(n log n) build, roughly O(log n + hits) per query
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct AABB {
    double minX = 0, minY = 0, maxX = 0, maxY = 0;

    bool overlaps(const AABB& o) const {
        return minX <= o.maxX && o.minX <= maxX && minY <= o.maxY && o.minY <= maxY;
    }
    AABB merged(const AABB& o) const {
        return {std::min(minX, o.minX), std::min(minY, o.minY),
                std::max(maxX, o.maxX), std::max(maxY, o.maxY)};
    }
    double centerX() const { return 0.5 * (minX + maxX); }
    double centerY() const { return 0.5 * (minY + maxY); }
};

struct Obstacle {
    int id = 0;
    AABB box;
};

class BvhTree {
public:
    explicit BvhTree(std::vector<Obstacle> obstacles, std::size_t maxLeafSize = 2)
        : maxLeafSize_(maxLeafSize) {
        if (!obstacles.empty()) root_ = build(obstacles.begin(), obstacles.end());
    }

    std::vector<int> query(const AABB& box) const {
        visited_ = 0;
        std::vector<int> hits;
        query(root_.get(), box, hits);
        std::sort(hits.begin(), hits.end());
        return hits;
    }

    std::size_t lastVisitedNodes() const { return visited_; }

    int height() const { return height(root_.get()); }

    std::size_t nodeCount() const { return nodeCount(root_.get()); }

private:
    struct Node {
        AABB bounds;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        std::vector<Obstacle> items;   // only filled in leaves
        bool isLeaf() const { return !left && !right; }
    };

    using Iter = std::vector<Obstacle>::iterator;

    std::unique_ptr<Node> build(Iter first, Iter last) {
        // TODO 1: create a node, compute bounds over [first, last)
        // TODO 2: if count <= maxLeafSize_ -> copy items into the leaf, return
        // TODO 3: pick the longest axis, mid = first + count / 2,
        //         std::nth_element(first, mid, last, compare-by-centre-on-axis)
        // TODO 4: node->left = build(first, mid); node->right = build(mid, last)
        (void)first;
        (void)last;
        return nullptr;
    }

    void query(const Node* node, const AABB& box, std::vector<int>& hits) const {
        // TODO: null -> return; ++visited_; prune if bounds don't overlap;
        //       leaf -> test each item; else recurse into both children
        (void)node;
        (void)box;
        (void)hits;
    }

    int height(const Node* node) const {
        // TODO
        (void)node;
        return -1;
    }

    std::size_t nodeCount(const Node* node) const {
        // TODO
        (void)node;
        return 0;
    }

    std::size_t maxLeafSize_;
    std::unique_ptr<Node> root_;
    mutable std::size_t visited_ = 0;   // statistics only, so const queries may update it
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    std::vector<Obstacle> obs;
    for (int i = 0; i < 8; ++i) obs.push_back({i, {10.0 * i, 0.0, 10.0 * i + 5.0, 5.0}});

    BvhTree bvh(obs, 2);
    check(bvh.nodeCount() == 7, "node count");
    check(bvh.height() == 3, "height");

    check(bvh.query({12, 1, 33, 2}) == std::vector<int>{1, 2, 3}, "range query");
    check(bvh.query({0, 0, 1, 1}) == std::vector<int>{0}, "single hit");
    check(bvh.lastVisitedNodes() == 5, "pruned traversal visits 5 nodes");
    check(bvh.query({100, 100, 110, 110}).empty() && bvh.lastVisitedNodes() == 1,
          "miss pruned at the root");
    check(bvh.query({-100, -100, 1000, 1000}).size() == 8, "query covering everything");

    BvhTree empty(std::vector<Obstacle>{});
    check(empty.query({0, 0, 1, 1}).empty() && empty.height() == 0, "empty tree");

    BvhTree single(std::vector<Obstacle>{{42, {0, 0, 1, 1}}});
    check(single.height() == 1 && single.query({0.5, 0.5, 2, 2}) == std::vector<int>{42},
          "single obstacle");
    return 0;
}
