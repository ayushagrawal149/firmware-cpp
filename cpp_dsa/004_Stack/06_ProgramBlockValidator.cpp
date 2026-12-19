/*
 * =============================================================================
 *  004_Stack / Problem 06 : Robot Program Block-Structure Validator
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Robot programs uploaded to the controller are checked before they are
 *  allowed to run. Each line starts with a keyword (leading spaces ignored,
 *  anything after the first word is irrelevant here):
 *
 *    FUNC name ... ENDFUNC   only allowed at top level (not nested in anything)
 *    LOOP ... ENDLOOP        may nest anywhere inside FUNC / LOOP / IF
 *    IF cond ... ENDIF       may nest anywhere inside FUNC / LOOP / IF
 *    ELSE                    only directly inside an IF, at most once per IF
 *    BREAK                   only inside a LOOP (possibly through several IFs,
 *                            but NOT through a FUNC boundary)
 *    any other keyword       a plain instruction, always valid
 *
 *  Report the FIRST error with its 1-based line number, or success together
 *  with the maximum nesting depth.
 *
 *  Error messages (exact text is up to you, but distinguish these cases):
 *    - closing keyword with nothing open            ("ENDIF without IF")
 *    - closing keyword that doesn't match the open block ("expected ENDLOOP")
 *    - ELSE outside IF / second ELSE in the same IF
 *    - BREAK outside LOOP
 *    - FUNC not at top level
 *    - block still open at end of program (report the line that OPENED it)
 *
 *  EXAMPLE (valid, max depth 3)
 *    1 FUNC pick
 *    2   LOOP
 *    3     IF sensor
 *    4       BREAK
 *    5     ELSE
 *    6       MOVE
 *    7     ENDIF
 *    8   ENDLOOP
 *    9 ENDFUNC
 *
 *  Swap lines 7 and 8 -> error at line 7: expected ENDIF, found ENDLOOP
 *
 *  TARGET : O(lines) time, O(depth) memory
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. enum class BlockType { Func, Loop, If };
//     struct OpenBlock { BlockType type; std::size_t line; bool sawElse; };
//
//  2. struct ValidationResult {
//       bool ok; std::size_t errorLine; std::string message; std::size_t maxDepth;
//     };
//
//  3. class ProgramValidator
//       public:
//         ValidationResult validate(const std::vector<std::string>& lines) const;
//       private:
//         static std::string firstWord(const std::string& line);
//         static ValidationResult fail(std::size_t line, std::string msg);
//
//  4. Use std::vector<OpenBlock> as the stack so you can also scan it.
//     BREAK check: walk the stack from the TOP down; if you reach a Loop
//     first -> ok; if you reach a Func or the bottom first -> error.
//
//  5. A map from closing keyword to the BlockType it closes
//     (ENDFUNC -> Func, ENDLOOP -> Loop, ENDIF -> If) avoids three copies of
//     the same "check top and pop" code.
//
//  6. maxDepth = largest stack size ever seen.
//
//  7. main(): the valid example, the swapped example, and one test for each
//     error kind.
// ----------------------------------------------------------------------------

#include <iostream>
#include <map>
#include <string>
#include <vector>

// Write your code below.
