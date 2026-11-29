#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 311–320  
   ========================================================= */

/* 311. Sparse Matrix Multiplication
   312. Burst Balloons
   313. Super Ugly Number
   314. Binary Tree Vertical Order Traversal
   315. Count of Smaller Numbers After Self
   316. Remove Duplicate Letters
   317. Shortest Distance from All Buildings
   318. Maximum Product of Word Lengths
   319. Bulb Switcher
   320. Generalized Abbreviation */

// /* ========================================================= 
//    Problem 311: Sparse Matrix Multiplication
//    ========================================================= */

// namespace p311 {

//     vector<vector<int>> multiply(vector<vector<int>>& mat1, vector<vector<int>>& mat2) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 312: Burst Balloons
   ========================================================= */

namespace p312 {

    int maxCoins(vector<int>& nums) {
        nums.insert(nums.begin(), 1);
        nums.push_back(1);
        int n = nums.size();
        vector<vector<int>> f(n, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int left, int right) {
            if (left > right) {
                return 0;
            }
            int& x = f[left][right];
            if (x != -1) {
                return x;
            }

            if (left == right) {
                return x = nums[left - 1] * nums[left] * nums[right + 1];
            }

            int ans = 0;
            for (int i = left; i <= right; i++) {
                ans = max(ans, dfs(left, i - 1) +
                                dfs(i + 1, right) +
                                nums[left - 1] * nums[i] * nums[right + 1]);
            }
            return x = ans;
        };
        return dfs(1, n - 2);
    }

}

/* ========================================================= 
   Problem 313: Super Ugly Number
   ========================================================= */

namespace p313 {

    int nthSuperUglyNumber(int n, vector<int>& primes) {
        vector<int> f(n + 1);
        f[1] = 1;

        int m = primes.size();
        vector<int> pointers(m, 1);

        for (int x = 2; x <= n; x++) {
            long long min_v = LLONG_MAX;

            for (int k = 0; k < m; k++) {
                min_v = min(min_v, 1LL * f[pointers[k]] * primes[k]);
            }
            f[x] = min_v;

            for (int k = 0; k < m; k++) {
                if (1LL * f[pointers[k]] * primes[k] == min_v) {
                    pointers[k]++;
                }
            }
        }

        return f[n];
    }

}

// /* ========================================================= 
//    Problem 314: Binary Tree Vertical Order Traversal
//    ========================================================= */

// namespace p314 {

//     vector<vector<int>> verticalOrder(TreeNode* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 315: Count of Smaller Numbers After Self
   ========================================================= */

namespace p315 {

    vector<int> countSmaller(vector<int>& nums) {
        vector<int> a = nums;
        ranges::sort(a);
        a.erase(unique(a.begin(), a.end()), a.end());

        int n = a.size();
        vector<int> tr(n + 1);

        function<void(int, int)> add = [&](int idx, int diff) {
            for (int i = idx; i <= n; i += (i & -i)) {
                tr[i] += diff;
            }
        };

        function<int(int)> query = [&](int idx) {
            int sum = 0;
            for (int i = idx; i > 0; i -= (i & -i)) {
                sum += tr[i];
            }
            return sum;
        };

        int m = nums.size();
        vector<int> ans(m);

        for (int i = m - 1; i >= 0; i--) {
            int x = lower_bound(a.begin(), a.end(), nums[i]) - a.begin();
            int cnt = query(x);
            ans[i] = cnt;
            add(x, 1);
        }

        return ans;
    }
    
    // vector<int> countSmaller(vector<int>& nums) {
    //     int n = nums.size();
    //     vector<int> ans(n);
    //     vector<int> idx(n);
    //     iota(idx.begin(), idx.end(), 0);
    //     function<void(int, int)> merge = [&](int l, int r) {
    //         if (l >= r) {
    //             return;
    //         }
    //         int mid = (l + r) / 2;
    //         merge(l, mid);
    //         merge(mid + 1, r);

    //         vector<int> cp;
    //         int j = mid + 1;
    //         for (int i = l; i <= mid; i++) {
    //             while (j <= r && nums[idx[i]] > nums[idx[j]]) {
    //                 cp.push_back(idx[j]);
    //                 j++;
    //             }
    //             ans[idx[i]] += j - mid - 1;
    //             cp.push_back(idx[i]);
    //         }
    //         while (j <= r) {
    //             cp.push_back(idx[j]);
    //             j++;
    //         }
    //         for (int i = l; i <= r; i++) {
    //             idx[i] = cp[i - l]; 
    //         }
    //     };

    //     merge(0, n - 1);
    //     return ans;
    // }

}

/* ========================================================= 
   Problem 316: Remove Duplicate Letters
   ========================================================= */

namespace p316 {

    string removeDuplicateLetters(string s) {
        int n = s.size();
        int last[26]{};
        for (int i = 0; i < n; i++) {
            last[s[i] - 'a'] = i;
        }

        string stk;
        int visited[26]{};
        for (int i = 0; i < n; i++) {
            char ch = s[i];
            int c = ch - 'a';
            if (visited[c]) {
                continue;
            }
            visited[c] = 1;

            while (stk.size() && stk.back() > ch) {
                if (last[stk.back() - 'a'] > i) {
                    visited[stk.back() - 'a'] = 0;
                    stk.pop_back();
                } else {
                    break;
                }
            }
            stk.push_back(ch);
        }

        return stk;
    }

}

// /* ========================================================= 
//    Problem 317: Shortest Distance from All Buildings
//    ========================================================= */

// namespace p317 {

//     int shortestDistance(vector<vector<int>>& grid) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 318: Maximum Product of Word Lengths
   ========================================================= */

namespace p318 {

    int maxProduct(vector<string>& words) {
        int n = words.size();
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            string word = words[i];
            int x = 0;
            for (char ch : word) {
                int c = ch - 'a';
                x |= 1 << c;
            }
            a[i] = x;
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if ((a[i] & a[j]) == 0) {
                    ans = max(ans, int(words[i].size() * words[j].size()));
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 319: Bulb Switcher
   ========================================================= */

namespace p319 {

    int bulbSwitch(int n) {
        return sqrt(n);
    }

}

// /* ========================================================= 
//    Problem 320: Generalized Abbreviation
//    ========================================================= */

// namespace p320 {

//     vector<string> generateAbbreviations(string word) {
//         // implementation
//     }

// }
