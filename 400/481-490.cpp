#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 481–490  
   ========================================================= */

/* 481. Magical String
   482. License Key Formatting
   483. Smallest Good Base
   484. Find Permutation
   485. Max Consecutive Ones
   486. Predict the Winner
   487. Max Consecutive Ones II
   488. Zuma Game
   489. Robot Room Cleaner
   490. The Maze */

/* ========================================================= 
   Problem 481: Magical String
   ========================================================= */

namespace p481 {

    int magicalString(int n) {
        string str = "122";
        if (n < 3) {
            return 1;
        }
        int i = 2;
        int x = 1;
        int ans = 1;
        while (str.size() < n) {
            int cnt = str[i] - '0';
            for (int i = 0; i < cnt && str.size() < n; i++) {
                str.push_back('0' + x);
                if (x == 1) {
                    ans++;
                }
            }
            x = 3 - x;
            i++;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 482: License Key Formatting
   ========================================================= */

namespace p482 {

    string licenseKeyFormatting(string s, int k) {
        int cnt = 0;
        string str;
        for (char ch : s) {
            if (ch != '-') {
                str.push_back(toupper(ch));
            }
        }
        int r = str.size() % k;
        string ans = str.substr(0, r);
        if (r) {
            ans += "-";
        }
        for (int i = r; i < str.size(); i += k) {
            string temp = str.substr(i, k);
            ans += temp + "-";
        }
        if (ans.size()) {
            ans.pop_back();
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 483: Smallest Good Base
   ========================================================= */

namespace p483 {

    string smallestGoodBase(string n) {
        // implementation
    }

}

// /* ========================================================= 
//    Problem 484: Find Permutation
//    ========================================================= */

// namespace p484 {

//     vector<int> findPermutation(string s) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 485: Max Consecutive Ones
   ========================================================= */

namespace p485 {

    int findMaxConsecutiveOnes(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;
        int i = 0;
        while (i < n) {
            while (i < n && nums[i] == 0) {
                i++;
            }
            int left = i;
            while (i < n && nums[i] == 1) {
                i++;
            }
            ans = max(ans, i - left);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 486: Predict the Winner
   ========================================================= */

namespace p486 {

    bool predictTheWinner(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> f(n, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int i, int j) {
            if (i == j) {
                return nums[i];
            }
            if (f[i][j] != -1) {
                return f[i][j];
            }
            return f[i][j] = max(nums[i] - dfs(i + 1, j), nums[j] - dfs(i, j - 1));
        };
        return dfs(0, n - 1) >= 0;
    }

}

// /* ========================================================= 
//    Problem 487: Max Consecutive Ones II
//    ========================================================= */

// namespace p487 {

//     int findMaxConsecutiveOnes(vector<int>& nums) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 488: Zuma Game
   ========================================================= */

namespace p488 {

    int findMinStep(string board, string hand) {
        // implementation
    }

}

// /* ========================================================= 
//    Problem 489: Robot Room Cleaner
//    ========================================================= */

// namespace p489 {

//     void cleanRoom(Robot& robot) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 490: The Maze
//    ========================================================= */

// namespace p490 {

//     bool hasPath(vector<vector<int>>& maze, vector<int>& start, vector<int>& destination) {
//         // implementation
//     }

// }
