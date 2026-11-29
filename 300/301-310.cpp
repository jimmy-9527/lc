#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 301–310  
   ========================================================= */

/* 301. Remove Invalid Parentheses
   302. Smallest Rectangle Enclosing Black Pixels
   303. Range Sum Query - Immutable
   304. Range Sum Query 2D - Immutable
   305. Number of Islands II
   306. Additive Number
   307. Range Sum Query - Mutable
   308. Range Sum Query 2D - Mutable
   309. Best Time to Buy and Sell Stock with Cooldown
   310. Minimum Height Trees */

/* ========================================================= 
   Problem 301: Remove Invalid Parentheses
   ========================================================= */

namespace p301 {

    vector<string> removeInvalidParentheses(string s) {
        int n = s.size();
        int left_cnt = 0, right_cnt = 0;

        for (char ch : s) {
            if (ch == '(') {
                left_cnt++;
            } else if (ch == ')') {
                if (left_cnt == 0) {
                    right_cnt++;
                } else {
                    left_cnt--;
                }
            }
        }

        vector<string> ans;
        function<void(int, int, int)> dfs =
            [&](int u, int left_cnt, int right_cnt) {
                if (left_cnt == 0 && right_cnt == 0) {
                    int cnt = 0;
                    for (char ch : s) {
                        if (ch == '(') cnt++;
                        else if (ch == ')') {
                            if (cnt == 0) return;
                            cnt--;
                        }
                    }

                    if (cnt == 0) {
                        ans.push_back(s);
                    }
                    return;
                }

                for (int i = u; i < s.size(); i++) {
                    if (i > u && s[i] == s[i - 1]) {
                        continue;
                    }

                    if (s[i] == '(' && left_cnt > 0) {
                        string t = s;
                        s.erase(i, 1);
                        dfs(i, left_cnt - 1, right_cnt);
                        s = t;
                    } else if (s[i] == ')' && right_cnt > 0) {
                        string t = s;
                        s.erase(i, 1);
                        dfs(i, left_cnt, right_cnt - 1);
                        s = t;
                    }
                }
            };

        dfs(0, left_cnt, right_cnt);
        return ans;
    }

}

// /* ========================================================= 
//    Problem 302: Smallest Rectangle Enclosing Black Pixels
//    ========================================================= */

// namespace p302 {

//     int minArea(vector<vector<char>>& image, int x, int y) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 303: Range Sum Query - Immutable
   ========================================================= */

namespace p303 {

    class NumArray {
    public:
        vector<int> s;
        NumArray(vector<int>& nums) {
            int n = nums.size();
            s.resize(n + 1);
            for (int i = 1; i <= n; i++) {
                s[i] = s[i -  1] + nums[i - 1];
            }
        }
        
        int sumRange(int left, int right) {
            return s[right + 1] - s[left];
        }
    };

}

/* ========================================================= 
   Problem 304: Range Sum Query 2D - Immutable
   ========================================================= */

namespace p304 {

    class NumMatrix {
    public:
        vector<vector<int>> s;
        NumMatrix(vector<vector<int>>& mat) {
            int m = mat.size();
            int n = mat[0].size();
            s.resize(m + 1, vector<int>(n + 1));
            for (int i = 1; i <= m; i++) {
                for (int j = 1; j <= n; j++) {
                    s[i][j] = s[i][j - 1] + s[i - 1][j] - s[i - 1][j - 1] + mat[i - 1][j - 1];
                }
            }
        }
        
        int sumRegion(int x1, int y1, int x2, int y2) {
            x1++, y1++;
            x2++, y2++;
            return s[x2][y2] - s[x2][y1 - 1] - s[x1 - 1][y2] + s[x1 - 1][y1 - 1];
        }
    };

}

// /* ========================================================= 
//    Problem 305: Number of Islands II
//    ========================================================= */

// namespace p305 {

//     vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 306: Additive Number
   ========================================================= */

namespace p306 {

