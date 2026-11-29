#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 631–640  
   ========================================================= */

/* 631. Design Excel Sum Formula
   632. Smallest Range Covering Elements from K Lists
   633. Sum of Square Numbers
   634. Find the Derangement of An Array
   635. Design Log Storage System
   636. Exclusive Time of Functions
   637. Average of Levels in Binary Tree
   638. Shopping Offers
   639. Decode Ways II
   640. Solve the Equation */

// /* ========================================================= 
//    Problem 631: Design Excel Sum Formula
//    ========================================================= */

// namespace p631 {

//     class Excel {
//     public:
//         Excel(int height, char width) {
//             // implementation
//         }

//         void set(int row, char column, int val) {
//             // implementation
//         }

//         int get(int row, char column) {
//             // implementation
//         }

//         int sum(int row, char column, vector<string>& numbers) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 632: Smallest Range Covering Elements from K Lists
   ========================================================= */

namespace p632 {

    vector<int> smallestRange(vector<vector<int>>& nums) {
        int n = nums.size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        int max_v = INT_MIN;

        for (int i = 0; i < n; i++) {
            pq.push({nums[i][0], i, 0});
            max_v = max(max_v, nums[i][0]);
        }
        int ans = max_v - get<0>(pq.top());
        int ans_max = max_v;
        while (pq.size()) {
            auto [x, i, j] = pq.top();
            pq.pop();
            if (j + 1 == nums[i].size()) {
                break;
            }
            int y = nums[i][j + 1];
            pq.push({y, i, j + 1});
            max_v = max(max_v, y);

            if (max_v - get<0>(pq.top()) < ans) {
                ans = min(ans, max_v - get<0>(pq.top()));
                ans_max = max_v;
            }
        }
        return {ans_max - ans, ans_max};
    }

}

/* ========================================================= 
   Problem 633: Sum of Square Numbers
   ========================================================= */

namespace p633 {

    bool judgeSquareSum(int c) {
        for (int i = 0; i <= sqrt(c); i++) {
            int b2 = c - i * i;
            int b = sqrt(b2);
            if (b * b == b2) {
                return true;
            }
        }
        return false;
    }

}

// /* ========================================================= 
//    Problem 634: Find the Derangement of An Array
//    ========================================================= */

// namespace p634 {

//     int findDerangement(int n) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 635: Design Log Storage System
//    ========================================================= */

// namespace p635 {

//     class LogSystem {
//     public:
//         LogSystem() {
//             // implementation
//         }

//         void put(int id, string timestamp) {
//             // implementation
//         }

//         vector<int> retrieve(string start, string end, string granularity) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 636: Exclusive Time of Functions
   ========================================================= */

namespace p636 {

