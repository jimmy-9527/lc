#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 611–620  
   ========================================================= */

/* 611. Valid Triangle Number
   612. Shortest Distance in a Plane
   613. Shortest Distance in a Line
   614. Second Degree Follower
   615. Average Salary: Departments VS Company
   616. Add Bold Tag in String
   617. Merge Two Binary Trees
   618. Students Report By Geography
   619. Biggest Single Number
   620. Not Boring Movies */

/* ========================================================= 
   Problem 611: Valid Triangle Number
   ========================================================= */

namespace p611 {

    int triangleNumber(vector<int>& nums) {
        ranges::sort(nums);
        int n = nums.size();
        int ans = 0;
        for (int k = 2; k < n; k++) {
            int c = nums[k];
            int i = 0, j = k - 1;
            while (i < j) {
                int sum = nums[i] + nums[j];
                if (sum > c) {
                    ans += j - i;
                    j--;
                } else {
                    i++;
                }
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 612: Shortest Distance in a Plane
//    ========================================================= */

// namespace p612 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 613: Shortest Distance in a Line
//    ========================================================= */

// namespace p613 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 614: Second Degree Follower
//    ========================================================= */

// namespace p614 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 615: Average Salary: Departments VS Company
//    ========================================================= */

// namespace p615 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 616: Add Bold Tag in String
//    ========================================================= */

// namespace p616 {

//     string addBoldTag(string s, vector<string>& words) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 617: Merge Two Binary Trees
   ========================================================= */

namespace p617 {

    TreeNode* mergeTrees(TreeNode* root1, TreeNode* root2) {
        if (!root1 || !root2) {
            return root1 ? root1 : root2;
        }
        TreeNode* root = new TreeNode(root1->val + root2->val);
        root->left = mergeTrees(root1->left, root2->left);
        root->right = mergeTrees(root1->right, root2->right);
        return root;
    }

}

// /* ========================================================= 
//    Problem 618: Students Report By Geography
//    ========================================================= */

// namespace p618 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 619: Biggest Single Number
//    ========================================================= */

// namespace p619 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 620: Not Boring Movies
   ========================================================= */

namespace p620 {

    // SQL problem
    // implementation

}
