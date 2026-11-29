#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 041–050  
   ========================================================= */

/* 41. First Missing Positive
   42. Trapping Rain Water
   43. Multiply Strings
   44. Wildcard Matching
   45. Jump Game II
   46. Permutations
   47. Permutations II
   48. Rotate Image
   49. Group Anagrams
   50. Pow(x, n) */

/* ========================================================= 
   Problem 41: First Missing Positive
   ========================================================= */

namespace p41 {

    int firstMissingPositive(vector<int>& a) {
        int n = a.size();
        int i = 0;
        while (i < n) {
            int x = a[i];
            if (x < 1 || x > n - 1) {
                i++;
                continue;
            }
            if (a[x] == x) {
                i++;
                continue;
            }

            swap(a[i], a[x]);
        }
        for (int i = 1; i < n; i++) {
            if (a[i] != i) {
                return i;
            } 
        }
        if (a[0] != n) {
            return n;
        }
        return n + 1;
    }

}

/* ========================================================= 
   Problem 42: Trapping Rain Water
   ========================================================= */

namespace p42 {

    int trap(vector<int>& a) {
        int n = a.size();
        int i = 0, j = n - 1;
        int ans = 0;
        int left_max = 0, right_max = 0;

        // while (i < j) {
        //     if (a[i] < a[j]) {
        while (i <= j) {
            if (left_max <= right_max) {
                left_max = max(left_max, a[i]);
                ans += left_max - a[i];
                i++;
            } else {
                right_max = max(right_max, a[j]);
                ans += right_max - a[j];
                j--;
            }       
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 43: Multiply Strings
   ========================================================= */

namespace p43 {

    string multiply(string str1, string str2) {
        vector<int> a1;
        for (int i = str1.size() - 1; i >= 0; i--) {
            a1.push_back(str1[i] - '0');
        }
        vector<int> a2;
        for (int i = str2.size() - 1; i >= 0; i--) {
            a2.push_back(str2[i] - '0');
        }
        vector<int> c(a1.size() + a2.size());
        for (int j = 0; j < a2.size(); j++) {
            int y = a2[j];
            for (int i = 0; i < a1.size(); i++) {
                int x = a1[i];
                c[i + j] += x * y;
            }
        }
        int t = 0;
        for (int i = 0; i < c.size(); i++) {
            t += c[i];
            c[i] = t % 10;
            t /= 10;
        }

        while (c.size() && c.back() == 0) {
            c.pop_back();
        }
        if (c.empty()) {
            return "0";
        }
        string res = "";
        for (int i = c.size() - 1; i >= 0; i--) {
            res.push_back(c[i] + '0');
        }
        return res;
    }

}

/* ========================================================= 
   Problem 44: Wildcard Matching
   ========================================================= */

namespace p44 {

    bool isMatch(string s, string p) {
        int m = s.size();
        int n = p.size();
        vector<vector<int>> f(m, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int i, int j) -> int {
            if (j == n) {
                return i == m;
            }
            if (i == m) {
                while (j < n && p[j] == '*') {
                    j++;
                }
                return j == n;
            }
            if (f[i][j] != -1) {
                return f[i][j];
            }
            if (p[j] == '*') {
                return f[i][j] = dfs(i + 1, j) || dfs(i, j + 1);
            } else {
                bool is_matched = s[i] == p[j] || p[j] == '?';
                return f[i][j] = is_matched && dfs(i + 1, j + 1);
            }
        };

        return dfs(0, 0);
    }

}

/* ========================================================= 
   Problem 45: Jump Game II
   ========================================================= */

namespace p45 {

    int jump(vector<int>& a) {
        int n = a.size();
        int cnt = 0;
        int max_v = 0;
        int cur = 0;
        for (int i = 0; i < n; i++) {
            if (cur < i) {
                cnt++;
                cur = max_v;
            }
            max_v = max(max_v, i + a[i]);
            if (cur >= n - 1) {
                return cnt;
            }
        }
        return -1;
    }

}

/* ========================================================= 
   Problem 46: Permutations
   ========================================================= */

namespace p46 {

    vector<vector<int>> permute(vector<int>& a) {
        vector<vector<int>> ans;
        int n = a.size();
        vector<int> path(n);
        vector<int> visited(n);
        function<void(int)> dfs = [&](int u) {
            if (u == n) {
                ans.push_back(path);
                return;
            }

            for (int i = 0; i < n; i++) {
                if (visited[i]) {
                    continue;
                }
                
                visited[i] = 1;
                path[u] = a[i];
                dfs(u + 1);
                visited[i] = 0;
            }
        };

        dfs(0);
        return ans;
    }

}

/* ========================================================= 
   Problem 47: Permutations II
   ========================================================= */

namespace p47 {

    vector<vector<int>> permuteUnique(vector<int>& a) {
        ranges::sort(a);
        int n = a.size();
        vector<vector<int>> ans;
        vector<int> path(n);
        vector<int> visited(n);
        function<void(int)> dfs = [&](int u) {
            if (u == n) {
                ans.push_back(path);
                return;
            }

            for (int i = 0; i < n; i++) {
                if (i && a[i] == a[i - 1] && !visited[i - 1]) {
                    continue;
                }

                if (visited[i]) {
                    continue;
                }
                
                visited[i] = 1;
                path[u] = a[i];
                dfs(u + 1);
                visited[i] = 0;
            }
        };

        dfs(0);
        return ans;
    }

}

/* ========================================================= 
   Problem 48: Rotate Image
   ========================================================= */

namespace p48 {

    void rotate(vector<vector<int>>& mat) {
        int n = mat.size();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                swap(mat[i][j], mat[j][i]);
            }
        }

        for (int i = 0; i < n; i++) {
            ranges::reverse(mat[i]);
        }
    }

}

/* ========================================================= 
   Problem 49: Group Anagrams
   ========================================================= */

namespace p49 {

    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> mp;
        for (string str: strs) {
            string key = str;
            ranges::sort(key);
            mp[key].push_back(str);
        }

        vector<vector<string>> ans;
        for (auto [_, v] : mp) {
            ans.push_back(v);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 50: Pow(x, n)
   ========================================================= */

namespace p50 {

    double myPow(double a, int n) {
        double ans = 1;
        long b = n;
        int sign = b > 0 ? 1 : -1;
        if (b < 0) {
            b = -b;
        }

        while (b) {
            if (b & 1) {
                ans *=  a;
            }
            b >>= 1;
            a = a * a;
        }
        
        if (sign == -1) {
            return 1 / ans;
        }
        return ans;
    }

}
