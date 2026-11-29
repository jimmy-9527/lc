#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 561–570  
   ========================================================= */

/* 561. Array Partition I
   562. Longest Line of Consecutive One in Matrix
   563. Binary Tree Tilt
   564. Find the Closest Palindrome
   565. Array Nesting
   566. Reshape the Matrix
   567. Permutation in String
   568. Maximum Vacation Days
   569. Median Employee Salary
   570. Managers with at Least 5 Direct Reports */

/* ========================================================= 
   Problem 561: Array Partition I
   ========================================================= */

namespace p561 {

    int arrayPairSum(vector<int>& nums) {
        ranges:sort(nums.begin(), nums.end());
        int n = nums.size();
        int ans = 0;
        for (int i = 0; i < n; i += 2) {
            ans += nums[i];
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 562: Longest Line of Consecutive One in Matrix
//    ========================================================= */

// namespace p562 {

//     int longestLine(vector<vector<int>>& mat) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 563: Binary Tree Tilt
   ========================================================= */

namespace p563 {

    int findTilt(TreeNode* root) {
        int ans = 0;
        function<int(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return 0;
            }
            int l_res = dfs(root->left);
            int r_res = dfs(root->right);
            ans += abs(l_res - r_res);
            return l_res + r_res + root->val;
        };
        dfs(root);
        return ans;
    }

}

/* ========================================================= 
   Problem 564: Find the Closest Palindrome
   ========================================================= */

namespace p564 {

    string nearestPalindromic(string s) {
        long x = stoll(s);
        int n = s.size();
        long a = stoll(string(n, '9'));
        vector<long> candidates{x, a, a + 2};
        if (n > 1) {
            candidates.push_back(stoll(string(n - 1, '9')));
        }
        string t = s.substr(0, (n + 1)/ 2);
        long y = stoll(t);
        for (long z : {y - 1, y, y + 1}) {
            string p = to_string(z);
            string p2 = p.substr(0, n / 2);
            reverse(p2.begin(), p2.end());
            p += p2;
            candidates.push_back(stoll(p));
        }

        long ans = LLONG_MAX;
        for (long y : candidates) {
            if (y == x) {
                continue;
            }
            if (ans == LLONG_MAX || 
                abs(y - x) < abs(ans - x) || 
                (abs(y - x) == abs(ans - x) && y < ans)) {
                ans = y;
            }
        }
        return to_string(ans);
    }

}

/* ========================================================= 
   Problem 565: Array Nesting
   ========================================================= */

namespace p565 {

    int arrayNesting(vector<int>& nums) {
        int n = nums.size();
        vector<int> f(n);
        int ans = 0;
        for (int i = 0; i < n; i++) {
            if (f[i]) {
                continue;
            }
            f[i] = 1;
            
            int cnt = 1;
            int j = i;
            while (!f[nums[j]]) {
                cnt++;
                j = nums[j];
                f[j] = 1;
            }
            ans = max(ans, cnt);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 566: Reshape the Matrix
   ========================================================= */

namespace p566 {

    vector<vector<int>> matrixReshape(vector<vector<int>>& mat, int r, int c) {
        int m = mat.size();
        int n = mat[0].size();
        if (m * n != r * c) {
            return mat;
        }
        vector<vector<int>> ans(r, vector<int>(c));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int x = mat[i][j];
                int id =  i * n + j;
                ans[id / c][id % c] = x;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 567: Permutation in String
   ========================================================= */

namespace p567 {

    bool checkInclusion(string s1, string s2) {
        unordered_map<char, int> mp;
        for (char ch : s1) {
            mp[ch]++;
        }
        int cnt = mp.size();
        int i = 0;
        for (int j = 0; j < s2.size(); j++) {
            char ch = s2[j];
            mp[ch]--;
            if (mp[ch] == 0) {
                cnt--;
            }

            while (mp[s2[i]] < 0) {
                mp[s2[i]]++;
                i++;
            }

            if (cnt == 0 && j - i + 1 == s1.size()) {
                return true;
            }
        }
        return false;
    }

}

// /* ========================================================= 
//    Problem 568: Maximum Vacation Days
//    ========================================================= */

// namespace p568 {

//     int maxVacationDays(vector<vector<int>>& flights, vector<vector<int>>& days) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 569: Median Employee Salary
//    ========================================================= */

// namespace p569 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 570: Managers with at Least 5 Direct Reports
//    ========================================================= */

// namespace p570 {

//     // SQL problem
//     // implementation

// }
