#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 241–250  
   ========================================================= */

/* 241. Different Ways to Add Parentheses
   242. Valid Anagram
   243. Shortest Word Distance
   244. Shortest Word Distance II
   245. Shortest Word Distance III
   246. Strobogrammatic Number
   247. Strobogrammatic Number II
   248. Strobogrammatic Number III
   249. Group Shifted Strings
   250. Count Univalue Subtrees */

/* ========================================================= 
   Problem 241: Different Ways to Add Parentheses
   ========================================================= */

namespace p241 {

    vector<int> diffWaysToCompute(string str) {
        vector<int> a;
        int n = str.size();
        int i = 0;
        while (i < n) {
            char ch = str[i];
            if (isdigit(ch)) {
                int left = i;
                while (i < n && isdigit(str[i])) {
                    i++;
                }
                int x = stoi(str.substr(left, i - left));
                a.push_back(x);
            } else {
                if (ch == '+') {
                    a.push_back(-1);
                } else if (ch == '-') {
                    a.push_back(-2);
                } else {
                    a.push_back(-3);
                }
                i++;
            }
        }

        n = a.size();
        vector<vector<vector<int>>> f(n, vector<vector<int>>(n));
        for (int i = 0; i < n; i += 2) {
            f[i][i] = {a[i]};
        }
        for (int i = n - 1; i >= 0; i -= 2) {
            for (int j = i + 2; j < n; j += 2) {
                for (int k = i + 1; k < j; k += 2) {
                    int op = a[k];
                    for (int x : f[i][k - 1]) {
                        for (int y : f[k + 1][j]) {
                            if (op == -1) {
                                f[i][j].push_back(x + y);
                            } else if (op == -2) {
                                f[i][j].push_back(x - y);
                            } else if (op == -3) {
                                f[i][j].push_back(x * y);
                            } else {
                                throw;
                            }
                        }
                    }
                }
            }
        }

        return f[0][n - 1];
    }

}

/* ========================================================= 
   Problem 242: Valid Anagram
   ========================================================= */

namespace p242 {

    bool isAnagram(string s, string t) {
       ranges::sort(s);
       ranges::sort(t);
       return s == t; 
    }

}

// /* ========================================================= 
//    Problem 243: Shortest Word Distance
//    ========================================================= */

// namespace p243 {

//     int shortestDistance(vector<string>& wordsDict, string word1, string word2) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 244: Shortest Word Distance II
//    ========================================================= */

// namespace p244 {

//     class WordDistance {
//     public:
//         WordDistance(vector<string>& wordsDict) {
//             // implementation
//         }

//         int shortest(string word1, string word2) {
//             // implementation
//         }
//     };

// }

// /* ========================================================= 
//    Problem 245: Shortest Word Distance III
//    ========================================================= */

// namespace p245 {

//     int shortestWordDistance(vector<string>& wordsDict, string word1, string word2) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 246: Strobogrammatic Number
//    ========================================================= */

// namespace p246 {

//     bool isStrobogrammatic(string num) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 247: Strobogrammatic Number II
//    ========================================================= */

// namespace p247 {

//     vector<string> findStrobogrammatic(int n) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 248: Strobogrammatic Number III
//    ========================================================= */

// namespace p248 {

//     int strobogrammaticInRange(string low, string high) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 249: Group Shifted Strings
//    ========================================================= */

// namespace p249 {

//     vector<vector<string>> groupStrings(vector<string>& strings) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 250: Count Univalue Subtrees
//    ========================================================= */

// namespace p250 {

//     int countUnivalSubtrees(TreeNode* root) {
//         // implementation
//     }

// }
