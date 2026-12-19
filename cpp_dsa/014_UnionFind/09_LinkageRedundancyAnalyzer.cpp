/*
 * =============================================================================
 *  014_UnionFind / Problem 09 : Kinematic Linkage Redundancy Analyzer
 *  Source : Motion Control / Kinematics (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot's mechanism is described as joints (nodes 1..n) connected by rigid
 *  links (undirected edges). The design was supposed to be an OPEN CHAIN
 *  (a tree: every joint reachable, no loops), but a CAD export added extra
 *  links that close loops, which over-constrains the mechanism.
 *
 *  Design a LinkageAnalyzer class:
 *    redundantLink(links)
 *        the input has exactly n links for n joints (a tree plus ONE extra
 *        link). Return the link that can be removed to leave a tree; if
 *        several answers exist, return the one that appears LAST in the input.
 *        (This is LeetCode 684, Redundant Connection.)
 *    loopClosingLinks(links)
 *        general case, any number of links: every link that, when processed
 *        in input order, connects two joints that are ALREADY connected.
 *        Removing exactly these links leaves a spanning forest.
 *    independentLoops(links)
 *        number of independent kinematic loops = E - V + C, where C is the
 *        number of connected components of the joints that appear in links.
 *        Compute C with your union-find and check that the result always
 *        equals loopClosingLinks(links).size() - explain why.
 *        (Mechanism designers feed this loop count into the Grubler /
 *         Kutzbach mobility formula to get the degrees of freedom.)
 *
 *  EXAMPLES
 *    [[1,2],[1,3],[2,3]]                 -> redundantLink = [2,3]
 *    [[1,2],[2,3],[3,4],[1,4],[1,5]]     -> redundantLink = [1,4]
 *    [[1,2],[2,3],[3,1],[3,4],[4,5],[5,3]]
 *                                        -> loopClosingLinks = [3,1] [5,3]
 *
 *  TARGET : O(E * alpha(n))
 * =============================================================================
 */
