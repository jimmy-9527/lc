#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 001–010  
   ========================================================= */

/* 1. Two Sum
   2. Add Two Numbers
   3. Longest Substring Without Repeating Characters
   4. Median of Two Sorted Arrays
   5. Longest Palindromic Substring
   6. Zigzag Conversion
   7. Reverse Integer
   8. String to Integer (atoi)
   9. Palindrome Number
   10. Regular Expression Matching */

/* ========================================================= 
   Problem 1: Two Sum
   ========================================================= */

namespace p1 {

    vector<int> twoSum(vector<int>& nums, int target) {
        int n = nums.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            int y = target - x;
            if (mp.contains(y)) {
                return {mp[y], i};
            }

            mp[x] = i;
        }
        return {-1, -1};
    }
}

/* ========================================================= 
   Problem 2: Add Two Numbers
   ========================================================= */

namespace p2 {

    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy = ListNode(-1, nullptr);
        ListNode *cur = &dummy;
        int t = 0;
        while (l1 || l2 || t) {
            if (l1) {
                t += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                t += l2->val;
                l2 = l2->next;
            }
            cur->next = new ListNode(t % 10, nullptr);
            t = t / 10;
            cur = cur->next;
        }
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 3: Longest Substring Without Repeating Characters
   ========================================================= */

namespace p3 {

    int lengthOfLongestSubstring(string s) {
        unordered_map<int, int> mp;
        int n = s.size();
        int res = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            mp[s[j]]++;

            while (mp[s[j]] > 1) {
                mp[s[i]]--;
                i++;
            }
            res = max(res, j - i + 1);
        }
        return res;
    }

}

/* ========================================================= 
   Problem 4: Median of Two Sorted Arrays
   ========================================================= */

namespace p4 {

    double findMedianSortedArrays(vector<int>& a, vector<int>& b) {
        if (a.size() > b.size()) {  // because of j+1 in while loop
            swap(a, b);
        }
        int m = a.size();
        int n = b.size();
        int k = (m + n + 1) / 2;
        int l = -1, r = m - 1;
        while (l < r) {
            int i = (l + r + 1) / 2;
            int j = k - 2 - i;
            int ai = a[i];
            int bj1 = b[j + 1];
            if (ai > bj1) {
                r = i - 1;
            } else {
                l = i;
            }
        }
        int i = l;
        int j = k - 2 - i;
        int ai = i == -1 ? INT_MIN : a[i];
        int ai1 = i + 1 == m ? INT_MAX : a[i + 1];
        int bj = j == -1 ? INT_MIN : b[j];
        int bj1 = j + 1 == n ? INT_MAX : b[j + 1];
        if ((m + n) % 2) {
            return max(ai, bj);
        }
        return (max(ai, bj) + min(ai1, bj1)) / 2.0;
    }

}

/* ========================================================= 
   Problem 5: Longest Palindromic Substring
   ========================================================= */

namespace p5 {

    string longestPalindrome(string s) {
        int n = s.size();
        int ans_left = -1, ans_len = 0;
        function<void(int)> expand = [&](int i) {
            int j = i;
            while (j < n && s[i] == s[j]) {
                j++;
            }
            j--;

            while (i >= 0 && j < n && s[i] == s[j]) {
                i--;
                j++;
            }
            i++;
            j--;
            if (j - i + 1 > ans_len) {
                ans_len = j - i + 1;
                ans_left = i;
            }
        };

        for (int i = 0; i < n; i++) {
            expand(i);
        }
        return s.substr(ans_left, ans_len);
    }

}

/* ========================================================= 
   Problem 6: Zigzag Conversion
   ========================================================= */

namespace p6 {

    string convert(string s, int m) {
        int n = s.size();
        if (m == 1) {
            return s;
        }
        string ans = "";
        int p = m + m - 2;
        for (int i = 0; i < m; i++) {
            for (int j = i; j < n; j += p) {
                ans += s[j];
                if (i > 0 && i < m - 1) {
                    int k = j - i + p - i;
                    if (k < n) {
                        ans += s[k];
                    }
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 7: Reverse Integer
   ========================================================= */

namespace p7 {

    int reverse(int x) {
        long y = 0;
        while (x) {
            y = y * 10 + x % 10;
            x /= 10;
        }
        if (y > INT_MAX || y < INT_MIN) {
            return 0;
        }
        return y;
    }

}

/* ========================================================= 
   Problem 8: String to Integer (atoi)
   ========================================================= */

namespace p8 {

    int myAtoi(string s) {
        int n = s.size();
        int x = 0;
        int sign = 1;
        int i = 0;
        while (i < n && s[i] == ' ') {
            i++;
        }
        if (i < n && (s[i] == '-' || s[i] == '+')) {
            if (s[i] == '-') {
                sign = -1;
            }
            i++;
        }
        while (i < n && isdigit(s[i])) {
            int d = s[i] - '0';
            if (x > INT_MAX / 10 || x * 10 > INT_MAX - d) {
                return sign == -1 ? INT_MIN : INT_MAX;
            }
            x = x * 10 + d;
            i++;
        }
        return sign * x;
    }

}

/* ========================================================= 
   Problem 9: Palindrome Number
   ========================================================= */

namespace p9 {

    bool isPalindrome(int x) {
        if (x < 0 || (x > 0 && x % 10 == 0)) {
            return false;
        }
        int y = 0;
        while (y < x / 10) {
            y = y * 10 + x % 10;
            x /= 10;
        }
        return y == x || y == x / 10;
    }

}

/* ========================================================= 
   Problem 10: Regular Expression Matching
   ========================================================= */

namespace p10 {

    bool isMatch(string s, string p) {
        int m = s.size();
        int n = p.size();
        vector f(m + 1, vector<int>(n, -1));
        function<int(int, int)> dfs = [&](int i, int j) -> int {
            if (j == n) {
                return i == m;
            }

            if (f[i][j] != -1) {
                return f[i][j];
            }

            bool is_matched = (i < m) && (s[i] == p[j] || p[j] == '.');
            if (j + 1 < n && p[j + 1] == '*') {
                if (dfs(i, j + 2)) {
                    return f[i][j] = true;
                }
                return f[i][j] = is_matched && dfs(i + 1, j);
            } else {
                return f[i][j] = is_matched && dfs(i + 1, j + 1);
            }
        };
        return dfs(0, 0);
    }

}
