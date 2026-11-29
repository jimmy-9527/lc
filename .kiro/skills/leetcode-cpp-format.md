# LeetCode C++ Format Guide

When working with LeetCode C++ problem files, follow these formatting conventions:

## File Structure

Every file starts with:
```cpp
#include <bits/stdc++.h>
using namespace std;
```

## Section Separators

Use this exact separator pattern with 49 equal signs:
```cpp
/* =========================================================
```

### Problem Group Section
Large separator for problem ranges (e.g., "Problems 021–030"):
```cpp
/* ========================================================= 
   Problems 021–030  
   ========================================================= */
```

### Problem List Comment
List all problems in the file grouping:
```cpp
/* 21. Merge Two Sorted Lists
   22. Generate Parentheses
   ...
   30. Substring with Concatenation of All Words */
```

### Individual Problem Section
Separator for each problem with problem name:
```cpp
/* ========================================================= 
   Problem 21: Merge Two Sorted Lists
   ========================================================= */
```

## Problem Implementation

### Namespace Convention
Wrap each problem solution in a namespace named `p<number>`:
```cpp
namespace p21 {

  ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    // implementation
  }

}
```

### Solution Requirements
Each namespace MUST include:
- The correct function signature/interface as per LeetCode specification
- Correct parameter types and return type
- `// implementation` comment as placeholder
- Blank lines before and after the function for clarity

Example for Problem 53 (Maximum Subarray):
```cpp
namespace p53 {

  int maxSubArray(vector<int>& nums) {
    // implementation
  }

}
```

## Comment Style
- Use `//` for inline/short comments
- Use `/* */` for section headers and problem lists

## File Naming Convention
Files are named by problem number range: `21-30.cpp`, `51-60.cpp`, etc.

## File Initialization Guidelines
When creating a new file for a problem range:
1. Include all problem names in the problem list section
2. Include the correct function signature for each problem with LeetCode specifications
3. Do NOT leave empty namespaces - fill in with the proper function interface
4. Refer to existing files (e.g., 51-60.cpp) for reference on function signatures if needed
