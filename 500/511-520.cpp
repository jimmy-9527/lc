#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 511–520  
   ========================================================= */

/* 511. Game Play Analysis I
   512. Game Play Analysis II
   513. Find Bottom Left Tree Value
   514. Freedom Trail
   515. Find Largest Value in Each Tree Row
   516. Longest Palindromic Subsequence
   517. Super Washing Machines
   518. Coin Change 2
   519. Random Flip Matrix
   520. Detect Capital */

// /* ========================================================= 
//    Problem 511: Game Play Analysis I
//    ========================================================= */

// namespace p511 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 512: Game Play Analysis II
//    ========================================================= */

// namespace p512 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 513: Find Bottom Left Tree Value
   ========================================================= */

namespace p513 {

    int findBottomLeftValue(TreeNode* root) {
        vector<int> a;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int d) {
            if (!root) {
                return;
            }
            if (d == a.size()) {
                a.push_back(root->val);
            }
            dfs(root->left, d + 1);
            dfs(root->right, d + 1);
        };
        dfs(root, 0);
        return a.back();
    }

}

/* ========================================================= 
   Problem 514: Freedom Trail
   ========================================================= */

namespace p514 {

    int findRotateSteps(string ring, string key) {
        int n = ring.size();
        int m = key.size();
        vector<vector<int>> f(m, vector<int>(n, INT_MAX / 2));
        for (int j = 0; j < n; j++) {
            if (key[0] == ring[j]) {
                f[0][j] = min(j, n - j);
            }
        }
        for (int i = 1; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (key[i] != ring[j]) {
                    continue;
                }
                for (int k = 0; k < n; k++) {
                    int d = abs(j - k);
                    d = min(d, n - d);
                    f[i][j] = min(f[i][j], f[i - 1][k] + d);
                }
            }
        }
        return *min_element(f[m - 1].begin(), f[m - 1].end()) + m;
    }

}

/* ========================================================= 
   Problem 515: Find Largest Value in Each Tree Row
   ========================================================= */

namespace p515 {

    vector<int> largestValues(TreeNode* root) {
        vector<int> ans;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int d) {
            if (!root) {
                return;
            }
            if (d == ans.size()) {
                ans.push_back(root->val);
            } else {
                ans[d] = max(ans[d], root->val);
            }
            dfs(root->left, d + 1);
            dfs(root->right, d + 1);
        };
        dfs(root, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 516: Longest Palindromic Subsequence
   ========================================================= */

namespace p516 {

    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<int>> f(n, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int i, int j) {
            if (i > j) {
                return 0;
            }
            int& x = f[i][j];
            if (x != -1) {
                return x;
            }
            if (i == j) {
                return 1;
            }
            if (s[i] == s[j]) {
                f[i][j] = dfs(i + 1, j - 1) + 2;
            }
            return x = max({x, dfs(i + 1, j), dfs(i, j - 1)});
        };
        return dfs(0, n - 1);
    }

}

/* ========================================================= 
   Problem 517: Super Washing Machines
   ========================================================= */

namespace p517 {

    int findMinMoves(vector<int>& a) {
        int n = a.size();
        int total = accumulate(a.begin(), a.end(), 0);
        if (total % n) {
            return -1;
        }
        int avg = total / n;
        int ans = 0;
        int balance = 0;
        for (int x : a) {
            balance += x - avg;
            ans = max(ans, x - avg);
            ans = max(ans, abs(balance));
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 518: Coin Change 2
   ========================================================= */

namespace p518 {

    int change(int m, vector<int>& coins) {
        vector<double> f(m + 1);
        f[0] = 1;
        for (int x : coins) {
            for (int j = x; j <= m; j++) {
                f[j] += f[j - x];
            }
        }
        return f[m];
    }

}

/* ========================================================= 
   Problem 519: Random Flip Matrix
   ========================================================= */

namespace p519 {

    class Solution {
    public:
        int sz = 0;
        unordered_map<int, int> mp;
        int m = 0, n = 0;
        Solution(int m, int n) : sz(m * n), m(m), n(n) {
            
        }
        
        vector<int> flip() {
            int x = rand() % sz;
            sz--;
            int res = mp.contains(x) ? mp[x] : x;
            int last = mp.contains(sz) ? mp[sz] : sz;
            mp[x] = last;
            return {res / n, res % n};
        }
        
        void reset() {
            sz = m * n;
            mp.clear();
        }
    };

}

/* ========================================================= 
   Problem 520: Detect Capital
   ========================================================= */

namespace p520 {

    bool detectCapitalUse(string word) {
        int n = word.size();
        if (n == 1) {
            return true;
        }
        int is_upper_0 = (word[0] >= 'A' && word[0] <= 'Z');
        int is_upper_1 = (word[1] >= 'A' && word[1] <= 'Z');
        if (!is_upper_0 && is_upper_1) {
            return false;
        }
        for (int i = 2; i < n; i++) {
            char ch = word[i];
            int is_upper = (word[i] >= 'A' && word[i] <= 'Z');
            if (is_upper != is_upper_1) {
                return false;
            }
        }
        return true;
    }

}
