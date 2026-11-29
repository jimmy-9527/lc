#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 261–270  
   ========================================================= */

/* 261. Graph Valid Tree
   262. Trips and Users
   263. Ugly Number
   264. Ugly Number II
   265. Paint House II
   266. Palindrome Permutation
   267. Palindrome Permutation II
   268. Missing Number
   269. Alien Dictionary
   270. Closest Binary Search Tree Value */

// /* ========================================================= 
//    Problem 261: Graph Valid Tree
//    ========================================================= */

// namespace p261 {

//     bool validTree(int n, vector<vector<int>>& edges) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 262: Trips and Users
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 263: Ugly Number
   ========================================================= */

namespace p263 {

    bool isUgly(int n) {
        if (n == 0) {
            return false;
        }
        for (int x : {2, 3, 5}) {
            while (n % x == 0) {
                n /= x;
            }
        }
        return n == 1;
    }

}

/* ========================================================= 
   Problem 264: Ugly Number II
   ========================================================= */

namespace p264 {

    int nthUglyNumber(int n) {
        vector<int> a{1};
        int p2 = 0, p3 = 0, p5 = 0;
        while (--n) {
            int x2 = a[p2] * 2;
            int x3 = a[p3] * 3;
            int x5 = a[p5] * 5;
            int min_v = min({x2, x3, x5});
            a.push_back(min_v);

            if (min_v == x2) {
                p2++;
            }
            if (min_v == x3) {
                p3++;
            }
            if (min_v == x5) {
                p5++;
            }
        }
        return a.back();
    }

}

// /* ========================================================= 
//    Problem 265: Paint House II
//    ========================================================= */

// namespace p265 {

//     int minCostII(vector<vector<int>>& costs) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 266: Palindrome Permutation
//    ========================================================= */

// namespace p266 {

//     bool canPermutePalindrome(string s) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 267: Palindrome Permutation II
//    ========================================================= */

// namespace p267 {

//     vector<string> generatePalindromes(string s) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 268: Missing Number
   ========================================================= */

namespace p268 {

    int missingNumber(vector<int>& nums) {
        int n = nums.size();
        int sum = n * (n + 1) / 2;
        for (int x : nums) {
            sum -= x;
        }
        return sum;
    }

}

// /* ========================================================= 
//    Problem 269: Alien Dictionary
//    ========================================================= */

// namespace p269 {

//     string alienOrder(vector<string>& words) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 270: Closest Binary Search Tree Value
//    ========================================================= */

// namespace p270 {

//     int closestValue(TreeNode* root, double target) {
//         // implementation
//     }

// }
