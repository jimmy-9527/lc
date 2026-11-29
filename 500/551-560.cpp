#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 551–560  
   ========================================================= */

/* 551. Student Attendance Record I
   552. Student Attendance Record II
   553. Optimal Division
   554. Brick Wall
   555. Split Concatenated Strings
   556. Next Greater Element III
   557. Reverse Words in a String III
   558. Quad Tree Intersection
   559. Maximum Depth of N-ary Tree
   560. Subarray Sum Equals K */

/* ========================================================= 
   Problem 551: Student Attendance Record I
   ========================================================= */

namespace p551 {

    bool checkRecord(string s) {
        int n = s.size();
        int cnt_a = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == 'A') {
                cnt_a++;
            } else if (s[i] == 'L') {
                if (i >= 2 && s[i - 1] == 'L' && s[i - 2] == 'L') {
                    return false;
                }
            }
        }
        return cnt_a < 2;
    }

}

/* ========================================================= 
   Problem 552: Student Attendance Record II
   ========================================================= */

namespace p552 {

    int checkRecord(int n) {
        int MOD = 1e9 + 7;
        vector<vector<vector<int>>> f(n + 1, vector<vector<int>>(2, vector<int>(3)));
        f[0][0][0] = 1;
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= 1; j++) {
                for (int k = 0; k <= 2; k++) {
                    if (!j) {
                        f[i][1][0] += f[i - 1][0][k];
                        f[i][1][0] %= MOD;
                    }
                    f[i][j][0] += f[i - 1][j][k];
                    f[i][j][0] %= MOD;

                    if (k != 2) {
                        f[i][j][k + 1] += f[i - 1][j][k];
                        f[i][j][k + 1] %= MOD;
                    }
                }
            }
        }
        int ans = 0;
        for (int j = 0; j <= 1; j++) {
            for (int k = 0; k <= 2; k++) {
                ans += f[n][j][k];
                ans %= MOD;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 553: Optimal Division
   ========================================================= */

namespace p553 {

    string optimalDivision(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return to_string(nums[0]);
        }
        if (n == 2) {
            return to_string(nums[0]) + "/" + to_string(nums[1]);
        }
        string res = to_string(nums[0]) + "/(" + to_string(nums[1]);
        for (int i = 2; i < n; i++) {
            res += "/";
            res += to_string(nums[i]);
        }

        res += ")";
        return res;
    }

}

/* ========================================================= 
   Problem 554: Brick Wall
   ========================================================= */

namespace p554 {

    int leastBricks(vector<vector<int>>& mat) {
        int m = mat.size();
        unordered_map<long, int> mp;
        for (int i = 0; i < m; i++) {
            vector<int>& a = mat[i];
            long s = 0;

            for (int j = 0; j < a.size() - 1; j++) {
                int x = a[j];
                s += x;
                mp[s]++;
            }
        }
        int max_v = 0;
        for (auto [_, cnt] : mp) {
            max_v = max(max_v, cnt);
        }
        return m - max_v;
    }

}

// /* ========================================================= 
//    Problem 555: Split Concatenated Strings
//    ========================================================= */

// namespace p555 {

//     string splitLoopedString(vector<string>& strs) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 556: Next Greater Element III
   ========================================================= */

namespace p556 {

    int nextGreaterElement(int x) {
        string str = to_string(x);
        int n = str.size();
        int j = n - 1;
        while (j >= 1 && str[j - 1] >= str[j]) {
            j--;
        }
        reverse(str.begin() + j, str.end());
        if (!j) {
            return -1;
        }

        char ch1 = str[j - 1];
        int i = upper_bound(str.begin() + j, str.end(), ch1) - str.begin();
        swap(str[j - 1], str[i]);

        long ans = stoll(str);
        if (ans > INT_MAX) {
            return -1;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 557: Reverse Words in a String III
   ========================================================= */

namespace p557 {

    string reverseWords(string s) {
        int n = s.size();
        int i = 0;
        while (i < n) {
            while (i < n && s[i] == ' ') {
                i++;
            }
            int left = i;
            while (i < n && s[i] != ' ') {
                i++;
            }
            reverse(s.begin() + left, s.begin() + i);
        }
        return s;
    }

}

/* ========================================================= 
   Problem 558: Quad Tree Intersection
   ========================================================= */

namespace p558 {

    Node* intersect(Node* t1, Node* t2) {
        if (t1->isLeaf) {
            return t1->val ? new Node(true, true) : t2;
        }
        if (t2->isLeaf) {
            return t2->val ? new Node(true, true) : t1;
        }

        Node* root = new Node(false, false);

        root->topLeft = intersect(t1->topLeft, t2->topLeft);
        root->topRight = intersect(t1->topRight, t2->topRight);
        root->bottomLeft = intersect(t1->bottomLeft, t2->bottomLeft);
        root->bottomRight = intersect(t1->bottomRight, t2->bottomRight);

        Node* a = root->topLeft;
        Node* b = root->topRight;
        Node* c = root->bottomLeft;
        Node* d = root->bottomRight;

        if (a->isLeaf && b->isLeaf && c->isLeaf && d->isLeaf &&
            a->val == b->val && b->val == c->val && c->val == d->val) {
            return new Node(a->val, true);
        }

        return root;
    }

}

/* ========================================================= 
   Problem 559: Maximum Depth of N-ary Tree
   ========================================================= */

namespace p559 {

    int maxDepth(Node* root) {
        if (!root) {
            return 0;
        }
        int ans = 0;
        for (Node* v : root->children) {
            ans = max(ans, maxDepth(v));
        }
        return ans + 1;
    }

}

/* ========================================================= 
   Problem 560: Subarray Sum Equals K
   ========================================================= */

namespace p560 {

    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> mp{{0, 1}};
        int ans = 0;
        int s = 0;
        for (int x : nums) {
            s += x;
            if (mp.contains(s - k)) {
                ans += mp[s - k];
            }
            mp[s]++;
        }
        return ans;
    }

}
