#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 061–070
   ========================================================= */

/* 61. Rotate List
   62. Unique Paths II
   63. Unique Paths II
   64. Minimum Path Sum
   65. Valid Number
   66. Plus One
   67. Add Binary
   68. Text Justification
   69. Sqrt(x)
   70. Climbing Stairs */

/* =========================================================
   Problem 61: Rotate List
   ========================================================= */
namespace p61 {

    ListNode* rotateRight(ListNode* head, int k) {
        ListNode* p = head;
        int n = 0;
        while (p) {
            n++;
            p = p->next;
        }
        if (n == 0) {
            return head;
        }
        k %= n;
        if (k == 0) {
            return head;
        }
        ListNode dummy = ListNode(-1, head);
        ListNode* cur = &dummy;
        ListNode* right = &dummy;
        while (k--) {
            right = right->next;
        }

        while (right->next) {
            cur = cur->next;
            right = right->next;
        }

        head = cur->next;
        right->next = dummy.next;
        cur->next = nullptr;

        return head;
    }

}

/* =========================================================
   Problem 62: Unique Paths II
   ========================================================= */
namespace p62 {

    int uniquePaths(int m, int n) {
        vector<vector<int>> f(m + 1, vector<int>(n + 1));
        f[0][1] = 1;
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                f[i][j] = f[i][j - 1] + f[i - 1][j];
            }
        }
        return f[m][n];
    }

}

/* =========================================================
   Problem 63: Unique Paths II
   ========================================================= */
namespace p63 {

    int uniquePathsWithObstacles(vector<vector<int>>& blocks) {
        int m = blocks.size();
        int n = blocks[0].size();
        vector<vector<int>> f(m + 1, vector<int>(n + 1));
        f[0][1] = 1;
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (blocks[i - 1][j - 1]) {
                    f[i][j] = 0;
                } else {
                    f[i][j] = f[i - 1][j] + f[i][j - 1];
                }
            }
        }
        return f[m][n];
    }

}

/* =========================================================
   Problem 64: Minimum Path Sum
   ========================================================= */
namespace p64 {

    int minPathSum(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<vector<int>> f(m + 1, vector<int>(n + 1, INT_MAX));
        f[0][1] = 0;
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                f[i][j] = min(f[i - 1][j], f[i][j - 1]) + mat[i - 1][j - 1];
            }
        }
        return f[m][n];
    }

}

/* =========================================================
   Problem 65: Valid Number
   ========================================================= */
namespace p65 {

    // ±123.456e/E±789
    bool isNumber(string s) {
        int n = s.size();
        int i = 0;
        while (i < n && s[i] == ' ') {
            i++;
        }
        if (i < n && s[i] == '+' || s[i] == '-') {
            i++;
        }
        bool is_valid = false;
        while (i < n && isdigit(s[i])) {
            is_valid = true;
            i++;
        }
        if (i < n && s[i] == '.') {
            i++;
            while (i < n && isdigit(s[i])) {
                is_valid = true;
                i++;
            }
        }

        if (!is_valid) {
            return false;
        }
    
        if (i < n && s[i] == 'e' || s[i] == 'E') {
            is_valid = false;
            i++;

            if (i < n && s[i] == '+' || s[i] == '-') {
                i++;
            }
            while (i < n && isdigit(s[i])) {
                is_valid = true;
                i++;
            }

            if (!is_valid) {
                return false;
            }
        }
        
        while (i < n && s[i] == ' ') {
            i++;
        }
        return i == n;
    }

}

/* =========================================================
   Problem 66: Plus One
   ========================================================= */
namespace p66 {

    vector<int> plusOne(vector<int>& a) {
        int n = a.size();
        for (int i = n - 1; i >= 0; i--) {
            if (a[i] < 9) {
                a[i]++;
                return a;
            } else {
                a[i] = 0;
            }
        }
        a.insert(a.begin(), 1);
        return a;
    }

}

/* =========================================================
   Problem 67: Add Binary
   ========================================================= */
namespace p67 {

    string addBinary(string a, string b) {
        int i = a.size() - 1, j = b.size() - 1;
        string ans;
        int t = 0;

        while (i >= 0 || j >= 0 || t) {
            if (i >= 0) {
                t += a[i] - '0';
                i--;
            }
            if (j >= 0) {
                t += b[j] - '0';
                j--;
            }
            ans.push_back('0' + t % 2);
            t /= 2;
        }
        ranges::reverse(ans);
        return ans;
    }

}

/* =========================================================
   Problem 68: Text Justification
   ========================================================= */
namespace p68 {

    vector<string> fullJustify(vector<string>& words, int max_len) {
        vector<string> ans;
        int n = words.size();
        int i = 0;
        while (i < n) {
            string word = words[i];
            int left = i;
            int len = word.size();
            i++;
            while (i < n && len + 1 + words[i].size() <= max_len) {
                len += 1 + words[i].size();
                i++;
            }

            string line = word;
            int cnt = i - left;
            if (cnt == 1 || i == n) {
                for (int j = left + 1; j < i; j++) {
                    line += " " + words[j];
                }
                line += string(max_len - line.size(), ' ');
            } else {
                int gaps = cnt - 1;
                gaps = max_len - (len - gaps);
                int avg = gaps / (cnt - 1);
                int r = gaps % (cnt - 1);
                for (int j = 0; j < r; j++) {
                    line += string(avg + 1, ' ');
                    line += words[left + 1 + j];
                }
                for (int j = r; j < cnt - 1; j++) {
                    line += string(avg, ' ');
                    line += words[left + 1 + j];
                }
            }
            ans.push_back(line);
        }
        return ans;
    }

}

/* =========================================================
   Problem 69: Sqrt(x)
   ========================================================= */
namespace p69 {

    int mySqrt(int x) {
        int l = 0, r = x;
        while (l < r) {
            int mid = l + (r - l + 1LL) / 2;
            if (mid <= x / mid) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l; 
    }

}

/* =========================================================
   Problem 70: Climbing Stairs
   ========================================================= */
namespace p70 {

    int climbStairs(int n) {
        int f0 = 1;
        int f1 = 1;
        while (--n) {
            int x = f0 + f1;
            f0 = f1;
            f1 = x;
        }
        return f1;
    }

}
