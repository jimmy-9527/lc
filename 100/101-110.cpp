#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Problems 101–110
   ========================================================= */

/* 101. Symmetric Tree
   102. Binary Tree Level Order Traversal
   103. Binary Tree Zigzag Level Order Traversal
   104. Maximum Depth of Binary Tree
   105. Construct Binary Tree from Preorder and Inorder Traversal
   106. Construct Binary Tree from Inorder and Postorder Traversal
   107. Binary Tree Level Order Traversal II
   108. Convert Sorted Array to Binary Search Tree
   109. Convert Sorted List to Binary Search Tree
   110. Balanced Binary Tree */

/* =========================================================
   Problem 101: Symmetric Tree
   ========================================================= */

namespace p101 {

    bool isSymmetric(TreeNode* root) {
        if (!root) {
            return true;
        }
        function<bool(TreeNode*, TreeNode*)> dfs = [&](TreeNode* p, TreeNode* q) {
            if (!p || !q) {
                return p == q;
            }
            return p->val == q->val && dfs(p->left, q->right) && dfs(p->right, q->left);
        };
        return dfs(root->left, root->right);
    }

}

/* =========================================================
   Problem 102: Binary Tree Level Order Traversal
   ========================================================= */

namespace p102 {

    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if (!root) return ans;

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int sz = q.size();
            vector<int> level;
            for (int i = 0; i < sz; i++) {
                TreeNode* cur = q.front();
                q.pop();
                level.push_back(cur->val);

                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            ans.push_back(level);
        }

        return ans;
    }

}

/* =========================================================
   Problem 103: Binary Tree Zigzag Level Order Traversal
   ========================================================= */

namespace p103 {

    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if (!root) return ans;

        queue<TreeNode*> q;
        q.push(root);
        bool reverse_flag = false;

        while (!q.empty()) {
            int sz = q.size();
            vector<int> level;

            for (int i = 0; i < sz; i++) {
                TreeNode* cur = q.front();
                q.pop();
                level.push_back(cur->val);

                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }

            if (reverse_flag) {
                reverse(level.begin(), level.end());
            }
            reverse_flag = !reverse_flag;
            ans.push_back(level);
        }

        return ans;
    }

}

/* =========================================================
   Problem 104: Maximum Depth of Binary Tree
   ========================================================= */

namespace p104 {

    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        return max(maxDepth(root->left), maxDepth(root->right)) + 1;
    }

}

/* =========================================================
   Problem 105: Construct Binary Tree from Preorder and Inorder Traversal
   ========================================================= */

namespace p105 {

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int n = preorder.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[inorder[i]] = i;
        }

        function<TreeNode*(int, int, int, int)> dfs = 
            [&](int pre_l, int pre_r, int in_l, int in_r) -> TreeNode* {
                if (pre_l > pre_r) return nullptr;

                int x = preorder[pre_l];
                int in_root = mp[x];
                int len = in_root - in_l;

                TreeNode* root = new TreeNode(x);
                root->left = dfs(pre_l + 1, pre_l + len, in_l, in_l + len - 1);
                root->right = dfs(pre_l + len + 1, pre_r, in_root + 1, in_r);
                return root;
            };

        return dfs(0, n - 1, 0, n - 1);
    }

}

/* =========================================================
   Problem 106: Construct Binary Tree from Inorder and Postorder Traversal
   ========================================================= */

namespace p106 {

    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        int n = inorder.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[inorder[i]] = i;
        }

        function<TreeNode*(int, int, int, int)> dfs = 
            [&](int in_l, int in_r, int post_l, int post_r) -> TreeNode* {
                if (in_l > in_r) return nullptr;

                int x = postorder[post_r];
                int in_root = mp[x];
                int len = in_root - in_l;

                TreeNode* root = new TreeNode(x);
                root->left  = dfs(in_l, in_root - 1, post_l, post_l + len - 1);
                root->right = dfs(in_root + 1, in_r, post_l + len, post_r - 1);
                return root;
            };

        return dfs(0, n - 1, 0, n - 1);
    }

}

/* =========================================================
   Problem 107: Binary Tree Level Order Traversal II
   ========================================================= */

namespace p107 {

    vector<vector<int>> levelOrderBottom(TreeNode* root) {
        if (!root) return {};

        vector<vector<int>> ans;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int sz = q.size();
            vector<int> level;

            for (int i = 0; i < sz; i++) {
                TreeNode* u = q.front();
                q.pop();
                level.push_back(u->val);

                if (u->left) q.push(u->left);
                if (u->right) q.push(u->right);
            }

            ans.push_back(level);
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }

}

/* =========================================================
   Problem 108: Convert Sorted Array to Binary Search Tree
   ========================================================= */

namespace p108 {

    TreeNode* sortedArrayToBST(vector<int>& nums) {
        int n = nums.size();

        function<TreeNode*(int, int)> dfs = [&](int l, int r) -> TreeNode* {
            if (l > r) return nullptr;

            int mid = (l + r) / 2;
            TreeNode* root = new TreeNode(nums[mid]);
            root->left  = dfs(l, mid - 1);
            root->right = dfs(mid + 1, r);
            return root;
        };

        return dfs(0, n - 1);
    }

}

/* =========================================================
   Problem 109: Convert Sorted List to Binary Search Tree
   ========================================================= */

namespace p109 {

    TreeNode* sortedListToBST(ListNode* head) {
        int n = 0;
        ListNode* cur = head;
        while (cur) {
            n++;
            cur = cur->next;
        }

        function<TreeNode*(int, int)> dfs = [&](int left, int right) -> TreeNode* {
            if (left > right) {
                return nullptr;
            }

            int mid = (left + right) / 2;
            TreeNode* l = dfs(left, mid - 1);

            TreeNode* root = new TreeNode(head->val);
            root->left = l;

            head = head->next;

            root->right = dfs(mid + 1, right);
            return root;
        };

        return dfs(0, n - 1);
    }

}

/* =========================================================
   Problem 110: Balanced Binary Tree
   ========================================================= */

namespace p110 {

    bool isBalanced(TreeNode* root) {
        function<int(TreeNode*)> dfs = [&](TreeNode* node) -> int {
            if (!node) return 0;

            int leftHeight = dfs(node->left);
            int rightHeight = dfs(node->right);

            if (leftHeight == -1 || rightHeight == -1) return -1;
            if (abs(leftHeight - rightHeight) > 1) return -1;

            return max(leftHeight, rightHeight) + 1;
        };

        return dfs(root) != -1;
    }

}
