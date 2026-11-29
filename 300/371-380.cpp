#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 371–380  
   ========================================================= */

/* 371. Sum of Two Integers
   372. Super Pow
   373. Find K Pairs with Smallest Sums
   374. Guess Number Higher or Lower
   375. Guess Number Higher or Lower II
   376. Wiggle Subsequence
   377. Combination Sum IV
   378. Kth Smallest Element in a Sorted Matrix
   379. Design Phone Directory
   380. Insert Delete GetRandom O(1) */

/* ========================================================= 
   Problem 371: Sum of Two Integers
   ========================================================= */

namespace p371 {

    int getSum(int a, int b) {
        while (b != 0) {
            int x = a ^ b;
            int y = a & b;
            a = x;
            b = y << 1;
        }
        return a;
    }

}

/* ========================================================= 
   Problem 372: Super Pow
   ========================================================= */

namespace p372 {

    int power(int a, int b) {
        a %= 1337;
        int ans = 1;

        while (b) {
            if (b & 1) {
                ans = ans * a % 1337;
            }
            a = a * a % 1337;
            b >>= 1;
        }

        return ans;
    }

    int superPow(int a, vector<int>& b) {
        if (b.size() == 1) {
            return power(a, b[0]);
        }

        int x = b.back();
        b.pop_back();

        return power(superPow(a, b), 10) * power(a, x) % 1337;
    }

}

/* ========================================================= 
   Problem 373: Find K Pairs with Smallest Sums
   ========================================================= */

namespace p373 {

    vector<vector<int>> kSmallestPairs(vector<int>& a, vector<int>& b, int k) {
        int m = a.size();
        int n = b.size();
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
        for (int i = 0; i < m; i++) {
            pq.push({a[i] + b[0], i, 0});
        }

        vector<vector<int>> ans;
        while (ans.size() < k && !pq.empty()) {  
            auto t = pq.top();
            int v = t[0], i = t[1], j = t[2];
            pq.pop();

            ans.push_back({a[i], b[j]});
            if (j + 1 < n) {
                pq.push({a[i] + b[j + 1], i, j + 1});
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 374: Guess Number Higher or Lower
   ========================================================= */

namespace p374 {

    int guessNumber(int x) {
        int l = 0, r = x;
        while (l < r) {
            int mid = l + (r - l) / 2;
            int res = guess(mid);
            if (res == 0) {
                return mid;
            }
            if (res < 0) {  // real - guess
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return l;
    }

}

/* ========================================================= 
   Problem 375: Guess Number Higher or Lower II
   ========================================================= */

namespace p375 {

    // [1, n]
    int getMoneyAmount(int n) {
        vector<vector<int>> f(n + 1, vector<int>(n + 1, -1));
        function<int(int, int)> dfs = [&](int l, int r) {
            if (l >= r) {
                return 0;
            }
            int& x = f[l][r];
            if (x != -1) {
                return x;
            }
            x = INT_MAX;
            for (int k = l; k <= r; k++) {
                x = min(x, k + max(dfs(l, k - 1), dfs(k + 1, r)));
            }
            return x;
        };

        return dfs(1, n);
    }

}

/* ========================================================= 
   Problem 376: Wiggle Subsequence
   ========================================================= */

namespace p376 {

    int wiggleMaxLength(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> f(n, vector<int>(2));
        f[0][0] = 1, f[0][1] = 1;
        int ans = 1;
        for (int i = 1; i < n; i++) {
            int x = nums[i];
            // f[i] = f[i - 1];
            for (int j = 0; j < i; j++) {
                int y = nums[j];
                if (y < x) {
                    f[i][1] = max(f[i][1], f[j][0] + 1);
                } else if (y > x) {
                    f[i][0] = max(f[i][0], f[j][1] + 1);
                }
            }
            ans = max({ans, f[i][0], f[i][1]});
        }
        
        // return max(f[n - 1][0], f[n - 1][1]);
        return ans;
    }

}

/* ========================================================= 
   Problem 377: Combination Sum IV
   ========================================================= */

namespace p377 {

    // permutations, unbounded Knapsack Problem
    int combinationSum4(vector<int>& nums, int m) {
        vector<double> f(m + 1, 0);
        f[0] = 1;
        for (int j = 1; j <= m; j++) {
            for (int x : nums) {
                if (j >= x) {
                    f[j] += f[j - x];
                }
            }
        }
        return f[m];
    }

}

/* ========================================================= 
   Problem 378: Kth Smallest Element in a Sorted Matrix
   ========================================================= */

namespace p378 {

    int kthSmallest(vector<vector<int>>& mat, int k) {
        int m = mat.size();
        int n = mat[0].size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        for (int j = 0; j < n; j++) {
            pq.push({mat[0][j], 0, j});
        }
        while (--k) {
            auto [_, i, j] = pq.top();
            pq.pop();
            if (i + 1 < m) {
                pq.push({mat[i + 1][j], i + 1, j});
            }
        }
        return get<0>(pq.top());
    }

}

// /* ========================================================= 
//    Problem 379: Design Phone Directory
//    ========================================================= */

// namespace p379 {

//     class PhoneDirectory {
//     public:
//         PhoneDirectory(int maxNumbers) {
//             // implementation
//         }

//         int get() {
//             // implementation
//         }

//         bool check(int number) {
//             // implementation
//         }

//         void release(int number) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 380: Insert Delete GetRandom O(1)
   ========================================================= */

namespace p380 {

    class RandomizedSet {
    public:
        vector<int> a;
        unordered_map<int, int> mp;

        bool insert(int x) {
            if (mp.contains(x)) {
                return false;
            }
            a.push_back(x);
            mp[x] = a.size() - 1;
            return true;
        }
        
        bool remove(int x) {
            if (!mp.contains(x)) {
                return false;
            }

            int idx = mp[x];
            if (idx != a.size() - 1) {
                mp[a.back()] = idx;
                // mp[x] = a.size() - 1;
                swap(a[idx], a.back());
            }
            a.pop_back();
            mp.erase(x);
            return true;
        }
        
        int getRandom() {
            int idx = rand() % a.size();
            return a[idx];
        }
    };

}
