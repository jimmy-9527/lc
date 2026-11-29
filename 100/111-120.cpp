#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 111–120
   ========================================================= */

/* 111. Minimum Depth of Binary Tree
   112. Path Sum
   113. Path Sum II
   114. Flatten Binary Tree to Linked List
   115. Distinct Subsequences
   116. Populating Next Right Pointers in Each Node
   117. Populating Next Right Pointers in Each Node II
   118. Pascal's Triangle
   119. Pascal's Triangle II
   120. Triangle */

/* =========================================================
   Problem 111: Minimum Depth of Binary Tree
   ========================================================= */

namespace p111 {

    int minDepth(TreeNode* root) {
        if (!root) {
            return 0;
        }
        int l_d = minDepth(root->left);
        int r_d = minDepth(root->right);
        if (l_d == 0 && r_d == 0) {
            return 1;
        } else if (l_d == 0) {
            return r_d + 1;
        } else if (r_d == 0) {
            return l_d + 1;
        } else {
            return min(l_d, r_d) + 1;
        }
    }

}

/* =========================================================
   Problem 112: Path Sum
   ========================================================= */

namespace p112 {

    bool hasPathSum(TreeNode* root, int target) {
        if (!root) {
            return false;
        }
        int x = root->val;
        if (!root->left && !root->right) {
            return target == x;
        }        

        return hasPathSum(root->left, target - x) || hasPathSum(root->right, target - x);
    }

}

/* =========================================================
   Problem 113: Path Sum II
   ========================================================= */

namespace p113 {

    vector<vector<int>> pathSum(TreeNode* root, int target) {
        vector<vector<int>> ans;
        vector<int> path;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int target) {
            if (!root) {
                return;
            }
            int x = root->val;
            path.push_back(x);
            if (!root->left && !root->right && target == x) {
                ans.push_back(path);
            } else {
                dfs(root->left, target - x);
                dfs(root->right, target - x);
            }
            path.pop_back();
        };

        dfs(root, target);
        return ans;
    }

}

/* =========================================================
   Problem 114: Flatten Binary Tree to Linked List
   ========================================================= */

namespace p114 {

    void flatten(TreeNode* root) {
        function<pair<TreeNode*, TreeNode*>(TreeNode*)> dfs =
            [&](TreeNode* root) -> pair<TreeNode*, TreeNode*> {
                if (!root) return {nullptr, nullptr};

                auto [l_h, l_t] = dfs(root->left);
                auto [r_h, r_t] = dfs(root->right);

                root->left = nullptr;
                root->right = l_h ? l_h : r_h;

                if (l_t) {
                    l_t->right = r_h;
                }

                return {root, r_t ? r_t : (l_t ? l_t : root)};
            };

        dfs(root);
    }

    // void flatten(TreeNode* root) {
    //     TreeNode* cur = root;
    //     while (cur) {
    //         if (cur->left) {
    //             TreeNode* next = cur->left;
    //             TreeNode* pred = next;
    //             while (pred->right) {
    //                 pred = pred->right;
    //             }
    //             pred->right = cur->right;

    //             cur->left = nullptr;
    //             cur->right = next;
    //         }
    //         cur = cur->right;
    //     }
    // }

}

/* =========================================================
   Problem 115: Distinct Subsequences
   ========================================================= */

namespace p115 {

    // subsequence of s is t
    int numDistinct(string str, string t) {
        int m = str.size();
        int n = t.size();
        using ULL = unsigned long long;
        vector<vector<ULL>> f(m + 1, vector<ULL>(n + 1));
        for (int i = 0; i <= m; i++) {
            f[i][0] = 1;
        }
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                f[i][j] = f[i - 1][j];
                if (str[i - 1] == t[j - 1]) {
                    f[i][j] += f[i - 1][j - 1];
                }
            }
        }
        return f[m][n];
    }

}

/* =========================================================
   Problem 116: Populating Next Right Pointers in Each Node
   ========================================================= */

namespace p116 {

    Node* connect(Node* root) {
        if (!root) {
            return nullptr;
        }
        queue<Node*> q;
        q.push(root);
        while (q.size()) {
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                Node* t = q.front();
                q.pop();

                if (i != sz - 1) {
                    t->next = q.front();
                }
                if (t->left) {
                    q.push(t->left);
                }
                if (t->right) {
                    q.push(t->right);
                }
            }
        }
        return root;
    }

    // Node* connect(Node* root) {
    //     if (!root) {
    //         return nullptr;
    //     }
    //     Node* p = root;
    //     while (p->left) {
    //         Node* cur = p;  // per level
    //         while (cur) {
    //             cur->left->next = cur->right;
    //             if (cur->next) {
    //                 cur->right->next = cur->next->left;
    //             }
    //             cur = cur->next;
    //         }
    //         p = p->left;
    //     }
    //     return root;
    // }

}

/* =========================================================
   Problem 117: Populating Next Right Pointers in Each Node II
   ========================================================= */

namespace p117 {

    // Node* connect(Node* root) {
    //     Node* cur = root;
    //     while (cur) {
    //         Node* dummy = new Node();
    //         Node* nxt = dummy;
    //         while (cur) {
    //             if (cur->left) {
    //                 nxt->next = cur->left;
    //                 nxt = nxt->next;
    //             }
    //             if (cur->right) {
    //                 nxt->next = cur->right;
    //                 nxt = nxt->next;
    //             }
    //             cur = cur->next;
    //         }
    //         cur = dummy->next;
    //     }
    //     return root;
    // }

}

/* =========================================================
   Problem 118: Pascal's Triangle
   ========================================================= */

namespace p118 {

    vector<vector<int>> generate(int r) {
        vector<vector<int>> ans;
        vector<int> a{1};
        ans.push_back(a);

        for (int i = 2; i <= r; i++) {
            vector<int>& a = ans.back();
            vector<int> b(i, 1);

            for (int j = 1; j < i - 1; j++) {
                b[j] = a[j - 1] + a[j];
            }

            ans.push_back(b);
        }

        return ans;
    }

}

/* =========================================================
   Problem 119: Pascal's Triangle II
   ========================================================= */

namespace p119 {

    // rth line, 0-based
    vector<int> getRow(int r) {
        vector<int> a{1};

        for (int i = 1; i <= r; i++) {
            a.push_back(1);

            for (int j = i - 1; j > 0; j--) {
                a[j] += a[j - 1];
            }
        }

        return a;
    }

}

/* =========================================================
   Problem 120: Triangle
   ========================================================= */

namespace p120 {

    int minimumTotal(vector<vector<int>>& mat) {
        int n = mat.size();
        vector<int> f(n);
        f[0] = mat[0][0];
        for (int i = 1; i < n; i++) {
            f[i] = f[i - 1] + mat[i][i];
            for (int j = i - 1; j > 0; j--) {
                f[j] = min(f[j], f[j - 1]) + mat[i][j];
            }
            f[0] += mat[i][0];
        }
        return ranges::min(f);
    }

}
