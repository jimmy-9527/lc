#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 541–550  
   ========================================================= */

/* 541. Reverse String II
   542. 01 Matrix
   543. Diameter of Binary Tree
   544. Output Contest Matches
   545. Boundary of Binary Tree
   546. Remove Boxes
   547. Friend Circles
   548. Split Array with Equal Sum
   549. Binary Tree Longest Consecutive Sequence II
   550. Game Play Analysis IV */

/* ========================================================= 
   Problem 541: Reverse String II
   ========================================================= */

namespace p541 {

    string reverseStr(string s, int k) {
        int n = s.size();
        for (int i = 0; i < n; i += 2 * k) {
            int left = i, right = min(i + k, n);
            reverse(s.begin() + left, s.begin() + right);
        }
        return s;
    }

}

/* ========================================================= 
   Problem 542: 01 Matrix
   ========================================================= */

namespace p542 {

    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        queue<pair<int, int>> q;
        vector<vector<int>> f(m, vector<int>(n, -1));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (!mat[i][j]) {
                    f[i][j] = 0;
                    q.push({i, j});
                }
            }
        }

        int cnt = 0;
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        while (q.size()) {
            cnt++;
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                auto [x, y] = q.front();
                q.pop();
                for (int k = 0; k < 4; k++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                        continue;
                    }
                    if (f[nx][ny] != -1) {
                        continue;
                    }
                    f[nx][ny] = cnt;
                    q.push({nx, ny});
                }
            }

        }
        return f;
    }

}

/* ========================================================= 
   Problem 543: Diameter of Binary Tree
   ========================================================= */

namespace p543 {

    int diameterOfBinaryTree(TreeNode* root) {
        int ans = 0;
        function<int(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return 0;
            }
            int left = dfs(root->left);
            int right = dfs(root->right);
            ans = max(ans, left + right);
            return max(left, right) + 1;
        };
        dfs(root);
        return ans;
    }

}

// /* ========================================================= 
//    Problem 544: Output Contest Matches
//    ========================================================= */

// namespace p544 {

//     string findContestMatch(int n) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 545: Boundary of Binary Tree
//    ========================================================= */

// namespace p545 {

//     vector<int> boundaryOfBinaryTree(TreeNode* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 546: Remove Boxes
   ========================================================= */

namespace p546 {

    int removeBoxes(vector<int>& a) {
        int n = a.size();
        vector<vector<vector<int>>> f(n, vector<vector<int>>(n, vector<int>(n + 1, -1)));
        function<int(int, int, int)> dfs = [&](int l, int r, int cnt) {
            if (l > r) {
                return 0;
            }
            int& x = f[l][r][cnt];
            if (x != -1) {
                return x;
            }
            x = dfs(l, r - 1, 0) + (cnt + 1) * (cnt + 1);
            for (int k = l; k < r; k++) {
                if (a[k] == a[r]) {
                    x = max(x, dfs(l, k, cnt + 1) + dfs(k + 1, r - 1, 0));
                }
            }
            return x;
        };
        return dfs(0, n - 1, 0);
    }

}

/* ========================================================= 
   Problem 547: Friend Circles
   ========================================================= */

namespace p547 {

    int findCircleNum(vector<vector<int>>& mat) {
        int n = mat.size();
        int ans = 0;
        vector<int> f(n);
        function<void(int)> dfs = [&](int u) {
            for (int v = 0; v < n; v++) {
                if (!mat[u][v]) {
                    continue;
                }
                if (f[v]) {
                    continue;
                }
                f[v] = 1;
                dfs(v);
            }
        };
        for (int i = 0; i < n; i++) {
            if (f[i]) {
                continue;
            }
            ans++;
            dfs(i);
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 548: Split Array with Equal Sum
//    ========================================================= */

// namespace p548 {

//     bool splitArray(vector<int>& nums) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 549: Binary Tree Longest Consecutive Sequence II
//    ========================================================= */

// namespace p549 {

//     int longestConsecutive(TreeNode* root) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 550: Game Play Analysis IV
//    ========================================================= */

// namespace p550 {

//     // SQL problem
//     // implementation

// }
