/*
 * =============================================================================
 *  012_Graph / Problem 03 : Robot Start-Up Sequence (Topological Sort)
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  Before an autonomous robot may start a mission, its start-up tasks must
 *  run in an order that respects their dependencies ("drives must be enabled
 *  before homing"). Dependencies form a DIRECTED graph; a valid order is a
 *  TOPOLOGICAL SORT; a dependency CYCLE means the configuration is broken.
 *
 *  Implement StartupPlanner:
 *    addTask(name)
 *    addDependency(before, after)     "before" must finish before "after"
 *                                     (creates missing tasks)
 *    startupOrder()  -> Kahn's algorithm. Among the tasks that are ready at
 *                       the same time, pick the alphabetically SMALLEST
 *                       (deterministic logs). nullopt if there is a cycle.
 *    stages()        -> tasks grouped into stages: stage 0 = tasks with no
 *                       dependencies, stage k = tasks whose dependencies are
 *                       all in earlier stages. Tasks in one stage may run in
 *                       PARALLEL. Each stage sorted. nullopt if there is a cycle.
 *
 *  EXAMPLE
 *    power_on      -> calibrate_imu      power_on      -> enable_drives
 *    enable_drives -> home_axes          calibrate_imu -> localize
 *    load_map      -> localize           home_axes     -> start_mission
 *    localize      -> start_mission
 *
 *    startupOrder() = load_map, power_on, calibrate_imu, enable_drives,
 *                     home_axes, localize, start_mission
 *    stages()       = [load_map, power_on] [calibrate_imu, enable_drives]
 *                     [home_axes, localize] [start_mission]
 *    add start_mission -> power_on  =>  startupOrder() == nullopt
 *
 *  TARGET : O((V + E) log V) with an ordered ready set; stages O(V log V + E)
 * =============================================================================
 */

#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

class StartupPlanner {
public:
    int addTask(const std::string& name) {
        auto it = ids_.find(name);
        if (it != ids_.end()) return it->second;
        int id = static_cast<int>(names_.size());
        ids_[name] = id;
        names_.push_back(name);
        out_.emplace_back();
        return id;
    }

    void addDependency(const std::string& before, const std::string& after) {
        // TODO: addTask both; add the directed edge before -> after
        (void)before;
        (void)after;
    }

    std::optional<std::vector<std::string>> startupOrder() const {
        // TODO 1: compute in-degrees
        // TODO 2: ready = std::set<std::string> of tasks with in-degree 0
        //         (a set keeps them sorted: *ready.begin() is the smallest)
        // TODO 3: pop smallest, append, decrement successors, add new zeros
        // TODO 4: if the order has fewer tasks than exist -> cycle -> nullopt
        return std::nullopt;
    }

    std::optional<std::vector<std::vector<std::string>>> stages() const {
        // TODO: Kahn level by level: current = all in-degree 0 tasks;
        //       next stage = tasks whose in-degree drops to 0 while
        //       processing the current stage
        return std::nullopt;
    }

private:
    std::map<std::string, int> ids_;
    std::vector<std::string> names_;
    std::vector<std::vector<int>> out_;   // out_[u] = tasks that depend on u
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    using Names = std::vector<std::string>;
    StartupPlanner p;
    p.addDependency("power_on", "calibrate_imu");
    p.addDependency("power_on", "enable_drives");
    p.addDependency("enable_drives", "home_axes");
    p.addDependency("calibrate_imu", "localize");
    p.addDependency("load_map", "localize");
    p.addDependency("home_axes", "start_mission");
    p.addDependency("localize", "start_mission");

    auto order = p.startupOrder();
    check(order && *order == Names{"load_map", "power_on", "calibrate_imu", "enable_drives",
                                   "home_axes", "localize", "start_mission"},
          "deterministic topological order");

    auto st = p.stages();
    check(st && st->size() == 4, "four stages");
    check(st && st->size() == 4 && (*st)[0] == Names{"load_map", "power_on"} &&
              (*st)[1] == Names{"calibrate_imu", "enable_drives"} &&
              (*st)[2] == Names{"home_axes", "localize"} && (*st)[3] == Names{"start_mission"},
          "stage contents");

    p.addTask("self_test");   // no dependencies at all
    auto order2 = p.startupOrder();
    check(order2 && order2->size() == 8, "independent task included");

    p.addDependency("start_mission", "power_on");   // creates a cycle
    check(!p.startupOrder() && !p.stages(), "cycle detected");

    StartupPlanner empty;
    auto e = empty.startupOrder();
    check(e && e->empty(), "empty plan");
    return 0;
}
