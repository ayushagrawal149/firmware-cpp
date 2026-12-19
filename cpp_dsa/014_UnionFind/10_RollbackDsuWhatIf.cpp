/*
 * =============================================================================
 *  014_UnionFind / Problem 10 : "What-If" Corridor Scenarios with a Rollback DSU
 *  Source : Motion Planning / Facility Planning (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A facility planner evaluates hundreds of SCENARIOS: the base corridors are
 *  always open, and each scenario opens a different subset of OPTIONAL
 *  corridors. For each scenario it asks connectivity questions.
 *
 *  Rebuilding a union-find for every scenario costs O(n) each time. Instead
 *  build a union-find with ROLLBACK:
 *    - union by size, NO path compression (so each union changes O(1) fields)
 *    - every successful union pushes what it changed onto a history stack
 *    - snapshot() returns the current history size
 *    - rollback(snapshot) undoes unions until the history has that size
 *
 *  Design:
 *    class RollbackDsu { find, unite, connected, snapshot, rollback, components }
 *    class ScenarioEvaluator
 *      constructor(n, baseCorridors, optionalCorridors)
 *      evaluate(openOptionalIndices, queries) -> one bool per (a, b) query
 *        - snapshot, unite the scenario's optional corridors, answer the
 *          queries, roll back - scenarios never affect each other
 *
 *  EXAMPLE  (stations 0..5)
 *    base corridors     : (0,1) (2,3) (4,5)
 *    optional corridors : c0 = (1,2)  c1 = (3,4)  c2 = (0,5)
 *    evaluate({c0, c1}, {(0,5)})          -> [true]
 *    evaluate({c0},     {(0,5), (0,3)})   -> [false, true]
 *    evaluate({c2},     {(0,5), (0,3)})   -> [true, false]
 *    evaluate({},       {(0,1), (1,2)})   -> [true, false]
 *
 *  QUESTIONS TO ANSWER IN COMMENTS
 *    - Why does path compression break cheap rollback?
 *    - Without path compression, why is find() still O(log n)?
 *
 *  TARGET : O(k log n) per scenario with k = optional corridors opened,
 *           plus O(log n) per query
 * =============================================================================
 */
