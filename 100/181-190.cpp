#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 181–190  
   ========================================================= */

/* 181. Employees Earning More Than Their Managers
   182. Duplicate Emails
   183. Customers Who Never Order
   184. Department Highest Salary
   185. Department Top Three Salaries
   186. Reverse Words in a String II
   187. Repeated DNA Sequences
   188. Best Time to Buy and Sell Stock IV
   189. Rotate Array
   190. Reverse Bits */

/* ========================================================= 
   Problem 181: Employees Earning More Than Their Managers
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 182: Duplicate Emails
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 183: Customers Who Never Order
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 184: Department Highest Salary
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 185: Department Top Three Salaries
   ========================================================= */

// SQL problem — no C++ implementation

/* ========================================================= 
   Problem 186: Reverse Words in a String II
   ========================================================= */

namespace p186 {

    void reverseWords(vector<char>& s) {
        // implementation
    }

}

/* ========================================================= 
   Problem 187: Repeated DNA Sequences
   ========================================================= */

namespace p187 {

    vector<string> findRepeatedDnaSequences(string s) {
        int n = s.size();
        vector<string> ans;
        unordered_map<string, int> mp;
        for (int i = 0; i <= n - 10; i++) {
            string str = s.substr(i, 10);
            mp[str]++;
            if (mp[str] == 2) {
                ans.push_back(str);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 188: Best Time to Buy and Sell Stock IV
   ========================================================= */

namespace p188 {

    int maxProfit(int k, vector<int>& a) {
        int n = a.size();
        if (k * 2 >= n) {
            int ans = 0;
            for (int i = 1; i < n; i++) {
                if (a[i] > a[i - 1]) {
                    ans += a[i] - a[i - 1];
                }
            }
            return ans;
        }
        vector<vector<int>> f(n + 1, vector<int>(k + 1, INT_MIN / 2));
        for (int j = 1; j <= k; j++) {
            int s = INT_MIN;
            for (int i = 1; i <= n; i++) {  // 1 not j because of at most k
                int x = a[i - 1];
                f[i][j] = f[i - 1][j];
                f[i][j] = max(f[i][j], s + x);
                s = max(s, f[i - 1][j - 1] - x);
            }
        }
        return f[n][k];
    }

}

/* ========================================================= 
   Problem 189: Rotate Array
   ========================================================= */

namespace p189 {

    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k %= n;
        reverse(nums.begin(), nums.begin() + n - k);
        reverse(nums.begin() + n - k, nums.end());
        reverse(nums.begin(), nums.end());
    }

}

/* ========================================================= 
   Problem 190: Reverse Bits
   ========================================================= */

namespace p190 {

    int reverseBits(int n) {
        int ans = 0;
        for (int i = 0; i < 31; i++) {
            int b = n >> i & 1;
            if (b) {
                ans |= 1 << (31 - i);
            }
        }
        return ans;
    }

}
