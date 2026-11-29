#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 401–410  
   ========================================================= */

/* 401. Binary Watch
   402. Remove K Digits
   403. Frog Jump
   404. Sum of Left Leaves
   405. Convert a Number to Hexadecimal
   406. Queue Reconstruction by Height
   407. Trapping Rain Water II
   408. Valid Word Abbreviation
   409. Longest Palindrome
   410. Split Array Largest Sum */

/* ========================================================= 
   Problem 401: Binary Watch
   ========================================================= */

namespace p401 {

    vector<string> readBinaryWatch(int turnedOn) {
        vector<string> ans;
        for (int h = 0; h < 12; h++) {
            for (int m = 0; m < 60; m++) {
                int cnt = __builtin_popcount(h) + __builtin_popcount(m);
                if (cnt == turnedOn) {
                    string hh = to_string(h);
                    string mm = to_string(m);
                    if (mm.size() == 1) {
                        mm = "0" + mm;
                    }

                    ans.push_back(hh + ":" + mm);
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 402: Remove K Digits
   ========================================================= */

namespace p402 {

    string removeKdigits(string num, int k) {
        string stk;
        int n = num.size();
        int sz = n - k;
        for (int i = 0; i < n; i++) {
            char ch = num[i];
            while (stk.size() && stk.back() > ch && stk.size() + n - i > sz) {
                stk.pop_back();
            }
            stk.push_back(ch);
        }
        while (stk.size() > sz) {
            stk.pop_back();
        }
        int i = 0;
        while (i < stk.size() && stk[i] == '0') {
            i++;
        }
        string ans = stk.substr(i);
        if (ans.empty()) {
            return "0";
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 403: Frog Jump
   ========================================================= */

namespace p403 {

    bool canCross(vector<int>& stones) {
        int n = stones.size();
        if (n < 2 || (stones[0] != 0 || stones[1] != 1)) {
            return false;
        }
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[stones[i]] = i;
        }
        vector<vector<int>> f(n, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int u, int step) {
            if (f[u][step] != -1) {
                return f[u][step];
            }
            if (u == n - 1) {
                return f[u][step] = 1;
            }
            int pos = stones[u];
            for (int nxt_step : {step - 1, step, step + 1}) {
                if (nxt_step <= 0) {
                    continue;
                }
                int nxt_pos = pos + nxt_step;
                if (mp.contains(nxt_pos)) {
                    int v = mp[nxt_pos];
                    if (dfs(v, nxt_step)) {
                        return f[u][step] = 1;
                    }
                }
            }
            return f[u][step] = 0;
        };

        return dfs(1, 1);
    }

}

/* ========================================================= 
   Problem 404: Sum of Left Leaves
   ========================================================= */

namespace p404 {

    int sumOfLeftLeaves(TreeNode* root) {
        int ans = 0;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int d) {
            if (!root) {
                return;
            }
            if (!root->left && !root->right) {
                if (d == 0) {
                    ans += root->val;
                }
                return;
            }
            dfs(root->left, 0);
            dfs(root->right, 1);

        };
        dfs(root, -1);
        return ans;
    }

}

/* ========================================================= 
   Problem 405: Convert a Number to Hexadecimal
   ========================================================= */

namespace p405 {

    string toHex(int n) {
        if (n == 0) {
            return "0";
        }
        unsigned int x = n;
        string ans;
        while (x) {
            int d = x % 16;
            if (d <= 9) {
                ans.push_back('0' + d);
            } else {
                ans.push_back('a' + d - 10);
            }
            x /= 16;
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }

}

/* ========================================================= 
   Problem 406: Queue Reconstruction by Height
   ========================================================= */

namespace p406 {

    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        ranges::sort(people, [](vector<int>& p1, vector<int>& p2) {
            if (p1[0] == p2[0]) {
                return p1[1] < p2[1];
            }
            return p1[0] > p2[0];
        });
        vector<vector<int>> ans;
        for (vector<int>& p : people) {
            int k = p[1];
            ans.insert(ans.begin() + k, p);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 407: Trapping Rain Water II
   ========================================================= */

namespace p407 {

    int trapRainWater(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        vector<vector<int>> f(m, vector<int>(n));
        for (int i = 0; i < m; i++) {
            pq.push({mat[i][0], i, 0});
            f[i][0] = 1;
            if (n > 1) {
                pq.push({mat[i][n - 1], i, n - 1});
                f[i][n - 1] = 1;
            }
        }
        for (int j = 1; j < n - 1; j++) {
            pq.push({mat[0][j], 0, j});
            f[0][j] = 1;
            if (m > 1) {
                pq.push({mat[m - 1][j], m - 1, j});
                f[m - 1][j] = 1;
            }
        }
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        int ans = 0;
        while (pq.size()) {
            auto [h, x, y] = pq.top();
            pq.pop();

            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                    continue;
                }
                if (f[nx][ny]) {
                    continue;
                }
                f[nx][ny] = 1;

                int nh = mat[nx][ny];
                ans += max(0, h - nh);
                pq.push({max(nh, h), nx, ny});
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 408: Valid Word Abbreviation
//    ========================================================= */

// namespace p408 {

//     bool validWordAbbreviation(string word, string abbr) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 409: Longest Palindrome
   ========================================================= */

namespace p409 {

    int longestPalindrome(string s) {
        unordered_map<char, int> mp;
        for (char ch : s) {
            mp[ch]++;
        }
        int n = s.size();
        int cnt_odd = 0;
        for (auto [_, cnt] : mp) {
            if (cnt % 2) {
                cnt_odd++;
            }
        }
        return n - max(0, cnt_odd - 1);
    }

}

/* ========================================================= 
   Problem 410: Split Array Largest Sum
   ========================================================= */

namespace p410 {

    int splitArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> s(n + 1);
        for (int i = 1; i <= n; i++) {
            s[i] = s[i - 1] + nums[i - 1];
        }
        vector<vector<int>> f(k + 1, vector<int>(n + 1, INT_MAX));
        f[1] = s;
        for (int i = 2; i <= k; i++) {
            for (int r = i; r <= n; r++) {
                for (int l = i; l <= r; l++) {
                    f[i][r] = min(f[i][r], max(f[i - 1][l - 1], s[r] - s[l - 1]));
                }
            }
        }
        return f[k][n];
    }

}
