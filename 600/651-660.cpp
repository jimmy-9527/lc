#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 651–660  
   ========================================================= */

/* 651. 4 Keys Keyboard
   652. Find Duplicate Subtrees
   653. Two Sum IV - Input is a BST
   654. Maximum Binary Tree
   655. Print Binary Tree
   656. Coin Path
   657. Robot Return to Origin
   658. Find K Closest Elements
   659. Split Array into Consecutive Subsequences
   660. Remove 9 */

// /* ========================================================= 
//    Problem 651: 4 Keys Keyboard
//    ========================================================= */

// namespace p651 {

//     int maxA(int n) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 652: Find Duplicate Subtrees
   ========================================================= */

namespace p652 {

    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        unordered_map<string, int> mp;
        vector<TreeNode*> ans;
        function<string(TreeNode*)> dfs = [&](TreeNode* root) -> string {
            if (!root) {
                return "# ";
            }
            string l_res = dfs(root->left);
            string r_res = dfs(root->right);

            string res = l_res + " " + r_res + " " + to_string(root->val) ;
            mp[res]++;
            if (mp[res] == 2) {
                ans.push_back(root);
            }

            return res;
        };

        dfs(root);
        return ans;
    }

}

/* ========================================================= 
   Problem 653: Two Sum IV - Input is a BST
   ========================================================= */

namespace p653 {

    bool findTarget(TreeNode* root, int k) {
        unordered_set<int> s;
        function<bool(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return false;
            }
            int x = root->val;
            if (s.contains(k - x)) {
                return true;
            }
            s.insert(x);
            return dfs(root->left) ||
                dfs(root->right);
        };

        return dfs(root);
    }

}

/* ========================================================= 
   Problem 654: Maximum Binary Tree
   ========================================================= */

namespace p654 {

    TreeNode* constructMaximumBinaryTree(vector<int>& nums) {
        int n = nums.size();
        function<TreeNode*(int, int)> dfs = [&](int l, int r) -> TreeNode* {
            if (l > r) {
                return nullptr;
            }
            int idx = max_element(nums.begin() + l, nums.begin() + r + 1) - nums.begin();
            int x = nums[idx];
            TreeNode* node = new TreeNode(x);
            node->left = dfs(l, idx - 1);
            node->right = dfs(idx + 1, r);
            return node;
        };

        return dfs(0, n - 1);
    }

}

/* ========================================================= 
   Problem 655: Print Binary Tree
   ========================================================= */

namespace p655 {

    vector<vector<string>> printTree(TreeNode* root) {
        function<int(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return 0;
            }
            return max(dfs(root->left), dfs(root->right)) + 1;
        };

        int h = dfs(root);
        int m = h;
        int n = (1 << h) - 1;

        vector<vector<string>> ans(m, vector<string>(n, ""));

        function<void(TreeNode*, int, int, int)> dfs2 =
            [&](TreeNode* root, int x, int y, int offset) {
                if (!root) {
                    return;
                }

                ans[x][y] = to_string(root->val);

                dfs2(root->left, x + 1, y - offset, offset / 2);
                dfs2(root->right, x + 1, y + offset, offset / 2);
            };

        dfs2(root, 0, (n - 1) / 2, (n - 1) / 2);

        return ans;
    }

}

// /* ========================================================= 
//    Problem 656: Coin Path
//    ========================================================= */

// namespace p656 {

//     vector<int> cheapestJump(vector<int>& coins, int maxJump) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 657: Robot Return to Origin
   ========================================================= */

namespace p657 {

    bool judgeCircle(string moves) {
        int x = 0, y = 0;
        for (char ch : moves) {
            if (ch == 'L') {
                y++;
            } else if (ch == 'R') {
                y--;
            } else if (ch == 'U') {
                x--;
            } else {
                x++;
            }
        }
        return x == 0 && y == 0;
    }

}

/* ========================================================= 
   Problem 658: Find K Closest Elements
   ========================================================= */

namespace p658 {

    vector<int> findClosestElements(vector<int>& a, int k, int x) {
        int n = a.size();
        int l = 0, r = n - k;
        while (l < r) {
            int mid = (l + r) / 2;
            if (x - a[mid] <= a[mid + k] - x) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return vector<int>(a.begin() + l, a.begin() + l + k);
    }

    vector<int> findClosestElements_v2(vector<int>& a, int k, int x) {
        vector<int> ans;
        int n = a.size();
        int j = lower_bound(a.begin(), a.end(), x) - a.begin();
        int i = j - 1;
        while (i >= 0 && j < n && k) {
            if (x - a[i] <= a[j] - x) {
                ans.push_back(a[i]);
                i--;
            } else {
                ans.push_back(a[j]);
                j++;
            }
            k--;
        }
        while (i >= 0 && k) {
            ans.push_back(a[i]);
            i--;
            k--;
        }
        while (j < n && k) {
            ans.push_back(a[j]);
            j++;
            k--;
        }
        ranges::sort(ans);
        return ans;
    }

}

/* ========================================================= 
   Problem 659: Split Array into Consecutive Subsequences
   ========================================================= */

namespace p659 {

    bool isPossible(vector<int>& nums) {
        unordered_map<int, int> mp, mp2;
        for (int x : nums) {
            mp[x]++;
        }
        for (int x : nums) {
            if (mp[x] == 0) {
                continue;
            }
            mp[x]--;
            if (mp2[x] > 0) {
                mp2[x]--;
                mp2[x + 1]++;
            } else if (mp[x + 1] > 0 && mp[x + 2] > 0) {
                mp[x + 1]--;
                mp[x + 2]--;
                mp2[x + 3]++;
            } else {
                return false;
            }
        }
        return true;
    }

    bool isPossible_v2(vector<int>& nums) {
        vector<vector<int>> arrays;
        for (int x : nums) {
            int i = arrays.size() - 1;
            while (i >= 0) {
                vector<int>& a = arrays[i];
                if (a.back() + 1 == x) {
                    a.push_back(x);
                    break;
                }
                i--;
            }
            if (i < 0) {
                arrays.push_back({x});
            }
        }
        for (auto a : arrays) {
            if (a.size() < 3) {
                return false;
            }
        }
        return true;
    }

}

// /* ========================================================= 
//    Problem 660: Remove 9
//    ========================================================= */

// namespace p660 {

//     int newInteger(int n) {
//         // implementation
//     }

// }
