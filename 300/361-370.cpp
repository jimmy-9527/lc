#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 361–370  
   ========================================================= */

/* 361. Bomb Enemy
   362. Design Hit Counter
   363. Max Sum of Rectangle No Larger Than K
   364. Nested List Weight Sum II
   365. Water and Jug Problem
   366. Find Leaves of Binary Tree
   367. Valid Perfect Square
   368. Largest Divisible Subset
   369. Plus One Linked List
   370. Range Addition */

// /* ========================================================= 
//    Problem 361: Bomb Enemy
//    ========================================================= */

// namespace p361 {

//     int maxKilledEnemies(vector<vector<char>>& grid) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 362: Design Hit Counter
//    ========================================================= */

// namespace p362 {

//     class HitCounter {
//     public:
//         HitCounter() {
//             // implementation
//         }

//         void hit(int timestamp) {
//             // implementation
//         }

//         int getHits(int timestamp) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 363: Max Sum of Rectangle No Larger Than K
   ========================================================= */

namespace p363 {

    int maxSumSubmatrix(vector<vector<int>>& mat, int k) {
        int m = mat.size();
        int n = mat[0].size();
        bool transpose = m > n;
        if (transpose) {
            vector<vector<int>> transposed(n, vector<int>(m));
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < n; ++j) {
                    transposed[j][i] = mat[i][j];
                }
            }
            mat = move(transposed);
            m = mat.size();
            n = mat[0].size();
        }

        vector<vector<int>> s(m + 1, vector<int>(n + 1));
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                s[i][j] = s[i - 1][j] + mat[i - 1][j - 1];
            }
        }
        int ans = INT_MIN;
        for (int i = 1; i <= m; i++) {
            for (int i2 = i; i2 <= m; i2++) {
                set<int> st{0};
                int x = 0;
                for (int j = 1; j <= n; j++) {
                    x += s[i2][j] - s[i - 1][j];
                    auto it = st.lower_bound(x - k);
                    if (it != st.end()) {
                        ans = max(ans, x - *it);
                    }
                    st.insert(x);
                }
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 364: Nested List Weight Sum II
//    ========================================================= */

// namespace p364 {

//     int depthSumInverse(vector<NestedInteger>& nestedList) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 365: Water and Jug Problem
   ========================================================= */

namespace p365 {

    bool canMeasureWater(int x, int y, int target) {
        if (x + y < target) {
            return false;
        }
        return target % gcd(x, y) == 0;
    }

}

// /* ========================================================= 
//    Problem 366: Find Leaves of Binary Tree
//    ========================================================= */

// namespace p366 {

//     vector<vector<int>> findLeaves(TreeNode* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 367: Valid Perfect Square
   ========================================================= */

namespace p367 {

    bool isPerfectSquare(int x) {
        int l = 1, r = x;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (1LL * mid * mid < x) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return 1LL * l * l == x;
    }

}

/* ========================================================= 
   Problem 368: Largest Divisible Subset
   ========================================================= */

namespace p368 {

    vector<int> largestDivisibleSubset(vector<int>& nums) {
        int n = nums.size();
        ranges::sort(nums);

        vector<int> f(n, 1), g(n, -1);
        int res_idx = 0;

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] % nums[j] == 0 && f[j] + 1 > f[i]) {
                    f[i] = f[j] + 1;
                    g[i] = j;
                }
            }

            if (f[i] > f[res_idx]) {
                res_idx = i;
            }
        }

        vector<int> ans;
        while (res_idx != -1) {
            ans.push_back(nums[res_idx]);
            res_idx = g[res_idx];
        }

        return ans;
    }

}

// /* ========================================================= 
//    Problem 369: Plus One Linked List
//    ========================================================= */

// namespace p369 {

//     ListNode* plusOne(ListNode* head) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 370: Range Addition
//    ========================================================= */

// namespace p370 {

//     vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
//         // implementation
//     }

// }
