#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 081–090
   ========================================================= */

/* 81. Search in Rotated Sorted Array II
   82. Remove Duplicates from Sorted List
   83. Remove Duplicates from Sorted List II
   84. Largest Rectangle in Histogram
   85. Maximal Rectangle
   86. Partition List
   87. Scramble String
   88. Merge Sorted Array
   89. Gray Code
   90. Subsets II */

/* =========================================================
   Problem 81: Search in Rotated Sorted Array II
   ========================================================= */

namespace p81 {

    bool search(vector<int>& nums, int target) {
        int n = nums.size();
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r + 1) / 2;
            if (nums[mid] == target) {
                return true;
            }
            if (nums[mid] < nums[r]) {
                if (nums[mid] < target && target <= nums[r]) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            } else if (nums[mid] > nums[r]) {
                if (nums[l] <= target && target < nums[mid]) {
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            } else {
                r--;
            }
        }
        return nums[l] == target;
    }

}

/* =========================================================
   Problem 82: Remove Duplicates from Sorted List
   ========================================================= */

namespace p82 {

    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(-1, head);
        ListNode* cur = &dummy;
        ListNode* p = head;
        while (p) {
            int x = p->val;
            if (p->next && p->next->val == x) {
                while (p->next && p->next->val == x) {
                    p = p->next;
                }
            } else {
                cur->next = p;
                cur = cur->next;
            }
            p = p->next;
        }
        cur->next = nullptr;
        return dummy.next;
    }

    // ListNode* deleteDuplicates(ListNode* head) {
    //     ListNode dummy(0, head);
    //     ListNode* cur = &dummy;
    //     while (cur->next && cur->next->next) {
    //         int x = cur->next->val;
    //         if (cur->next->next->val == x) {
    //             while (cur->next && cur->next->val == x) {
    //                 cur->next = cur->next->next;
    //             }
    //         } else {
    //             cur = cur->next;
    //         }
    //     }
    //     return dummy.next;
    // }

}

/* =========================================================
   Problem 83: Remove Duplicates from Sorted List II
   ========================================================= */

namespace p83 {

    ListNode* deleteDuplicates(ListNode* head) {
        if (!head) {
            return head;
        }
 
        ListNode* cur = head;
        ListNode* p = head;
        int last = cur->val;
        p = p->next;
        while (p) {
            if (p->val != last) {
                cur->next = p;
                cur = cur->next;
                last = cur->val;
            }
            p = p->next;
        }
        cur->next= nullptr;
        return head;
    }

    // ListNode* deleteDuplicates(ListNode* head) {
    //     if (!head) {
    //         return head;
    //     }
    //     ListNode* cur = head;
    //     while (cur->next) {
    //         if (cur->next->val == cur->val) {
    //             cur->next = cur->next->next;
    //         } else {
    //             cur = cur->next;
    //         }
    //     }
    //     return head;
    // }

}

/* =========================================================
   Problem 84: Largest Rectangle in Histogram
   ========================================================= */

namespace p84 {

    int largestRectangleArea(vector<int>& a) {
        int n = a.size();
        vector<int> left(n, -1);
        vector<int> right(n, n);
        stack<int> stk;
        for (int i = 0; i < n; i++) {
            int x = a[i];
            while (stk.size() && a[stk.top()] >= x) {  // > is ok too
                right[stk.top()] = i;
                stk.pop();
            }
            if (stk.size()) {
                left[i] = stk.top();
            }
            stk.push(i);
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = max(ans, (right[i] - left[i] - 1) * a[i]);
        }
        return ans;
    }

}

/* =========================================================
   Problem 85: Maximal Rectangle
   ========================================================= */

namespace p85 {

    int maximalRectangle(vector<vector<char>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<int> a(n);
        int ans = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == '0') {
                    a[j] = 0;
                } else {
                    a[j]++;
                }
            }
            ans = max(ans, largestRectangleArea(a));
        }
        return ans;
    }

}

/* =========================================================
   Problem 86: Partition List
   ========================================================= */

