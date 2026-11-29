#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 581–590  
   ========================================================= */

/* 581. Shortest Unsorted Continuous Subarray
   582. Kill Process
   583. Delete Operation for Two Strings
   584. Find Customer Referee
   585. Investments in 2016
   586. Customer Placing the Largest Number of Orders
   587. Erect the Fence
   588. Design In-Memory File System
   589. N-ary Tree Preorder Traversal
   590. N-ary Tree Postorder Traversal */

/* ========================================================= 
   Problem 581: Shortest Unsorted Continuous Subarray
   ========================================================= */

namespace p581 {

    int findUnsortedSubarray(vector<int>& nums) {
        vector<int> a(nums);
        ranges::sort(a);
        int n = a.size();
        int i = 0, j = n - 1;
        while (i <= j && nums[i] == a[i]) {
            i++;
        }
        while (i <= j && nums[j] == a[j]) {
            j--;
        }
        return j - i + 1;
    }

}

// /* ========================================================= 
//    Problem 582: Kill Process
//    ========================================================= */

// namespace p582 {

//     vector<int> killProcess(vector<int>& pid, vector<int>& ppid, int kill) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 583: Delete Operation for Two Strings
   ========================================================= */

namespace p583 {

    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();
        vector<vector<int>> f(m + 1, vector<int>(n + 1, INT_MAX));
        for (int j = 0; j <= n; j++) {
            f[0][j] = j;
        }
        for (int i = 1; i <= m; i++) {
            f[i][0] = i;
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    f[i][j] = min(f[i][j], f[i - 1][j - 1]);
                }
                f[i][j] = min({f[i][j], f[i - 1][j] + 1, f[i][j - 1] + 1});
            }
        }
        return f[m][n];
    }

}

// /* ========================================================= 
//    Problem 584: Find Customer Referee
//    ========================================================= */

// namespace p584 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 585: Investments in 2016
//    ========================================================= */

// namespace p585 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 586: Customer Placing the Largest Number of Orders
//    ========================================================= */

// namespace p586 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 587: Erect the Fence
   ========================================================= */

namespace p587 {

    vector<vector<int>> outerTrees(vector<vector<int>>& trees) {
        // implementation
    }

}

// /* ========================================================= 
//    Problem 588: Design In-Memory File System
//    ========================================================= */

// namespace p588 {

//     class FileSystem {
//     public:
//         FileSystem() {
//             // implementation
//         }

//         vector<string> ls(string path) {
//             // implementation
//         }

//         void mkdir(string path) {
//             // implementation
//         }

//         void addContentToFile(string filePath, string content) {
//             // implementation
//         }

//         string readContentFromFile(string filePath) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 589: N-ary Tree Preorder Traversal
   ========================================================= */

namespace p589 {

    vector<int> preorder(Node* root) {
        vector<int> ans;
        function<void(Node*)> dfs = [&](Node* root) {
            if (!root) {
                return;
            }
            ans.push_back(root->val);
            for (Node* v : root->children) {
                dfs(v);
            }
        };
        dfs(root);
        return ans;
    }

}

/* ========================================================= 
   Problem 590: N-ary Tree Postorder Traversal
   ========================================================= */

namespace p590 {

    vector<int> postorder(Node* root) {
        vector<int> ans;
        function<void(Node*)> dfs = [&](Node* root) {
            if (!root) {
                return;
            }
            for (Node* v : root->children) {
                dfs(v);
            }
            ans.push_back(root->val);
        };
        dfs(root);
        return ans;
    }

}
