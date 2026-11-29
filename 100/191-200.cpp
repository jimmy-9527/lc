#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 191–200  
   ========================================================= */

/* 191. Number of 1 Bits
   192. Word Frequency
   193. Valid Phone Numbers
   194. Transpose File
   195. Tenth Line
   196. Delete Duplicate Emails
   197. Rising Temperature
   198. House Robber
   199. Binary Tree Right Side View
   200. Number of Islands */

/* ========================================================= 
   Problem 191: Number of 1 Bits
   ========================================================= */

namespace p191 {

    int hammingWeight(int n) {
        int ans = 0;
        while (n) {
            ans++;
            n &= n - 1;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 192: Word Frequency
   ========================================================= */

// Shell problem — no C++ implementation

/* ========================================================= 
   Problem 193: Valid Phone Numbers
   ========================================================= */

// Shell problem — no C++ implementation

/* ========================================================= 
   Problem 194: Transpose File
   ========================================================= */

// Shell problem — no C++ implementation

/* ========================================================= 
   Problem 195: Tenth Line
   ========================================================= */

// Shell problem — no C++ implementation

/* ========================================================= 
   Problem 196: Delete Duplicate Emails
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 197: Rising Temperature
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 198: House Robber
   ========================================================= */

namespace p198 {

    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums[0];
        }
        vector<int> f(n);
        f[0] = nums[0];
        f[1] = max(nums[0], nums[1]);
        for (int i = 2; i < n; i++) {
            f[i] = max(f[i - 1], nums[i] + f[i  -2]);
        }
        return f[n - 1];
    }

}

/* ========================================================= 
   Problem 199: Binary Tree Right Side View
   ========================================================= */

namespace p199 {

    vector<int> rightSideView(TreeNode* root) {
        vector<int> ans;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int d) {
            if (!root) {
                return;
            }
            if (ans.size() == d) {
                ans.push_back(root->val);
            }
            dfs(root->right, d + 1);
            dfs(root->left, d + 1);
        };
        dfs(root, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 200: Number of Islands
   ========================================================= */

namespace p200 {

    int numIslands(vector<vector<char>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<vector<int>> visited(m, vector<int>(n));
        int cnt = 0;

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        function<void(int, int)> dfs = [&](int i, int j) {
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k];
                int ny = j + dy[k];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                    continue;
                }
                if (mat[nx][ny] == '0') {
                    continue;
                }

                if (visited[nx][ny]) {
                    continue;
                }
                visited[nx][ny] = 1;
                dfs(nx, ny);
            }
        };

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (visited[i][j]) {
                    continue;
                }
                if (mat[i][j] == '1') {
                    cnt++;
                    dfs(i, j);
                }
            }
        }
        return cnt;
    }

}
