#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 091–100
   ========================================================= */

/* 91. Decode Ways
   92. Reverse Linked List II
   93. Restore IP Addresses
   94. Binary Tree Inorder Traversal
   95. Unique Binary Search Trees II
   96. Unique Binary Search Trees
   97. Interleaving String
   98. Validate Binary Search Tree
   99. Recovery Binary Search Tree
   100. Same Tree */

/* =========================================================
   Problem 91: Decode Ways
   ========================================================= */

namespace p91 {

    int numDecodings(string s) {
        int n = s.size();
        vector<int> f(n + 1);
        f[0] = 1;
        for (int i = 1; i <= n; i++) {
            if (s[i - 1] != '0') {
                f[i] = f[i - 1];
            }
            if (i > 1) {
                int num = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
                if (num >= 10 && num <= 26) {
                    f[i] += f[i - 2];
                }
            }
        }
        return f[n];
    }

}

/* =========================================================
   Problem 92: Reverse Linked List II
   ========================================================= */

namespace p92 {

    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode dummy(-1, head);
        ListNode* pre_left = &dummy;
        for (int i = 0; i < left - 1; i++) {
            pre_left = pre_left->next;
        }
        ListNode* cur = pre_left->next;
        ListNode* pre = nullptr;
        for (int i = left; i <= right; i++) {
            ListNode* nxt = cur->next;
            cur->next = pre;
            pre = cur;
            cur = nxt;
        }
        pre_left->next->next = cur;
        pre_left->next = pre;

        return dummy.next;
    }

}

/* =========================================================
   Problem 93: Restore IP Addresses
   ========================================================= */

namespace p93 {

    vector<string> restoreIpAddresses(string s) {
        int n = s.size();
        vector<string> ans;
        vector<string> path;
        function<void(int)> dfs = [&](int u) {
            if (path.size() == 4) {
                if (u == n) {
                    string ip;
                    for (int i = 0; i < 4; i++) {
                        ip += path[i];
                        if (i < 3) {
                            ip += ".";
                        }
                    }
                    ans.push_back(ip);
                }    
                return;
            }
            
            int x = 0;
            int len = path.size();
            for (int i = u; i < n; i++) {
                x = x * 10 + (s[i] - '0');
                if (x > 255) {
                    break;
                }

                path.push_back(to_string(x));
                dfs(i + 1);
                path.pop_back();

                if (s[u] == '0') {
                    break;
                }
            }

        };
        dfs(0);
        return ans;
    }

}

/* =========================================================
   Problem 94: Binary Tree Inorder Traversal
   ========================================================= */

namespace p94 {

    // vector<int> inorderTraversal(TreeNode* root) {
    //     vector<int> res;
    //     stack<TreeNode*> stk;
    //     TreeNode* cur = root;

    //     while (cur || !stk.empty()) {
    //         while (cur) {
    //             stk.push(cur);
    //             cur = cur->left;
    //         }

    //         cur = stk.top();
    //         stk.pop();

    //         res.push_back(cur->val);
    //         cur = cur->right;
    //     }

    //     return res;
    // }

    vector<int> inorderTraversal_v2(TreeNode* root) {
        vector<int> ans;
        stack<TreeNode*> stk;
        while (root) {
            stk.push(root);
            root = root->left;
        }
        while (stk.size()) {
            TreeNode* cur = stk.top();
            ans.push_back(cur->val);
            stk.pop();

            cur = cur->right;
            while (cur) {
                stk.push(cur);
                cur = cur->left;
            }
        }
        return ans;
    }

}

/* =========================================================
   Problem 95: Unique Binary Search Trees II
   ========================================================= */

namespace p95 {

