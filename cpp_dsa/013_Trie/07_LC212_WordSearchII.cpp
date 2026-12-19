/*
 * =============================================================================
 *  013_Trie / Problem 07 : Word Search II
 *  Source : LeetCode 212 (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Given an m x n board of characters and a list of strings words, return all
 *  words on the board.
 *
 *  Each word must be constructed from letters of sequentially adjacent cells,
 *  where adjacent cells are horizontally or vertically neighbouring. The same
 *  letter cell may not be used more than once in a word.
 *
 *  Implement it in LeetCode form:
 *      class Solution {
 *      public:
 *          std::vector<std::string> findWords(std::vector<std::vector<char>>& board,
 *                                             std::vector<std::string>& words);
 *      };
 *
 *  EXAMPLE 1
 *    Input : board = [["o","a","a","n"],
 *                     ["e","t","a","e"],
 *                     ["i","h","k","r"],
 *                     ["i","f","l","v"]]
 *            words = ["oath","pea","eat","rain"]
 *    Output: ["eat","oath"]           (any order)
 *  EXAMPLE 2
 *    Input : board = [["a","b"],["c","d"]], words = ["abcb"]
 *    Output: []
 *
 *  CONSTRAINTS
 *    1 <= m, n <= 12, board[i][j] is a lowercase English letter
 *    1 <= words.length <= 3 * 10^4, 1 <= words[i].length <= 10
 *    all the strings of words are unique
 *
 *  TARGET : Build a trie of the words, then run ONE DFS with backtracking
 *           from every cell, walking the trie alongside the board. Prune:
 *           stop when the trie has no child for the next letter, and remove
 *           a word from the trie once found (and dead branches with it).
 *           This is the DFS-on-a-grid pattern from 012_Graph, steered by a trie.
 * =============================================================================
 */
