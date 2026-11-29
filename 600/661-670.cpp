#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 661–670  
   ========================================================= */

/* 661. Image Smoother
   662. Maximum Width of Binary Tree
   663. Equal Tree Partition
   664. Strange Printer
   665. Non-decreasing Array
   666. Path Sum IV
   667. Beautiful Arrangement II
   668. Kth Smallest Number in Multiplication Table
   669. Trim a Binary Search Tree
   670. Maximum Swap */

/* ========================================================= 
   Problem 661: Image Smoother
   ========================================================= */

namespace p661 {

    vector<vector<int>> imageSmoother(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<vector<int>> ans(m, vector<int>(n));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int x = i, y = j;
                int avg = 0;
                int cnt = 0;
                for (int dx : {-1, 0, 1}) {
                    for (int dy : {-1, 0, 1}) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                            continue;
                        }
                        avg += mat[nx][ny];
                        cnt++;
                    }
                }
                ans[i][j] = 1.0 * avg / cnt;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 662: Maximum Width of Binary Tree
   ========================================================= */

namespace p662 {

    int widthOfBinaryTree(TreeNode* root) {
        queue<pair<TreeNode*, long>> q;
        q.push({root, 1});
        long ans = 1;
        while (q.size()) {
            int sz = q.size();
            long left = q.front().second;
            long right = left;
            for (int i = 0; i < sz; i++) {
                auto [t, id] = q.front();
                q.pop();
                right = id;

                if (t->left) {
                    q.push({t->left, (id - left) * 2});
                }
                if (t->right) {
                    q.push({t->right, (id - left) * 2 + 1});
                }
            }
            ans = max(ans, right - left + 1);
        }
        return ans;
    }


}

// /* ========================================================= 
//    Problem 663: Equal Tree Partition
//    ========================================================= */

// namespace p663 {

//     bool checkEqualTree(TreeNode* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 664: Strange Printer
   ========================================================= */

namespace p664 {

    int strangePrinter(string s) {
        int n = s.size();
        vector<vector<int>> f(n, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int i, int j) {
            if (i > j) {
                return 0;
            }
            int& ans = f[i][j];
            if (ans != -1) {
                return ans;
            }
            ans = 1 + dfs(i + 1, j);
            for (int k = i + 1; k <= j; k++) {
                if (s[i] == s[k]) {
                    ans = min(ans, dfs(i, k - 1) + dfs(k + 1, j));
                }
            }
            return ans;
        };
        return dfs(0, n - 1);
    }

}

/* ========================================================= 
   Problem 665: Non-decreasing Array
   ========================================================= */

namespace p665 {

    bool checkPossibility(vector<int>& nums) {
        int n = nums.size();
        int cnt = 0;
        for (int i = 0; i < n - 1; i++) {
            if (nums[i] > nums[i + 1]) {
                cnt++;
            
                if (cnt > 1) {
                    return false;
                }
                if (i == 0 || nums[i - 1] <= nums[i + 1]) {
                    nums[i] = nums[i + 1];
                } else {
                    nums[i + 1] = nums[i];
                }
            }
        }
        return true;
    }

}

// /* ========================================================= 
//    Problem 666: Path Sum IV
//    ========================================================= */

// namespace p666 {

//     int pathSum(vector<int>& nums) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 667: Beautiful Arrangement II
   ========================================================= */

namespace p667 {

    vector<int> constructArray(int n, int k) {
        vector<int> ans;
        int l = 1, r = n;

        while (l <= r) {
            if (k > 1) {
                if (k % 2) {
                    ans.push_back(l++);
                } else {
                    ans.push_back(r--);
                }
                k--;
            } else {
                ans.push_back(l++);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 668: Kth Smallest Number in Multiplication Table
   ========================================================= */

namespace p668 {

    int findKthNumber(int m, int n, int k) {
        int l = 1, r = m * n;
        while (l < r) {
            int mid = (l + r) / 2;
            int res = 0;
            for (int i = 1; i <= m; i++) {
                res += min(mid / i, n);
            }
            if (res >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return l;
    }
    
    int findKthNumber_v2(int m, int n, int k) {
        if (m < n) {
            swap(m, n);
        }
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        for (int i = 1; i <= n; i++) {
            pq.push({i, 1, i});
        }
        while (--k) {
            auto [x, i, j] = pq.top();
            pq.pop();
            if (i + 1 <= m) {
                pq.push({(i + 1) * j, i + 1, j});
            }
        }
        return get<0>(pq.top());
    }

}

/* ========================================================= 
   Problem 669: Trim a Binary Search Tree
   ========================================================= */

namespace p669 {

    TreeNode* trimBST(TreeNode* root, int low, int high) {
        // implementation
    }

}

/* ========================================================= 
   Problem 670: Maximum Swap
   ========================================================= */

namespace p670 {

    int maximumSwap(int num) {
        // implementation
    }

}
