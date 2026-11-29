#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 251–260  
   ========================================================= */

/* 251. Flatten 2D Vector
   252. Meeting Rooms
   253. Meeting Rooms II
   254. Factor Combinations
   255. Verify Preorder Sequence in Binary Search Tree
   256. Paint House
   257. Binary Tree Paths
   258. Add Digits
   259. 3Sum Smaller
   260. Single Number III */

// /* ========================================================= 
//    Problem 251: Flatten 2D Vector
//    ========================================================= */

// namespace p251 {

//     class Vector2D {
//     public:
//         Vector2D(vector<vector<int>>& vec) {
//             // implementation
//         }

//         int next() {
//             // implementation
//         }

//         bool hasNext() {
//             // implementation
//         }
//     };

// }

// /* ========================================================= 
//    Problem 252: Meeting Rooms
//    ========================================================= */

// namespace p252 {

//     bool canAttendMeetings(vector<vector<int>>& intervals) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 253: Meeting Rooms II
//    ========================================================= */

// namespace p253 {

//     int minMeetingRooms(vector<vector<int>>& intervals) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 254: Factor Combinations
//    ========================================================= */

// namespace p254 {

//     vector<vector<int>> getFactors(int n) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 255: Verify Preorder Sequence in Binary Search Tree
//    ========================================================= */

// namespace p255 {

//     bool verifyPreorder(vector<int>& preorder) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 256: Paint House
//    ========================================================= */

// namespace p256 {

//     int minCost(vector<vector<int>>& costs) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 257: Binary Tree Paths
   ========================================================= */

namespace p257 {

    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> ans;
        string path;
        function<void(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return;
            }
            string cur = (path.empty() ? "" : "->") + to_string(root->val);
            path += cur;
            if (!root->left && !root->right) {
                ans.push_back(path);
            } else {
                dfs(root->left);
                dfs(root->right);
            }
            path.resize(path.size() - cur.size());
        };
        dfs(root);
        return ans;
    }

}

/* ========================================================= 
   Problem 258: Add Digits
   ========================================================= */

namespace p258 {

    int addDigits(int x) {
        while (x >= 10) {
            int y = 0;
            while (x) {
                y += x % 10;
                x /= 10;
            }
            x = y;
        }
        return x;
    }

}

// /* ========================================================= 
//    Problem 259: 3Sum Smaller
//    ========================================================= */

// namespace p259 {

//     int threeSumSmaller(vector<int>& nums, int target) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 260: Single Number III
   ========================================================= */

namespace p260 {

    vector<int> singleNumber(vector<int>& nums) {
        long s = 0;
        for (int x : nums) {
            s ^= x;
        }
        int low_bit = s & -s;
        int x1 = 0, x2 = 0;
        for (int x : nums) {
            if (low_bit & x) {
                x1 ^= x;
            } else {
                x2 ^= x;
            }
        }
        return {x1, x2};
    }

}
