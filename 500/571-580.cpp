#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 571–580  
   ========================================================= */

/* 571. Find Median Given Frequency of Numbers
   572. Subtree of Another Tree
   573. Squirrel Simulation
   574. Winning Candidate
   575. Distribute Candies
   576. Out of Boundary Paths
   577. Employee Bonus
   578. Get Highest Answer Rate Question
   579. Find Cumulative Salary of an Employee
   580. Count Student Number in Departments */

// /* ========================================================= 
//    Problem 571: Find Median Given Frequency of Numbers
//    ========================================================= */

// namespace p571 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 572: Subtree of Another Tree
   ========================================================= */

namespace p572 {

    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        function<bool(TreeNode*, TreeNode*)> dfs = [&](TreeNode* s, TreeNode* t) {
            if (!s || !t) {
                return s == t;
            }
            return s->val == t->val && dfs(s->left, t->left) && dfs(s->right, t->right);
        };

        if (!subRoot) {
            return true;
        }
        if (!root) {
            return !subRoot;
        }
        if (dfs(root, subRoot)) {
            return true;
        }
        if (isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot)) {
            return true;
        }
        return false;
    }

}

// /* ========================================================= 
//    Problem 573: Squirrel Simulation
//    ========================================================= */

// namespace p573 {

//     int minDistance(int height, int width, vector<int>& tree, vector<int>& squirrel, vector<vector<int>>& nuts) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 574: Winning Candidate
//    ========================================================= */

// namespace p574 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 575: Distribute Candies
   ========================================================= */

namespace p575 {

    int distributeCandies(vector<int>& a) {
        unordered_map<int, int> mp;
        for (int x : a) {
            mp[x]++;
        }
        return min(mp.size(), a.size() / 2);
    }

}

/* ========================================================= 
   Problem 576: Out of Boundary Paths
   ========================================================= */

namespace p576 {

    int findPaths(int m, int n, int limit, int r, int c) {
        const int MOD = 1e9 + 7;
        vector<vector<vector<int>>> f(limit + 1, vector<vector<int>>(m, vector<int>(n, -1)));
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        function<int(int, int, int)> dfs = [&](int i, int j, int cnt) {
            if (i < 0 || i >= m || j < 0 || j >= n) {
                return 1;
            }
            if (cnt == limit) {
                return 0;
            }
            int& x = f[cnt][i][j];
            if (x != -1) {
                return x;
            }
            x = 0;
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k];
                int ny = j + dy[k];
                x += dfs(nx, ny, cnt + 1);
                x %= MOD;
            }
            return x;
        };
        return dfs(r, c, 0);
    }

}

// /* ========================================================= 
//    Problem 577: Employee Bonus
//    ========================================================= */

// namespace p577 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 578: Get Highest Answer Rate Question
//    ========================================================= */

// namespace p578 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 579: Find Cumulative Salary of an Employee
//    ========================================================= */

// namespace p579 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 580: Count Student Number in Departments
//    ========================================================= */

// namespace p580 {

//     // SQL problem
//     // implementation

// }
