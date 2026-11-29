#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 321–330  
   ========================================================= */

/* 321. Create Maximum Number
   322. Coin Change
   323. Number of Connected Components in an Undirected Graph
   324. Wiggle Sort II
   325. Maximum Size Subarray Sum Equals k
   326. Power of Three
   327. Count of Range Sum
   328. Odd Even Linked List
   329. Longest Increasing Path in a Matrix
   330. Patching Array */

/* ========================================================= 
   Problem 321: Create Maximum Number
   ========================================================= */

namespace p321 {

    vector<int> maxNumber(vector<int>& a, vector<int>& b, int k) {
        int m = a.size();
        int n = b.size();

        function<vector<int>(vector<int>&, int)> get_max = [&](vector<int>& a, int k) {
            int n = a.size();
            int del = n - k;
            vector<int> stk;
            for (int i = 0; i < n; i++) {
                while (stk.size() && stk.back() < a[i]) {
                    if (del > 0) {
                        del--;
                        stk.pop_back();
                    } else {
                        break;
                    }
                }
                stk.push_back(a[i]);
            }
            stk.resize(k);
            return stk;
        };

        function<vector<int>(vector<int>, vector<int>)> merge = [&](vector<int> a, vector<int> b) {
            vector<int> ans;
            while (a.size() && b.size()) {
                if (a > b) {
                    ans.push_back(a[0]);
                    a.erase(a.begin());
                } else {
                    ans.push_back(b[0]);
                    b.erase(b.begin());
                }
            }
            if (a.size()) {
                ans.insert(ans.end(), a.begin(), a.end()); 
            } else {
                ans.insert(ans.end(), b.begin(), b.end());
            }
            return ans;
        };

        vector<int> ans;
        for (int i = max(0, k - n); i <= min(m, k); i++) {
            int j = k - i;
            vector<int> x = get_max(a, i);
            vector<int> y = get_max(b, j);
            vector<int> cur = merge(x, y);
            ans = max(ans, cur);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 322: Coin Change
   ========================================================= */

namespace p322 {

    int coinChange(vector<int>& coins, int m) {
        vector<int> f(m + 1, INT_MAX / 2);
        f[0] = 0;
        for (int i = 1; i <= m; i++) {
            for (int c : coins) {
                int cnt = i / c;
                for (int k = 1; k <= cnt; k++) {
                    f[i] = min(f[i], f[i - k * c] + k);
                }
            }
        }
        if (f[m] >= INT_MAX / 2) {
            return -1;
        }
        return f[m];
    }

}

// /* ========================================================= 
//    Problem 323: Number of Connected Components in an Undirected Graph
//    ========================================================= */

// namespace p323 {

//     int countComponents(int n, vector<vector<int>>& edges) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 324: Wiggle Sort II
   ========================================================= */

namespace p324 {

    void wiggleSort(vector<int>& nums) {
        int n = nums.size();
        int mid_idx = (n + 1) / 2 - 1;  // n / 2
        nth_element(nums.begin(), nums.begin() + mid_idx, nums.end());
        int x = nums[mid_idx];

        auto idx = [&](int i) {
            return (1 + i * 2) % (n | 1);
        };

        int i = 0, j = 0, k = n - 1;
        while (j <= k) {
            if (nums[idx(j)] > x) {
                swap(nums[idx(i)], nums[idx(j)]);
                i++;
                j++;
            } else if (nums[idx(j)] < x) {
                swap(nums[idx(j)], nums[idx(k)]);
                k--;
            } else {
                j++;
            }
        }
    }

}

// /* ========================================================= 
//    Problem 325: Maximum Size Subarray Sum Equals k
//    ========================================================= */

// namespace p325 {

//     int maxSubArrayLen(vector<int>& nums, int k) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 326: Power of Three
   ========================================================= */

namespace p326 {

    bool isPowerOfThree(int n) {
        if (n <= 0) {
            return false;
        }
        while (n > 1) {
            if (n % 3 == 0) {
                n /= 3;
            } else {
                return false;
            }
        }
        return n == 1;
    }

}

/* ========================================================= 
   Problem 327: Count of Range Sum
   ========================================================= */

namespace p327 {

    int countRangeSum(vector<int>& nums, int L, int R) {
        int n = nums.size();
        int ans = 0;

        function<void(int, int)> merge = [&](int l, int r) {
            if (l >= r) {
                return;
            }
            int mid = (l + r) / 2;
            merge(l, mid);
            merge(mid + 1, r);

            vector<int> cp;
            int j = mid + 1;
            int k1 = j, k2 = j;
            int sum1 = accumulate(nums.begin() + l, nums.begin() + mid + 1, 0);
            int sum2 = sum1;
            for (int i = l; i <= mid; i++) {
                sum1 -= nums[i];
                sum2 -= nums[i];
                while (k1 <= r && sum1 + nums[k1] < L) {
                    sum1 += nums[k1];
                    k1++;
                }
                k2 = max(k2, k1);
                while (k2 <= r && sum2 + nums[k2] <= R) {
                    sum2 += nums[k2];
                    k2++;
                }
                ans += k2 - k1 + 1;
                while (j <= r && nums[j] < nums[i]) {
                    cp.push_back(nums[j]);
                    j++;
                }
                cp.push_back(nums[i]);
            }
            while (j <= r) {
                cp.push_back(nums[j]);
                j++;
            }
            for (int i = l; i <= r; i++) {
                nums[i] = cp[i - l];
            }
        };
        
        merge(0, n - 1);
        return ans;
    }

    // int countRangeSum(vector<int>& nums, int L, int R) {
    //     int n = nums.size();
    //     vector<long> a{0};
    //     vector<long> s(n + 1);
    //     for (int i = 1; i <= n; i++) {
    //         s[i] = s[i - 1] + nums[i - 1];
    //         a.push_back(s[i]);
    //         a.push_back(s[i] - L);
    //         a.push_back(s[i] - R - 1);
    //     }
    //     ranges::sort(a);
    //     a.erase(unique(a.begin(), a.end()), a.end());

    //     int m = a.size();
    //     vector<int> tr(m + 1);

    //     auto add = [&](int idx, int diff) {
    //         for (int i = idx; i <= m; i += (i & -i)) {
    //             tr[i] += diff;
    //         }
    //     };
    //     auto query = [&](int idx) {
    //         int ans = 0;
    //         for (int i = idx; i > 0; i -= (i & -i)) {
    //             ans += tr[i];
    //         }
    //         return ans;
    //     };

    //     auto get = [&](long x) {
    //         return lower_bound(a.begin(), a.end(), x) - a.begin() + 1;
    //     };

    //     int ans = 0;
    //     add(get(0), 1);
    //     for (int i = 1; i <= n; i++) {
    //         long y = s[i];
    //         int idx1 = query(get(y - L));
    //         int idx2 = query(get(y - R - 1));
    //         ans += idx1 - idx2;
    //         add(get(y), 1);
    //     }
        
    //     return ans;
    // }

}

/* ========================================================= 
   Problem 328: Odd Even Linked List
   ========================================================= */

namespace p328 {

    ListNode* oddEvenList(ListNode* head) {
        ListNode dummy1, dummy2;
        ListNode* cur1 = &dummy1;
        ListNode* cur2 = &dummy2;
        int cnt = 0;
        while (head) {
            if (cnt == 0) {
                cur1->next = head;
                cur1 = cur1->next;
            } else {
                cur2->next = head;
                cur2 = cur2->next;
            }
            head = head->next;
            cnt ^= 1;
        }
        cur1->next = dummy2.next;
        cur2->next = nullptr;
        return dummy1.next;
    }

}

/* ========================================================= 
   Problem 329: Longest Increasing Path in a Matrix
   ========================================================= */

namespace p329 {

    int longestIncreasingPath(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int ans = 1;

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        vector<vector<int>> f(m, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int i, int j) {
            int& x = f[i][j];
            if (x != -1) {
                return x;
            }
            x = 1;

            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k];
                int ny = j + dy[k];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                    continue;
                }

                if (mat[nx][ny] <= mat[i][j]) {  // >=, no need for visited
                    continue;
                }

                x = max(x, dfs(nx, ny) + 1);
            }
            ans = max(ans, x);
            return x;
        };

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                dfs(i, j);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 330: Patching Array
   ========================================================= */

namespace p330 {

    int minPatches(vector<int>& nums, int n) {
        int m = nums.size();
        int ans = 0;
        long missing = 1;
        int j = 0;
        while (missing <= n) {
            if (j < m && nums[j] <= missing) {
                missing += nums[j];
                j++;
            } else {
                ans++;
                missing += missing;
            }
        }
        return ans;
    }

}
