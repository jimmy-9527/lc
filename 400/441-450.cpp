#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 441–450  
   ========================================================= */

/* 441. Arranging Coins
   442. Find All Duplicates in an Array
   443. String Compression
   444. Sequence Reconstruction
   445. Add Two Numbers II
   446. Arithmetic Slices II - Subsequence
   447. Number of Boomerangs
   448. Find All Numbers Disappeared in an Array
   449. Serialize and Deserialize BST
   450. Delete Node in a BST */

/* ========================================================= 
   Problem 441: Arranging Coins
   ========================================================= */

namespace p441 {

    int arrangeCoins(int n) {
        int cnt = 1;
        while (n >= cnt) {
            n -= cnt;
            cnt++;
        }
        return cnt - 1;
    }

}

/* ========================================================= 
   Problem 442: Find All Duplicates in an Array
   ========================================================= */

namespace p442 {

    vector<int> findDuplicates(vector<int>& a) {
        int n = a.size();
        a.push_back(0);
        int i = 0;
        while (i <= n) {
            int x = a[i];
            if (a[x] != x) {
                swap(a[x], a[i]);
            } else {
                i++;
            }
        }
        vector<int> ans;
        for (int i = 1; i <= n; i++) {
            if (a[i] != i) {
                ans.push_back(a[i]);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 443: String Compression
   ========================================================= */

namespace p443 {

    int compress(vector<char>& chars) {
        int n = chars.size();
        int i = 0;
        int k = 0;
        while (i < n) {
            int left = i;
            while (i < n && chars[i] == chars[left]) {
                i++;
            }
            chars[k] = chars[left];
            k++;
            int cnt = i - left;
            if (cnt > 1) {
                string cnt_str = to_string(cnt);
                for (int j = 0; j < cnt_str.size(); j++) {
                    chars[k++] = cnt_str[j];
                }
            }
        }
        return k;
    }

}

// /* ========================================================= 
//    Problem 444: Sequence Reconstruction
//    ========================================================= */

// namespace p444 {

//     bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 445: Add Two Numbers II
   ========================================================= */

namespace p445 {

    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        function<ListNode*(ListNode*)> reverse_list = [](ListNode* head) {
            ListNode* pre = nullptr;
            ListNode* cur = head;
            while (cur) {
                ListNode* nxt = cur->next;
                cur->next = pre;
                pre = cur;
                cur = nxt;
            }
            return pre;
        };
        l1 = reverse_list(l1);
        l2 = reverse_list(l2);
        ListNode dummy;
        ListNode* cur = &dummy;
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
            cur->next = new ListNode(t % 10);
            cur = cur->next;
            t /= 10;
        }
        cur = reverse_list(dummy.next);
        return cur;
    }

}

/* ========================================================= 
   Problem 446: Arithmetic Slices II - Subsequence
   ========================================================= */

namespace p446 {

    int numberOfArithmeticSlices(vector<int>& nums) {
        int n = nums.size();
        vector<unordered_map<long, int>> f(n);
        int ans = 0;
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                long diff = (long)nums[i] - nums[j];
                ans += f[j][diff];
                f[i][diff] += f[j][diff] + 1;

            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 447: Number of Boomerangs
   ========================================================= */

namespace p447 {

    int numberOfBoomerangs(vector<vector<int>>& points) {
        int n = points.size();
        int ans = 0;
        for (int i = 0; i < n; i++) {
            int x1 = points[i][0];
            int y1 = points[i][1];
            unordered_map<int, int> mp;
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    continue;
                }
                int x2 = points[j][0];
                int y2 = points[j][1];
                int dist2 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
                mp[dist2]++;
            }
            for (auto [_, cnt] : mp) {
                ans += cnt * (cnt - 1);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 448: Find All Numbers Disappeared in an Array
   ========================================================= */

namespace p448 {

    vector<int> findDisappearedNumbers(vector<int>& a) {
        int n = a.size();
        a.push_back(0);
        int i = 0;
        while (i <= n) {
            int x = a[i];
            if (a[x] != x) {
                swap(a[x], a[i]);
            } else {
                i++;
            }
        }
        vector<int> ans;
        for (int i = 1; i <= n; i++) {
            if (a[i] != i) {
                ans.push_back(i);  // *
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 449: Serialize and Deserialize BST
   ========================================================= */
// same as 297
namespace p449 {

    class Codec {
    public:
        string serialize(TreeNode* root) {
            // implementation
        }

        TreeNode* deserialize(string data) {
            // implementation
        }
    };

}

/* ========================================================= 
   Problem 450: Delete Node in a BST
   ========================================================= */

namespace p450 {

    TreeNode* deleteNode(TreeNode* root, int x) {
        if (!root) {
            return nullptr;
        }
        if (root->val == x) {
            if (root->left) {
                TreeNode* cur = root->left;
                while (cur->right) {
                    cur = cur->right;
                }
                cur->right = root->right;
                return root->left;
            } else {
                return root->right;
            }
        }
        if (x < root->val) {
            root->left = deleteNode(root->left, x);
        } else {
            root->right = deleteNode(root->right, x);
        }
        return root;
    }

}
