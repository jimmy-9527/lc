#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 171–180  
   ========================================================= */

/* 171. Excel Sheet Column Number
   172. Factorial Trailing Zeroes
   173. Binary Search Tree Iterator
   174. Dungeon Game
   175. Combine Two Tables
   176. Second Highest Salary
   177. Nth Highest Salary
   178. Rank Scores
   179. Largest Number
   180. Consecutive Numbers */

/* ========================================================= 
   Problem 171: Excel Sheet Column Number
   ========================================================= */

namespace p171 {

    int titleToNumber(string str) {
        int n = str.size();
        int ans = 0;
        for (int i = 0; i < n; i++) {
            char ch = str[i];
            int c = ch - 'A' + 1;  // 'A' is 1
            ans = ans * 26 + c;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 172: Factorial Trailing Zeroes
   ========================================================= */

namespace p172 {

    int trailingZeroes(int n) {
        int ans = 0;
        while (n) {
            ans += n / 5;
            n /= 5;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 173: Binary Search Tree Iterator
   ========================================================= */

namespace p173 {

    class BSTIterator {
    public:
        stack<TreeNode*> stk;
        BSTIterator(TreeNode* root) {
            while (root) {
                stk.push(root);
                root = root->left;
            }
        }
        
        int next() {
            TreeNode* cur = stk.top();
            int ans = cur->val;
            stk.pop();
            cur = cur->right;
            while (cur) {
                stk.push(cur);
                cur = cur->left;
            }
            return ans;
        }
        
        bool hasNext() {
            return stk.size();
        }
    };

}

/* ========================================================= 
   Problem 174: Dungeon Game
   ========================================================= */

namespace p174 {

    int calculateMinimumHP(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<vector<int>> f(m + 1, vector<int>(n + 1, INT_MAX / 2));
        f[m][n - 1] = f[m - 1][n] = 1;
        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int x = mat[i][j];
                f[i][j] = min(f[i + 1][j] - x, f[i][j + 1] - x);  // 1 - x is not needed
                f[i][j] = max(f[i][j], 1);
            }
        }
        return f[0][0];
    }

}

/* ========================================================= 
   Problem 175: Combine Two Tables
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 176: Second Highest Salary
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 177: Nth Highest Salary
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 178: Rank Scores
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 179: Largest Number
   ========================================================= */

namespace p179 {

    string largestNumber(vector<int>& nums) {
        sort(nums.begin(), nums.end(), [&](int x, int y) {
            string str1 = to_string(x);
            string str2 = to_string(y);
            return str1 + str2 > str2 + str1;  // strict weak ordering, comp(x, x) = false
        });
        string ans;
        for (int x : nums) {
            ans += to_string(x);
        }
        if (ans[0] == '0') {
            return "0";
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 180: Consecutive Numbers
   ========================================================= */

// SQL problem — no C++ implementation
