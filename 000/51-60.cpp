#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 051–060
   ========================================================= */

/* 51. N-Queens
   52. N-Queens II
   53. Maximum Subarray
   54. Spiral Matrix
   55. Jump Game
   56. Merge Intervals
   57. Insert Interval
   58. Length of Last Word
   59. Spiral Matrix II
   60. Permutation Sequence */

/* =========================================================
   Problem 51: N-Queens
   ========================================================= */
namespace p51 {

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;
        vector<int> path(n);

        vector<int> cols(n);
        vector<int> diags(n + n - 1);
        vector<int> diags2(n + n - 1);

        function<void(int)> dfs = [&](int r) {
            if (r == n) {
                vector<string> board;
                for (int i = 0; i < n; i++) {
                    string line(n, '.');
                    line[path[i]] = 'Q';
                    board.push_back(line);
                }
                ans.push_back(board);
                return;
            }
            for (int c = 0; c < n; c++) {
                if (cols[c] || diags[r + c] || diags2[r - c + n - 1]) {
                    continue;
                }
                cols[c] = diags[r + c] = diags2[r - c + n - 1] = true;
                path[r] = c;
                dfs(r + 1);
                cols[c] = diags[r + c] = diags2[r - c + n - 1] = false;
            }
        };
        dfs(0);
        return ans;
    }

}

/* =========================================================
   Problem 52: N-Queens II
   ========================================================= */
namespace p52 {

    int totalNQueens(int n) {
        int cnt = 0;
        vector<int> path(n);

        vector<int> cols(n);
        vector<int> diags(n + n - 1);
        vector<int> diags2(n + n - 1);

        function<void(int)> dfs = [&](int r) {
            if (r == n) {
                cnt++;
                return;
            }
            for (int c = 0; c < n; c++) {
                if (cols[c] || diags[r + c] || diags2[r - c + n - 1]) {
                    continue;
                }
                cols[c] = diags[r + c] = diags2[r - c + n - 1] = true;
                path[r] = c;
                dfs(r + 1);
                cols[c] = diags[r + c] = diags2[r - c + n - 1] = false;
            }
        };
        dfs(0);
        return cnt;  
    }

}

/* =========================================================
   Problem 53: Maximum Subarray
   ========================================================= */
namespace p53 {

    int maxSubArray(vector<int>& a) {
        int ans = INT_MIN;
        int s = 0;
        for (int x : a) {
            if (s < 0) {
                s = x;
            } else {
                s += x;
            }
            ans = max(ans, s);
        }
        return ans;
    }

}

/* =========================================================
   Problem 54: Spiral Matrix
   ========================================================= */
namespace p54 {

    vector<int> spiralOrder(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<int> ans;
        for (int i = 0; i < (min(m, n) + 1) / 2; i++) {
            int top = i, bottom = m - 1 - top;
            int left = i, right = n - 1 - left;
            for (int k = left; k <= right; k++) {
                ans.push_back(mat[top][k]);
            }
            for (int k = top + 1; k <= bottom; k++) {
                ans.push_back(mat[k][right]);
            }

            if (top < bottom) {
                for (int k = right - 1; k >= left; k--) {
                    ans.push_back(mat[bottom][k]);
                }
            }

            if (left < right) {
                for (int k = bottom - 1; k >= top + 1; k--) {
                    ans.push_back(mat[k][left]);
                }
            }
        }
        return ans;
    }

    // vector<int> spiralOrder(vector<vector<int>>& mat) {
    //     int m = mat.size();
    //     int n = mat[0].size();
    //     vector<int> ans;
    //     int dx[4] = {0, 1, 0, -1};
    //     int dy[4] = {1, 0, -1, 0};
    //     int d = 0;
    //     int i = 0, j = 0;
    //     for (int k = 1; k <= m * n; k++) {
    //         ans.push_back(mat[i][j]);
    //         mat[i][j] = INT_MAX;

    //         int nx = i + dx[d];
    //         int ny = j + dy[d];
    //         if (nx < 0 || nx >= m || ny < 0 || ny >= n || mat[nx][ny] == INT_MAX) {
    //             d = (d + 1) % 4;
    //         }
    //         i = i + dx[d];
    //         j = j + dy[d];
    //     }
    //     return ans;
    // }
}

/* =========================================================
   Problem 55: Jump Game
   ========================================================= */
namespace p55 {

