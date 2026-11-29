#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 231–240  
   ========================================================= */

/* 231. Power of Two
   232. Implement Queue using Stacks
   233. Number of Digit One
   234. Palindrome Linked List
   235. Lowest Common Ancestor of a Binary Search Tree
   236. Lowest Common Ancestor of a Binary Tree
   237. Delete Node in a Linked List
   238. Product of Array Except Self
   239. Sliding Window Maximum
   240. Search a 2D Matrix II */

/* ========================================================= 
   Problem 231: Power of Two
   ========================================================= */

namespace p231 {

    bool isPowerOfTwo(int n) {
        if (n == 0) {
            return false;
        }
        return (n & (n - 1LL)) == 0;
    }

}

/* ========================================================= 
   Problem 232: Implement Queue using Stacks
   ========================================================= */

namespace p232 {

    class MyQueue {
    public:
        stack<int> stk1;
        stack<int> stk2;
        
        void push(int x) {
            stk1.push(x);
        }
        
        int pop() {
            if (stk2.empty()) {
                while (stk1.size()) {
                    stk2.push(stk1.top());
                    stk1.pop();
                }
            }
            int x = stk2.top();
            stk2.pop();
            return x;
        }
        
        int peek() {
            if (stk2.empty()) {
                while (stk1.size()) {
                    stk2.push(stk1.top());
                    stk1.pop();
                }
            }
            return stk2.top();
        }
        
        bool empty() {
            return stk1.empty() && stk2.empty();
        }
    };


}

/* ========================================================= 
   Problem 233: Number of Digit One
   ========================================================= */

namespace p233 {

    int countDigitOne(int x) {
        vector<int> a;
        while (x) {
            a.push_back(x % 10);
            x /= 10;
        }
        ranges::reverse(a);
        function<int(int, int)> count = [&](int left, int right) {
            int x = 0;
            for (int i = left; i <= right; i++) {
                x = x * 10 + a[i];
            }
            return x;
        };

        int n = a.size();
        int ans = 0;
        for (int i = 0; i < n; i++) {
            int x = a[i];
            int left = count(0, i - 1);
            int right = count(i + 1, n - 1);
            int p = pow(10, n - i - 1);
            if (x > 1) {
                ans += (left + 1) * p;
            } else if (x == 1) {
                ans += left * p;
                ans += right + 1;
            } else {
                ans += left * p;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 234: Palindrome Linked List
   ========================================================= */

namespace p234 {

    bool isPalindrome(ListNode* head) {
        if (!head) {
            return true;
        }
        ListNode* slow = head;
        ListNode* fast = head;
        while(fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* head2 = slow->next;
        slow->next = nullptr;

        ListNode* pre = nullptr;
        ListNode* cur = head2;
        while (cur) {
            ListNode* nxt = cur->next;
            cur->next = pre;
            pre = cur;
            cur = nxt;
        }

        head2 = pre;
        while (head && head2) {
            if (head->val != head2->val) {
                return false;
            }
            head = head->next;
            head2 = head2->next;
        }
        return true;
    }

}

/* ========================================================= 
   Problem 235: Lowest Common Ancestor of a Binary Search Tree
   ========================================================= */

namespace p235 {

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        TreeNode* cur = root;
        while (cur) {
            if (cur->val > p->val && cur->val > q->val) {
                cur = cur->left;
            } else if (cur->val < p->val && cur->val < q->val) {
                cur = cur->right;
            } else {
                return cur;
            }
        }
        return nullptr;
    }

}

/* ========================================================= 
   Problem 236: Lowest Common Ancestor of a Binary Tree
   ========================================================= */

namespace p236 {

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        function<TreeNode*(TreeNode*)> dfs = [&](TreeNode* root) -> TreeNode* {
            if (!root) {
                return nullptr;
            }
            if (root == p || root == q) {
                return root;
            }
            TreeNode* l_res = dfs(root->left);
            TreeNode* r_res = dfs(root->right);
            if (l_res && r_res) {
                return root;
            }
            return l_res ? l_res : r_res;
        };

        return dfs(root);
    }

}

/* ========================================================= 
   Problem 237: Delete Node in a Linked List
   ========================================================= */

namespace p237 {

    void deleteNode(ListNode* node) {
        *node = *(node->next);
    }

}

/* ========================================================= 
   Problem 238: Product of Array Except Self
   ========================================================= */

namespace p238 {

    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1);
        for (int i = 1; i < n; i++) {
            left[i] = left[i - 1] * nums[i - 1];
        }
        vector<int> right(n, 1);
        for (int i = n - 2; i >= 0; i--) {
            right[i] = right[i + 1] * nums[i + 1];
        }
        vector<int> ans(n, 1);
        for (int i = 0; i < n; i++) {
            ans[i] = left[i] * right[i];
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 239: Sliding Window Maximum
   ========================================================= */

namespace p239 {

    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> ans;
        deque<int> q;
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            while (q.size() && nums[q.back()] <= x) {
                q.pop_back();
            }
            q.push_back(i);

            if (i >= k - 1) {
                ans.push_back(nums[q.front()]);
            }

            if (q.front() == i - k + 1) {
                q.pop_front();
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 240: Search a 2D Matrix II
   ========================================================= */

namespace p240 {

    bool searchMatrix(vector<vector<int>>& mat, int target) {
        int m = mat.size();
        int n = mat[0].size();
        int i = 0, j = n - 1;
        while (i < m && j >= 0) {
            if (mat[i][j] == target) {
                return true;
            }
            if (mat[i][j] < target) {
                i++;
            } else {
                j--;
            }
        }
        return false;
    }

}
