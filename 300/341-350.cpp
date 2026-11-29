#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 341–350  
   ========================================================= */

/* 341. Flatten Nested List Iterator
   342. Power of Four
   343. Integer Break
   344. Reverse String
   345. Reverse Vowels of a String
   346. Moving Average from Data Stream
   347. Top K Frequent Elements
   348. Design Tic-Tac-Toe
   349. Intersection of Two Arrays
   350. Intersection of Two Arrays II */

/* ========================================================= 
   Problem 341: Flatten Nested List Iterator
   ========================================================= */

namespace p341 {

    class NestedIterator {
    public:
        vector<int> a;
        int i = 0;

        NestedIterator(vector<NestedInteger>& nestedList) {
            function<void(vector<NestedInteger>&)> dfs = [&](vector<NestedInteger>& nestedList) {
                for (auto& ni : nestedList) {
                    if (ni.isInteger()) {
                        a.push_back(ni.getInteger());
                    } else {
                        dfs(ni.getList());
                    }
                }
            };

            dfs(nestedList);
        }

        int next() {
            return a[i++];
        }

        bool hasNext() {
            return i < a.size();
        }
    };

}

/* ========================================================= 
   Problem 342: Power of Four
   ========================================================= */

namespace p342 {

    bool isPowerOfFour(int n) {
        if (n <= 0) {
            return false;
        }
        while (n % 4 == 0) {
            n /= 4;
        }
        return n == 1;
    }

}

/* ========================================================= 
   Problem 343: Integer Break
   ========================================================= */

namespace p343 {

    int integerBreak(int n) {
        vector<int> f(n + 1);
        f[1] = f[2] = 1;
        for (int i = 3; i <= n; i++) {
            for (int x = 1; x < i; x++) {
                f[i] = max({f[i], f[i - x] * x, (i - x) * x});
            }
        }
        return f[n];
    }

}

/* ========================================================= 
   Problem 344: Reverse String
   ========================================================= */

namespace p344 {

    void reverseString(vector<char>& s) {
        ranges::reverse(s);
    }

}

/* ========================================================= 
   Problem 345: Reverse Vowels of a String
   ========================================================= */

namespace p345 {

    string reverseVowels(string str) {
        string vowels = "aeiouAEIOU";
        set<char> s(vowels.begin(), vowels.end());
        int n = str.size();
        int i = 0, j = n - 1;
        while (i <= j) {
            while (i <= j && !s.contains(str[i])) {
                i++;
            }
            while (i <= j && !s.contains(str[j])) {
                j--;
            }
            if (i <= j) {
                swap(str[i], str[j]);
                i++;
                j--;
            }
        }
        return str;
    }

}

// /* ========================================================= 
//    Problem 346: Moving Average from Data Stream
//    ========================================================= */

// namespace p346 {

//     class MovingAverage {
//     public:
//         MovingAverage(int size) {
//             // implementation
//         }

//         double next(int val) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 347: Top K Frequent Elements
   ========================================================= */

namespace p347 {

    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        for (int x : nums) {
            mp[x]++;
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>> pq;
        for (auto [x, cnt] : mp) {
            pq.push({-cnt, x});
            if (pq.size() > k) {
                pq.pop();
            }
        }
        vector<int> ans;
        while (k--) {
            if (pq.empty()) {
                break;
            }
            auto [_, x] = pq.top();
            pq.pop();
            ans.push_back(x); 
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 348: Design Tic-Tac-Toe
//    ========================================================= */

// namespace p348 {

//     class TicTacToe {
//     public:
//         TicTacToe(int n) {
//             // implementation
//         }

//         int move(int row, int col, int player) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 349: Intersection of Two Arrays
   ========================================================= */

namespace p349 {

    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> s(nums1.begin(), nums1.end());
        vector<int> ans;

        for (int x : nums2) {
            if (s.erase(x)) {
                ans.push_back(x);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 350: Intersection of Two Arrays II
   ========================================================= */

namespace p350 {

    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> mp;
        for (int x : nums1) {
            mp[x]++;
        }
        vector<int> ans;
        for (int x : nums2) {
            if (mp[x] > 0) {
                ans.push_back(x);
                mp[x]--;
            }
        }
        return ans;
    }

}