namespace p86 {

    ListNode* partition(ListNode* head, int x) {
        ListNode left_dummy;
        ListNode right_dummy;
        ListNode* left_cur = &left_dummy;
        ListNode* right_cur = &right_dummy;

        ListNode* p = head;
        while (p) {
            if (p->val < x) {
                left_cur->next = p;
                left_cur = left_cur->next;
            } else {
                right_cur->next = p;
                right_cur = right_cur->next;
            }
            p = p->next;
        }
        left_cur->next = right_dummy.next;
        right_cur->next = nullptr;
        return left_dummy.next;
    }

}

/* =========================================================
   Problem 87: Scramble String
   ========================================================= */

namespace p87 {

    bool isScramble(string s1, string s2) {
        if (s1.size() != s2.size()) {
            return false;
        }
        int n = s1.size();
        vector f(n, vector(n, vector(n + 1, -1)));
        function<int(int, int, int)> dfs = [&](int i, int j, int len) {
            int& x = f[i][j][len];
            if (x != -1) {
                return x;
            }
            if (len == 1) {
                return x = s1[i] == s2[j];
            }

            if (s1.substr(i, len) == s2.substr(j, len)) {
                return x = true;
            }

            for (int len1 = 1; len1 < len; len1++) {
                int len2 = len - len1;
                if (dfs(i, j, len1) && dfs(i + len1, j + len1, len2) ||
                    dfs(i, j + len1, len2) && dfs(i + len2, j, len1)) {
                    return x = true;
                }
            }
            return x = false;
        };

        return dfs(0, 0, n);
    }

    // bool isScramble_dp(string s1, string s2) {
    //     int n = s1.size();
    //     if (n != s2.size()) return false;

    //     vector<vector<vector<bool>>> dp(n, vector<vector<bool>>(n, vector<bool>(n + 1, false)));

    //     for (int i = 0; i < n; i++) {
    //         for (int j = 0; j < n; j++) {
    //             dp[i][j][1] = (s1[i] == s2[j]);
    //         }
    //     }

    //     for (int len = 2; len <= n; len++) {
    //         for (int i = 0; i + len <= n; i++) {
    //             for (int j = 0; j + len <= n; j++) {
    //                 for (int k = 1; k < len; k++) {
    //                     if ((dp[i][j][k] && dp[i + k][j + k][len - k]) ||
    //                         (dp[i][j + len - k][k] && dp[i + k][j][len - k])) {
    //                         dp[i][j][len] = true;
    //                         break;
    //                     }
    //                 }
    //             }
    //         }
    //     }

    //     return dp[0][0][n];
    // }

}

/* =========================================================
   Problem 88: Merge Sorted Array
   ========================================================= */

namespace p88 {

    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int i = m - 1, j = n - 1;
        int k = m + n - 1;
        while (j >= 0) {
            if (i >= 0 && nums1[i] > nums2[j]) {
                nums1[k--] = nums1[i--];
            } else {
                nums1[k--] = nums2[j--];
            }
        }
    }

}

/* =========================================================
   Problem 89: Gray Code
   ========================================================= */

namespace p89 {

    vector<int> grayCode(int n) {
        vector<int> ans = {0};

        for (int i = 1; i <= n; i++) {
            int bit = 1 << (i - 1);
            int m = ans.size();

            for (int j = m - 1; j >= 0; j--) {
                ans.push_back(ans[j] | bit);
            }
        }

        return ans;
    }

}

/* =========================================================
   Problem 90: Subsets II
   ========================================================= */

namespace p90 {

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        ranges::sort(nums);
        int n = nums.size();
        vector<vector<int>> ans;
        vector<int> path;
        function<void(int)> dfs = [&](int u) {
            ans.push_back(path);
            for (int i = u; i < n; i++) {
                if (i > u && nums[i] == nums[i - 1]) {
                    continue;
                }
                path.push_back(nums[i]);
                dfs(i + 1);
                path.pop_back();
            }
        };

        dfs(0);
        return ans;
    }

}