    vector<TreeNode*> generateTrees(int n) {
        if (n == 0) return { nullptr };

        function<vector<TreeNode*>(int, int)> dfs = [&](int left, int right) -> vector<TreeNode*> {
            if (left > right) return { nullptr };

            vector<TreeNode*> ans;
            for (int i = left; i <= right; i++) {
                vector<TreeNode*> left_ans = dfs(left, i - 1);
                vector<TreeNode*> right_ans = dfs(i + 1, right);

                for (TreeNode* l : left_ans) {
                    for (TreeNode* r : right_ans) {
                        TreeNode* root = new TreeNode(i, l, r);
                        ans.push_back(root);
                    }
                }
            }
            return ans;
        };

        return dfs(1, n);
    }

}

/* =========================================================
   Problem 96: Unique Binary Search Trees
   ========================================================= */

namespace p96 {

    int numTrees(int n) {
        vector<int> f(n + 1);
        f[0] = f[1] = 1;
        for (int i = 2; i <= n; i++) {
            for (int left = 0; left <= i - 1; left++) {
                int right = i - left - 1;
                f[i] += f[left] * f[right];
            }
        }
        return f[n];
    }

}

/* =========================================================
   Problem 97: Interleaving String
   ========================================================= */

namespace p97 {

    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.size();
        int n = s2.size();
        if (s3.size() != m + n) {
            return false;
        }

        vector<vector<int>> f(m + 1, vector<int>(n + 1));
        f[0][0] = 1;

        for (int j = 1; j <= n; j++) {
            f[0][j] = f[0][j - 1] && s2[j - 1] == s3[j - 1];
        }

        for (int i = 1; i <= m; i++) {
            f[i][0] = f[i - 1][0] && s1[i - 1] == s3[i - 1];
            for (int j = 1; j <= n; j++) {
                f[i][j] = (f[i - 1][j] && s1[i - 1] == s3[i - 1 + j]) ||
                        (f[i][j - 1] && s2[j - 1] == s3[j - 1 + i]);
            }
        }

        return f[m][n];
    }

}

/* =========================================================
   Problem 98: Validate Binary Search Tree
   ========================================================= */

namespace p98 {

    bool isValidBST(TreeNode* root) {
        function<bool(TreeNode*, long long, long long)> dfs = 
            [&](TreeNode* root, long long min_v, long long max_v) {
                if (!root) return true;

                int x = root->val;
                if (min_v >= x || x >= max_v) return false;

                return dfs(root->left, min_v, x) && dfs(root->right, x, max_v);
            };

        return dfs(root, LLONG_MIN, LLONG_MAX);
    }

    bool isValidBST_v2(TreeNode* root) {
        function<pair<long long, long long>(TreeNode*)> dfs = 
            [&](TreeNode* root) -> pair<long long, long long> {
                if (!root) return {LLONG_MAX, LLONG_MIN};

                auto [l_min, l_max] = dfs(root->left);
                auto [r_min, r_max] = dfs(root->right);

                long long x = root->val;
                if (l_max >= x || x >= r_min) return {LLONG_MIN, LLONG_MAX};

                return {min(l_min, x), max(x, r_max)};
            };

        return dfs(root).first != LLONG_MIN;
    }

    bool isValidBST_v3(TreeNode* root) {
        TreeNode* pre = nullptr;

        function<bool(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) return true;

            if (!dfs(root->left)) return false;

            if (pre && pre->val >= root->val) return false;
            pre = root;

            return dfs(root->right);
        };

        return dfs(root);
    }

}

/* =========================================================
   Problem 99: Recovery Binary Search Tree
   ========================================================= */

namespace p99 {

    void recoverTree(TreeNode* root) {
        TreeNode* pre = nullptr;
        TreeNode* p1 = nullptr;
        TreeNode* p2 = nullptr;

        function<void(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) return;

            dfs(root->left);

            if (pre && pre->val > root->val) {
                if (!p1) p1 = pre;
                p2 = root;
            }

            pre = root;

            dfs(root->right);
        };

        dfs(root);
        swap(p1->val, p2->val);
    }

}

/* =========================================================
   Problem 100: Same Tree
   ========================================================= */

namespace p100 {

    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;

        return p->val == q->val &&
            isSameTree(p->left, q->left) &&
            isSameTree(p->right, q->right);
    }

}
