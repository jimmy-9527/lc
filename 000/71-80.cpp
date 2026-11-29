#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 071–080
   ========================================================= */

/* 71. Simplify Path
   72. Edit Distance
   73. Set Matrix Zeroes
   74. Search a 2D Matrix
   75. Sort Colors
   76. Minimum Window Substring
   77. Combinations
   78. Subsets
   79. Word Search
   80. Remove Duplicates from Sorted Array II */

/* =========================================================
   Problem 71: Simplify Path
   ========================================================= */

namespace p71 {

    string simplifyPath(string path) {
        vector<string> stk;
        istringstream in(path);
        string line;

        while (getline(in, line, '/')) {
            if (line.empty() || line == ".") continue;

            if (line == "..") {
                if (!stk.empty()) stk.pop_back();
            } else {
                stk.push_back(line);
            }
        }

        if (stk.empty()) return "/";

        string ans;

        for (const string& s : stk) {
            ans += "/";
            ans += s;
        }

        return ans;
    }

}

/* =========================================================
   Problem 72: Edit Distance
   ========================================================= */

namespace p72 {

    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();
        vector<vector<int>> f(m + 1, vector<int>(n + 1));
        for (int j = 1; j <= n; j++) {
            f[0][j] = j;
        }
        for (int i = 1; i <= m; i++) {
            f[i][0] = i;
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    f[i][j] = f[i - 1][j - 1];
                } else {
                    f[i][j] = min({f[i - 1][j], f[i][j - 1], f[i - 1][j - 1]}) + 1;
                }

            }
        }
        return f[m][n];
    }

}

/* =========================================================
   Problem 73: Set Matrix Zeroes
   ========================================================= */

namespace p73 {

    void setZeroes(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<int8_t> row_has_zero(m);
        vector<int8_t> col_has_zero(n);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    row_has_zero[i] = col_has_zero[j] = 1;
                }
            }
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (row_has_zero[i] || col_has_zero[j]) {
                    mat[i][j] = 0;
                }
            }
        }
    }

}

/* =========================================================
   Problem 74: Search a 2D Matrix
   ========================================================= */

namespace p74 {

    bool searchMatrix(vector<vector<int>>& mat, int target) {
        int m = mat.size();
        int n = mat[0].size();
        int i = 0, j = n - 1;
        while (i < m && j >= 0) {
            if (mat[i][j] == target) {
                return true;
            }
            if (mat[i][j] > target) {
                j--;
            } else {
                i++;
            }
        }
        return false;
    }

}

/* =========================================================
   Problem 75: Sort Colors
   ========================================================= */

namespace p75 {

    void sortColors(vector<int>& nums) {
        int n = nums.size();
        int i = 0, k = n - 1;
        int j = 0;
        while (j <= k) {
            if (nums[j] == 0) {
                swap(nums[i], nums[j]);
                i++;
                j++;
            } else if (nums[j] == 2) {
                swap(nums[j], nums[k]);
                k--;
            } else {
                j++;
            }
        }
    }

}

/* =========================================================
   Problem 76: Minimum Window Substring
   ========================================================= */

namespace p76 {

    string minWindow(string s, string t) {
        int n = s.size();
        unordered_map<char, int> mp;
        for (char ch : t) {
            mp[ch]++;
        }
        int cnt = mp.size();

        int ans_left = -1, ans_len = INT_MAX;
        int i = 0;
        for (int j = 0; j < n; j++) {
            char ch = s[j];
            mp[ch]--;
            if (mp[ch] == 0) {
                cnt--;
            }

            while (mp[s[i]] < 0) {
                mp[s[i]]++;
                i++;
            }

            if (cnt == 0) {
                if (j - i + 1 < ans_len) {
                    ans_len = j - i + 1;
                    ans_left = i;
                }
            }
        }
        if (ans_len == INT_MAX) {
            return "";
        }
        return s.substr(ans_left, ans_len);
    }

}

/* =========================================================
   Problem 77: Combinations
   ========================================================= */

namespace p77 {

    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans;
        vector<int> path;
        function<void(int)> dfs = [&](int u) {
            if (path.size() == k) {
                ans.push_back(path);
                return;
            }
            for (int x = u; x <= n; x++) {
                path.push_back(x);
                dfs(x + 1);
                path.pop_back();
            }
        };
        dfs(1);  //  select k numbers from 1, 2, ..., n
        return ans;
    }

}

/* =========================================================
   Problem 78: Subsets
   ========================================================= */

namespace p78 {

    vector<vector<int>> subsets(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;
        vector<int> path;
        function<void(int)> dfs = [&](int u) {
            ans.push_back(path);
            for (int i = u; i < n; i++) {
                path.push_back(nums[i]);
                dfs(i + 1);
                path.pop_back();
            }
        };
        dfs(0);
        return ans;
    }

}

/* =========================================================
   Problem 79: Word Search
   ========================================================= */

namespace p79 {

    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        int len = word.size();
        
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        function<bool(int,int,int)> dfs = [&](int x, int y, int u) {
            if (board[x][y] != word[u]) return false;
            if (u == len - 1) return true;

            board[x][y] = '#';
            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                if (dfs(nx, ny, u + 1)) return true;
            }

            board[x][y] = word[u];
            return false;
        };

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (dfs(i, j, 0)) return true;
            }
        }
        return false;
    }

}

/* =========================================================
   Problem 80: Remove Duplicates from Sorted Array II
   ========================================================= */

namespace p80 {

    int removeDuplicates(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) {
            return n;
        }
        int end = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i] != nums[end - 2]) {
                nums[end++] = nums[i];
            }
        }
        return end;
    }

}