    vector<int> exclusiveTime(int n, vector<string>& logs) {
        vector<int> ans(n);
        stack<pair<int, int>> stk;
        for (string log : logs) {
            int idx = log.find(':');
            int idx2 = log.find(':', idx + 1);
            
            int id = stoi(log.substr(0, idx));
            string state = log.substr(idx + 1, idx2 - idx - 1);
            int ts = stoi(log.substr(idx2 + 1));

            if (state == "start") {
                if (stk.size()) {
                    ans[stk.top().first] += ts - stk.top().second;
                }
                stk.push({id, ts});
            } else {
                auto& [_, ts2] = stk.top();
                stk.pop();
                ans[id] += ts - ts2 + 1;
                if (stk.size()) {
                    stk.top().second = ts + 1;
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 637: Average of Levels in Binary Tree
   ========================================================= */

namespace p637 {

    vector<double> averageOfLevels(TreeNode* root) {
        vector<double> ans;
        vector<int> cnt;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int d) {
            if (!root) {
                return;
            }
            if (d == ans.size()) {
                ans.push_back(0);
                cnt.push_back(0);
            }
            ans[d] += root->val;
            cnt[d]++;

            dfs(root->left, d + 1);
            dfs(root->right, d + 1);
        };

        dfs(root, 0);
        for (int i = 0; i < ans.size(); i++) {
            ans[i] /= cnt[i];
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 638: Shopping Offers
   ========================================================= */

namespace p638 {

    int shoppingOffers(vector<int>& a, vector<vector<int>>& special, vector<int>& b) {
        int n = a.size();
        map<vector<int>, int> f;
        function<int(vector<int>)> dfs = [&](vector<int> b) {
            if (f.contains(b)) {
                return f[b];
            }
            int ans = 0;
            for (int i = 0; i < n; i++) {
                ans += a[i] * b[i];
            }
            for (vector<int>& s : special) {
                vector<int> c(b);
                bool is_valid = true;
                for (int i = 0; i < c.size(); i++) {
                    if (s[i] > c[i]) {
                        is_valid = false;
                        break;
                    }
                    c[i] -= s[i];
                }
                if (is_valid) {
                    ans = min(ans, dfs(c) + s.back());
                }
            }
            return f[b] = ans;
        };
        return dfs(b);
    }

}

/* ========================================================= 
   Problem 639: Decode Ways II
   ========================================================= */

namespace p639 {

    int numDecodings(string s) {
        int n = s.size();
        const int MOD = 1e9 + 7;
        vector<long> f(n + 1);
        f[0] = 1;
        if (s[0] == '*') {
            f[1] = 9;
        } else if (s[0] != '0') {
            f[1] = 1;
        }
        for (int i = 2; i <= n; i++) {
            char ch = s[i - 1];
            char ch2 = s[i - 2];
            if (ch == '0') {
                if (ch2 == '1' || ch2 == '2') {
                    f[i] += f[i - 2];
                } else if (ch2 == '*') {
                    f[i] += f[i - 2] * 2;
                }
            } else if (ch == '*') {
                f[i] += f[i - 1] * 9;
                if (ch2 == '1') {
                    f[i] += f[i - 2] * 9;
                } else if (ch2 == '2') {
                    f[i] += f[i - 2] * 6;
                } else if (ch2 == '*') {
                    f[i] += f[i - 2] * 15;
                }
            } else {
                f[i] += f[i - 1];
                if (ch2 == '1') {
                    f[i] += f[i - 2];
                } else if (ch2 == '2') {
                    if (ch <= '6') {
                        f[i] += f[i - 2];
                    }
                } else if (ch2 == '*') {
                    if (ch <= '6') {
                        f[i] += f[i - 2] * 2;
                    } else {
                        f[i] += f[i - 2];
                    }
                }
            }
            f[i] %= MOD;
        }
        return f[n];
    }

}

/* ========================================================= 
   Problem 640: Solve the Equation
   ========================================================= */

namespace p640 {

    string solveEquation(string s) {
        int idx = s.find('=');
        string part1 = s.substr(0, idx);
        string part2 = s.substr(idx + 1);

        function<pair<int, int>(string)> parse = [&](string str) -> pair<int, int> {
            int a = 0, b = 0;
            int n = str.size();
            int i = 0;

            while (i < n) {
                int sign = 1;
                if (str[i] == '-') {
                    sign = -1;
                    i++;
                } else if (str[i] == '+') {
                    i++;
                }

                int left = i;
                while (i < n && isdigit(str[i])) {
                    i++;
                }

                if (i < n && str[i] == 'x') {
                    b += sign * (i == left ? 1 : stoi(str.substr(left, i - left)));
                    i++;
                } else {
                    a += sign * stoi(str.substr(left, i - left));
                }
            }

            return {a, b};
        };

        auto [a, b] = parse(part1);
        auto [c, d] = parse(part2);

        if (b == d) {
            if (a == c) {
                return "Infinite solutions";
            } else {
                return "No solution";
            }
        }

        int x = (a - c) / (d - b);
        return "x=" + to_string(x);
    }

}
