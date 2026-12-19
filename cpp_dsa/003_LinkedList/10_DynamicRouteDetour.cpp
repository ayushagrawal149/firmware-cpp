/*
 * =============================================================================
 *  003_LinkedList / Problem 10 : Dynamic Route Detour Splicing
 *  Source : Motion Planning (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  An autonomous delivery robot follows a route stored as a singly linked
 *  list of road nodes (id, x, y). While driving, the route must be edited
 *  IN PLACE (the controller holds pointers into it, so copying the route
 *  into a new container is not allowed).
 *
 *  Design a Route class supporting:
 *    1. insertDetour(fromId, toId, detour)
 *         Replace every node strictly between fromId and toId with the
 *         detour nodes (in order). Removed nodes are freed. Throw if either
 *         id is missing or if toId does not come after fromId.
 *    2. removeInside(rect)
 *         Remove every node inside an axis-aligned rectangle (a closed road
 *         zone) EXCEPT the first and last node of the route.
 *    3. collapseDuplicates()
 *         Remove consecutive nodes with the same id (keep the first).
 *    4. length() and ids() helpers.
 *
 *  EXAMPLE
 *    route = 1(0,0) 2(1,0) 3(2,0) 4(3,0) 5(4,0)
 *    insertDetour(2, 5, {10(1,1), 11(3,1)})  -> 1 2 10 11 5
 *    removeInside(x in [0.5, 3.5], y in [0.5, 1.5]) -> 1 2 5
 *    insertDetour(5, 1, {...})               -> throws (wrong order)
 *    route 1 1 2 2 2 3 -> collapseDuplicates -> 1 2 3
 *
 *  TARGET : every operation O(n + detour size), O(1) extra memory
 * =============================================================================
 */
