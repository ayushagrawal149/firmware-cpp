/*
 * =============================================================================
 *  012_Graph / Problem 02 : Warehouse Roadmap (Adjacency List, BFS + DFS)
 *  Source : Motion Planning (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Mobile robots in a warehouse drive between named STATIONS along
 *  CORRIDORS. The roadmap is an undirected graph stored as an ADJACENCY LIST
 *  (station names are mapped to integer ids internally).
 *
 *  Implement WarehouseRoadmap:
 *    addStation(name)            returns its id (existing name -> same id)
 *    addCorridor(a, b)           undirected; creates missing stations;
 *                                ignores duplicates; throws for a == b
 *    removeCorridor(a, b)        false if there was no such corridor
 *    shortestRoute(a, b)         BFS: station names from a to b with the
 *                                FEWEST corridors; empty if unreachable
 *    reachableFrom(a)            DFS (ITERATIVE, explicit stack): every
 *                                station reachable from a, sorted by name
 *    componentCount()            number of connected components
 *    isConnected()               true when there is at most one component
 *  Unknown station names in queries -> throw std::invalid_argument.
 *  Neighbours are explored in the order the corridors were added.
 *
 *  EXAMPLE
 *    corridors: A-B  B-C  C-D  A-E  E-D  F-G
 *    shortestRoute(A, D) = A E D        (2 corridors, not A B C D)
 *    reachableFrom(A)    = A B C D E
 *    componentCount()    = 2            isConnected() = false
 *    removeCorridor(E, D); shortestRoute(A, D) = A B C D
 *    shortestRoute(A, F) = []           (different component)
 *
 *  TARGET : O(V + E) for every traversal
 * =============================================================================
 */

#include <algorithm>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

class WarehouseRoadmap {
public:
    int addStation(const std::string& name) {
        auto it = ids_.find(name);
        if (it != ids_.end()) return it->second;
        int id = static_cast<int>(names_.size());
        ids_[name] = id;
        names_.push_back(name);
        adj_.emplace_back();
        return id;
    }

    void addCorridor(const std::string& a, const std::string& b) {
        // TODO: throw if a == b; addStation both; skip if already adjacent;
        //       push each id into the other's adjacency list
        (void)a;
        (void)b;
    }

    bool removeCorridor(const std::string& a, const std::string& b) {
        // TODO: erase b from adj_[a] and a from adj_[b] (std::find + erase)
        (void)a;
        (void)b;
        return false;
    }

    std::vector<std::string> shortestRoute(const std::string& from, const std::string& to) const {
        // TODO: BFS from idOf(from) with a parent array; rebuild the path
        (void)from;
        (void)to;
        return {"not implemented"};
    }

    std::vector<std::string> reachableFrom(const std::string& from) const {
        // TODO: iterative DFS with std::stack<int> and a visited vector;
        //       collect names, sort them
        (void)from;
        return {};
    }

    int componentCount() const {
        // TODO: loop over every station; start a traversal from each
        //       unvisited one and count how many traversals you started
        return -1;
    }

    bool isConnected() const { return componentCount() <= 1; }

private:
    int idOf(const std::string& name) const {
        auto it = ids_.find(name);
        if (it == ids_.end()) throw std::invalid_argument("unknown station " + name);
        return it->second;
    }

    std::unordered_map<std::string, int> ids_;
    std::vector<std::string> names_;
    std::vector<std::vector<int>> adj_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    using Names = std::vector<std::string>;
    WarehouseRoadmap map;
    map.addCorridor("A", "B");
    map.addCorridor("B", "C");
    map.addCorridor("C", "D");
    map.addCorridor("A", "E");
    map.addCorridor("E", "D");
    map.addCorridor("F", "G");
    map.addCorridor("A", "B");   // duplicate, ignored

    check(map.shortestRoute("A", "D") == Names{"A", "E", "D"}, "BFS fewest corridors");
    check(map.shortestRoute("C", "C") == Names{"C"}, "route to itself");
    check(map.reachableFrom("A") == Names{"A", "B", "C", "D", "E"}, "DFS reachable set");
    check(map.reachableFrom("G") == Names{"F", "G"}, "other component");
    check(map.componentCount() == 2 && !map.isConnected(), "two components");

    check(map.removeCorridor("E", "D"), "remove corridor");
    check(!map.removeCorridor("E", "D"), "remove twice");
    check(map.shortestRoute("A", "D") == Names{"A", "B", "C", "D"}, "re-routed");
    check(map.shortestRoute("A", "F").empty(), "unreachable");

    map.addCorridor("D", "F");
    check(map.isConnected() && map.componentCount() == 1, "joined components");

    map.addStation("H");
    check(map.componentCount() == 2, "isolated station is its own component");

    bool threw = false;
    try { map.shortestRoute("A", "Z"); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "unknown station throws");
    return 0;
}