    string add(string a, string b) {
        string ans;
        int i = a.size() - 1;
        int j = b.size() - 1;
        int t = 0;

        while (i >= 0 || j >= 0 || t) {
            if (i >= 0) t += a[i--] - '0';
            if (j >= 0) t += b[j--] - '0';

            ans += to_string(t % 10);
            t /= 10;
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }

    bool isAdditiveNumber(string str) {
        int n = str.size();

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n - 1; j++) {
                string str1 = str.substr(0, i + 1);
                string str2 = str.substr(i + 1, j - i);

                if (str1.size() > 1 && str1[0] == '0') break;
                if (str2.size() > 1 && str2[0] == '0') break;

                function<bool(int, string, string)> dfs =
                    [&](int u, string x1, string x2) {
                        if (u == n) {
                            return true;
                        }

                        string x3 = add(x1, x2);

                        if (u + x3.size() > n) {
                            return false;
                        }

                        string str3 = str.substr(u, x3.size());

                        if (str3 != x3) {
                            return false;
                        }

                        return dfs(u + x3.size(), x2, x3);
                    };

                if (dfs(j + 1, str1, str2)) {
                    return true;
                }
            }

            if (i == 0 && str[i] == '0') {
                break;
            }
        }

        return false;
    }

}

/* ========================================================= 
   Problem 307: Range Sum Query - Mutable
   ========================================================= */

namespace p307 {

    class NumArray {
    public:
        int n;
        vector<int> a;
        vector<int> tr;
        NumArray(vector<int>& nums) {
            n = nums.size();
            a = nums;
            tr.resize(n + 1);
            for (int i = 1; i <= n; i++) {
                add(i, nums[i - 1]);
            }
        }

        void add(int idx, int diff) {
            for (int i = idx; i <= n; i += (i & -i)) {
                tr[i] += diff;
            }
        }

        int query(int idx) {
            int sum = 0;
            for (int i = idx; i > 0; i -= (i & -i)) {
                sum += tr[i];
            }
            return sum;
        }
        
        void update(int idx, int x) {
            int diff = x - a[idx];
            a[idx] = x;
            add(idx + 1, diff);
        }
        
        int sumRange(int left, int right) {
            return query(right + 1) - query(left);
        }
    };

}

// /* ========================================================= 
//    Problem 308: Range Sum Query 2D - Mutable
//    ========================================================= */

// namespace p308 {

//     class NumMatrix {
//     public:
//         NumMatrix(vector<vector<int>>& matrix) {
//             // implementation
//         }

//         void update(int row, int col, int val) {
//             // implementation
//         }

//         int sumRegion(int row1, int col1, int row2, int col2) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 309: Best Time to Buy and Sell Stock with Cooldown
   ========================================================= */

namespace p309 {

    int maxProfit(vector<int>& a) {
        int n = a.size();
        vector<vector<int>> f(n, vector<int>(3));
        f[0][2] = -a[0];
        for (int i = 1; i < n; i++) {
            f[i][0] = max(f[i - 1][0], f[i - 1][2] + a[i]);
            f[i][1] = max(f[i - 1][0], f[i - 1][1]);
            f[i][2] = max(f[i - 1][1] - a[i], f[i - 1][2]);
        }
        return max(f[n - 1][0], f[n - 1][1]);
    }

}

/* ========================================================= 
   Problem 310: Minimum Height Trees
   ========================================================= */

namespace p310 {

    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1) {
            return {0};
        }
        unordered_map<int, vector<int>> mp;
        vector<int> degree(n);
        for (vector<int>& edge : edges) {
            int a = edge[0];
            int b = edge[1];
            mp[a].push_back(b);
            mp[b].push_back(a);
            degree[a]++;
            degree[b]++;
        }

        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int cnt = n;
        while (cnt > 2) {  // *
            int sz = q.size();
            cnt -= sz;
            for (int i = 0; i < sz; i++) {
                int u = q.front();
                q.pop();
                for (int v: mp[u]) {
                    if (--degree[v] == 1) {
                        q.push(v);
                    }
                }
            }
        }
        vector<int> ans;
        while (q.size()) {
            int t = q.front();
            ans.push_back(t);
            q.pop();
        }
        return ans;
    }

}
