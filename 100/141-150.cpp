#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 141–150  
   ========================================================= */

/* 141. Linked List Cycle
   142. Linked List Cycle II
   143. Reorder List
   144. Binary Tree Preorder Traversal
   145. Binary Tree Postorder Traversal
   146. LRU Cache
   147. Insertion Sort List
   148. Sort List
   149. Max Points on a Line
   150. Evaluate Reverse Polish Notation */

/* ========================================================= 
   Problem 141: Linked List Cycle
   ========================================================= */

namespace p141 {

    bool hasCycle(ListNode *head) {
        if (!head) {
            return false;
        }

        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {
                return true;
            }
        }
        return false;
    }

}

/* ========================================================= 
   Problem 142: Linked List Cycle II
   ========================================================= */

namespace p142 {

    ListNode *detectCycle(ListNode *head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {
                fast = head;
                while (slow != fast) {
                    slow = slow->next;
                    fast = fast->next;
                }
                return slow;
            }
        }
        return nullptr;
    }

}

/* ========================================================= 
   Problem 143: Reorder List
   ========================================================= */

namespace p143 {

    void reorderList(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next && fast->next->next) {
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

        ListNode dummy(-1, head);
        cur = &dummy;
        ListNode* head1 = head;
        while (head1 && head2) {
            cur->next = head1;
            head1 = head1->next;
            cur = cur->next;
            cur->next = head2;
            head2 = head2->next;
            cur = cur->next;
        }
        if (head1) {
            cur->next = head1;
            cur = cur->next;
        }
    }

}

/* ========================================================= 
   Problem 144: Binary Tree Preorder Traversal
   ========================================================= */

namespace p144 {

    vector<int> preorderTraversal(TreeNode* root) {
        if (!root) {
            return {};
        }
        vector<int> ans;
        stack<TreeNode*> stk;
        stk.push(root);
        while (stk.size()) {
            TreeNode* cur = stk.top();
            stk.pop();
            ans.push_back(cur->val);
            if (cur->right) {
                stk.push(cur->right);
            }
            if (cur->left) {
                stk.push(cur->left);
            }
        }
        return ans;
    }

    // vector<int> preorderTraversal(TreeNode* root) {
    //     vector<int> res;
    //     stack<TreeNode*> stk;
    //     while (root || stk.size()) {
    //         while (root) {
    //             res.push_back(root->val);
    //             stk.push(root);
    //             root = root->left;
    //         }
    //         root = stk.top();
    //         stk.pop();
    //         root = root->right;
    //     }
    //     return res;
    // }

}

/* ========================================================= 
   Problem 145: Binary Tree Postorder Traversal
   ========================================================= */

namespace p145 {

    vector<int> postorderTraversal(TreeNode* root) {
        if (!root) {
            return {};
        }
        vector<int> ans;
        stack<TreeNode*> stk;
        stk.push(root);
        while (stk.size()) {
            TreeNode* cur = stk.top();
            stk.pop();
            ans.push_back(cur->val);

            if (cur->left) {
                stk.push(cur->left);
            }
            if (cur->right) {
                stk.push(cur->right);
            }
        }
        ranges::reverse(ans);
        return ans;
    }

}

/* ========================================================= 
   Problem 146: LRU Cache
   ========================================================= */

namespace p146 {

    class LRUCache {
    public:
        list<pair<int, int>> l;
        unordered_map<int, list<pair<int, int>>::iterator> mp;
        int n;
        LRUCache(int capacity) {
            n = capacity;
        }
        
        int get(int key) {
            if (!mp.contains(key)) {
                return -1;
            }
            auto it = mp[key];
            int ans = it->second;
            l.erase(it);
            l.insert(l.begin(), {key, ans});
            mp[key] = l.begin();
            return ans;
        }
        
        void put(int key, int value) {
            if (mp.contains(key)) {
                mp[key]->second = value;
                get(key);
                return;
            }
            if (l.size() == n) {
                int x = l.back().first;
                l.pop_back();
                mp.erase(x);
            }

            l.insert(l.begin(), {key, value});
            mp[key] = l.begin();
        }
    };

}

/* ========================================================= 
   Problem 147: Insertion Sort List
   ========================================================= */

namespace p147 {

    ListNode* insertionSortList(ListNode* head) {
        ListNode dummy(0);

        while (head) {
            ListNode* nxt = head->next;
            ListNode* pre = &dummy;

            while (pre->next && pre->next->val <= head->val) {
                pre = pre->next;
            }

            head->next = pre->next;
            pre->next = head;

            head = nxt;
        }

        return dummy.next;
    }

}

/* ========================================================= 
   Problem 148: Sort List
   ========================================================= */

namespace p148 {

    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) {  // *
            return head;
        }
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* head2 = slow->next;
        slow->next = nullptr;

        auto l = sortList(head);
        auto r = sortList(head2);
        ListNode dummy(-1);
        ListNode* cur = &dummy;
        while (l && r) {
            if (l->val < r->val) {
                cur->next = l;
                l = l->next;
            } else {
                cur->next = r;
                r = r->next;
            }
            cur = cur->next;
        }
        if (l) {
            cur->next = l;
        }
        if (r) {
            cur->next = r;
        }
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 149: Max Points on a Line
   ========================================================= */

namespace p149 {

    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        if (n <= 2) {
            return n;
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            unordered_map<int, int> mp;
            for (int j = i + 1; j < n; j++) {
                int x = points[j][0] - points[i][0];
                int y = points[j][1] - points[i][1];

                if (y < 0) {
                    y = -y;
                    x = -x;
                }
                int d = __gcd(x, y);  // x and y can not both be 0
                x /= d;
                y /= d;

                mp[y * 1e5 + x]++;
            }

            for (auto [_, cnt] : mp) {
                ans = max(ans,cnt + 1);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 150: Evaluate Reverse Polish Notation
   ========================================================= */

namespace p150 {

    int evalRPN(vector<string>& tokens) {
        stack<int> stk;
        for (string token: tokens) {
            if (isdigit(token[0]) || token.size() > 1) {
                int x = stoi(token);
                stk.push(x);
            } else {
                int y = stk.top();
                stk.pop();
                int x = stk.top();
                stk.pop();
                int z;
                if (token == "+") {
                    z = x + y;
                } else if (token == "-") {
                    z = x - y;
                } else if (token == "*") {
                    z = x * y;
                } else {
                    z = x / y;
                }
                stk.push(z);
            }
        }
        return stk.top();
    }

}