    bool canJump(vector<int>& a) {
        int n = a.size();
        int max_v = 0;
        for (int i = 0; i < n; i++) {
            if (max_v < i) {
                return false;
            }

            max_v = max(max_v, i + a[i]);
            if (max_v >= n - 1) {
                return true;
            }
        }
        return false;
    }

}

/* =========================================================
   Problem 56: Merge Intervals
   ========================================================= */
namespace p56 {

    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        ranges::sort(intervals);
        vector<vector<int>> ans;
        for (vector<int>& interval : intervals) {
            int l = interval[0];
            int r = interval[1];

            if (ans.size() && ans.back()[1] >= l) {
                ans.back()[1] = max(ans.back()[1], r);
            } else {
                ans.push_back(interval);
            }
        }
        return ans;
    }

}

/* =========================================================
   Problem 57: Insert Interval
   ========================================================= */
namespace p57 {

    vector<vector<int>> insert(vector<vector<int>>& pairs, vector<int>& newInterval) {
        vector<vector<int>> ans;
        int n = pairs.size();
        int new_l = newInterval[0];
        int new_r = newInterval[1];
        bool inserted = false;
        for (int i = 0; i < n; i++) {
            vector<int> pair = pairs[i];
            int left = pair[0];
            int right = pair[1];
            if (right < new_l) {
                ans.push_back(pair);
            } else if (new_r < left) {
                if (!inserted) {
                    inserted = true;
                    ans.push_back({new_l, new_r});
                }
                ans.push_back(pair);
            } else {
                new_l = min(new_l, left);
                new_r = max(new_r, right);
            }
        }
        if (!inserted) {
            ans.push_back({new_l, new_r});
        }
        return ans;
    }

}

/* =========================================================
   Problem 58: Length of Last Word
   ========================================================= */
namespace p58 {

    int lengthOfLastWord(string s) {
        int n = s.size();
        int i = n - 1;
        while (i >= 0 && s[i] == ' ') {
            i--;
        }
        if (i < 0) {
            return 0;
        }
        int left = i;
        while (left >= 0 && s[left] != ' ') {
            left--;
        }
        return i - left;
    }

}

/* =========================================================
   Problem 59: Spiral Matrix II
   ========================================================= */
namespace p59 {

    vector<vector<int>> generateMatrix(int n) {
        vector<vector<int>> mat(n, vector<int>(n));
        int x = 1;
        for (int k = 0; k < (n + 1) / 2; k++) {
            int top = k, bottom = n - 1 - k;
            int left = k, right = n - 1 - k;
            for (int j = left; j <= right; j++) {
                mat[top][j] = x++;
            }
            for (int i = top + 1; i <= bottom; i++) {
                mat[i][right] = x++;
            }
            if (left < right) {
                for (int j = right - 1; j >= left; j--) {
                    mat[bottom][j] = x++;
                }
            }
            if (top < bottom) {
                for (int i = bottom - 1; i >= top + 1; i--) {
                    mat[i][left] = x++;
                }
            }
        }
        return mat;
    }

    // vector<vector<int>> generateMatrix(int n) {
    //     vector<vector<int>> mat(n, vector<int>(n));
    //     int x = 1;
    //     int i = 0, j = 0;
    //     int dx[4] = {0, 1, 0, -1};
    //     int dy[4] = {1, 0, -1, 0};
    //     int d = 0;
    //     for (int k = 0; k < n * n; k++) {
    //         mat[i][j] = x++;
            
    //         int nx = i + dx[d];
    //         int ny = j + dy[d];
    //         if (nx < 0 || nx >= n || ny < 0 || ny >= n || mat[nx][ny] != 0) {
    //             d = (d + 1) % 4;
    //         }
    //         i = i + dx[d];
    //         j = j + dy[d];
    //     }
    //     return mat;
    // }

}

/* =========================================================
   Problem 60: Permutation Sequence
   ========================================================= */
namespace p60 {

    // 4, 9 => 2314
    string getPermutation(int n, int k) {
        int base = 1;
        for (int i = 1; i <= n; i++) {
            base *= i;
        }
        k--;
        string ans = "";
        vector<int> visited(n + 1);
        for (int i = n; i >= 1; i--) {
            base /= i;

            int pos = k / base + 1;
            for (int j = 1; j <= n; j++) {
                if (visited[j]) {
                    continue;
                }

                pos--;
                if (pos == 0) {
                    visited[j] = true;
                    ans += '0' + j;
                    break;
                }

                k %= base;
            }
        }
        return ans;
    }

}
