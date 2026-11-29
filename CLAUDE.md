# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repository is

A collection of LeetCode problem scaffolds in C++. There is no build system, no test
harness, and no `main()`. Each `.cpp` file is a self-contained set of problem stubs meant
to be filled in. The files are not compiled here; they mirror what would be pasted into
the LeetCode editor (one namespace per problem).

## Layout

- `000/` — problems 1–100, split into files of ten: `1-10.cpp`, `11-20.cpp`, … `91-100.cpp`.
- `100/` — problems 101+, same convention: `101-110.cpp`, `111-120.cpp`.
- `300_cpp_solutions.md` — reference document of full, working solutions (often multiple
  per problem). Comments are in Chinese. Use this as the source when implementing a stub.
- `.kiro/skills/leetcode-cpp-format.md` and `copilot-instructions.md` — the formatting
  spec these files must follow (duplicated content; see below).

## File format (must follow exactly)

This convention is enforced across every file. Match it when adding or editing files.

Each file begins with:
```cpp
#include <bits/stdc++.h>
using namespace std;
```

Then a group header, a problem-list comment, and one section + namespace per problem:
```cpp
/* ========================================================= 
   Problems 021–030  
   ========================================================= */

/* 21. Merge Two Sorted Lists
   22. Generate Parentheses
   ... */

/* =========================================================
   Problem 21: Merge Two Sorted Lists
   ========================================================= */
namespace p21 {

  ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    // implementation
  }

}
```

Rules that are easy to get wrong:
- Separator is a comment line with exactly 49 `=` signs: `/* =========================================================`.
- Each problem lives in a namespace named `p<number>` (e.g. `p53`), never a `class Solution`.
- The function signature must match the LeetCode spec exactly (parameter types, return type, name).
- Stubs use `// implementation` as the placeholder body — never leave an empty namespace.
- LeetCode types like `ListNode` and `TreeNode` are referenced but intentionally not
  defined in these files (they are provided by the LeetCode runtime).

## Converting a stub to a solution

`300_cpp_solutions.md` stores solutions as `class Solution { public: ... };`. When porting
one into a stub here, keep the namespace `p<number>` wrapper and the bare function (drop the
`class Solution` shell), preserving the existing signature.

## Reference note

`.kiro/skills/leetcode-cpp-format.md` and `copilot-instructions.md` describe the same format.
If you change the convention, update both so they stay consistent.
