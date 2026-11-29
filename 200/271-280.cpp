#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 271–280  
   ========================================================= */

/* 271. Encode and Decode Strings
   272. Closest Binary Search Tree Value II
   273. Integer to English Words
   274. H-Index
   275. H-Index II
   276. Paint Fence
   277. Find the Celebrity
   278. First Bad Version
   279. Perfect Squares
   280. Wiggle Sort */

// /* ========================================================= 
//    Problem 271: Encode and Decode Strings
//    ========================================================= */

// namespace p271 {

//     string encode(vector<string>& strs) {
//         // implementation
//     }

//     vector<string> decode(string s) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 272: Closest Binary Search Tree Value II
//    ========================================================= */

// namespace p272 {

//     vector<int> closestKValues(TreeNode* root, double target, int k) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 273: Integer to English Words
   ========================================================= */

namespace p273 {

    string numberToWords(int x) {
        if (x == 0) {
            return "Zero";
        }
        vector<string> below_20 = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten","Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
        vector<string> tens = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
        vector<string> thousands = {"Billion ", "Million ", "Thousand ", ""};
        function<string(int)> get = [&](int x) {
            if (x < 20) {
                return below_20[x];
            }
            string ans;
            int h = x / 100;
            if (h) {
                ans += below_20[h] + " Hundred";
            }
            x = x % 100;
            if (x >= 20) {
                int t = x / 10;
                ans += (ans.empty() ? "" : " ") + tens[t];
                x %= 10;
            }

            if (x) {
                ans += (ans.empty() ? "" : " ") + below_20[x];
            }
            return ans;
        };

        string ans;
        int base = 1e9;
        for (int i = 0; i < 4; i++) {
            int y = x / base;
            if (y) {
                ans += get(y) + " " + thousands[i];
            }
            x %= base;
            base /= 1000;
        }
        if (ans.back() == ' ') {
            ans.pop_back();
        }
        
        return ans;
    }

}

/* ========================================================= 
   Problem 274: H-Index
   ========================================================= */

namespace p274 {

    int hIndex(vector<int>& a) {
        ranges::sort(a, greater<int>());
        int n = a.size();
        for (int i = 0; i < n; i++) {
            if (a[i] < i + 1) {
                return i;
            }
        }
        return n;
    }

}

/* ========================================================= 
   Problem 275: H-Index II
   ========================================================= */

namespace p275 {

    int hIndex(vector<int>& a) {
        int n = a.size();
        int l = 0, r = n;
        while (l < r) {
            int mid = (l + r + 1) / 2;
            if (a[n - mid] >= mid) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l;
    }

}

// /* ========================================================= 
//    Problem 276: Paint Fence
//    ========================================================= */

// namespace p276 {

//     int numWays(int n, int k) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 277: Find the Celebrity
//    ========================================================= */

// namespace p277 {

//     int findCelebrity(int n) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 278: First Bad Version
   ========================================================= */

namespace p278 {

    int firstBadVersion(int n) {
        int l = 1, r = n;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (isBadVersion(mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return l;
    }

}

/* ========================================================= 
   Problem 279: Perfect Squares
   ========================================================= */

namespace p279 {

    int numSquares(int n) {
        vector<int> f(n + 1, INT_MAX);
        f[0] = 0, f[1] = 1;
        for (int i = 2; i <= n; i++) {
            for (int x = 1; x <= i / x; x++) {
                f[i] = min(f[i], f[i - x * x] + 1);
            }
        }
        return f[n];
    }

}

// /* ========================================================= 
//    Problem 280: Wiggle Sort
//    ========================================================= */

// namespace p280 {

//     void wiggleSort(vector<int>& nums) {
//         // implementation
//     }

// }
