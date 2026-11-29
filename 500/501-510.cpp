#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 501–510  
   ========================================================= */

/* 501. Find Mode in Binary Search Tree
   502. IPO
   503. Next Greater Element II
   504. Base 7
   505. The Maze II
   506. Relative Ranks
   507. Perfect Number
   508. Most Frequent Subtree Sum
   509. Fibonacci Number
   510. Inorder Successor in BST II */

/* ========================================================= 
   Problem 501: Find Mode in Binary Search Tree
   ========================================================= */

namespace p501 {

    vector<int> findMode(TreeNode* root) {
        vector<int> ans;
        int pre = INT_MIN;
        int cnt = 0;
        int max_f = 0;
        function<void(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return;
            }
            dfs(root->left);
            int x = root->val;
            if (x == pre) {
                cnt++;
            } else {
                cnt = 1;
            }
            
            if (cnt > max_f) {
                max_f = cnt;
                ans = {x};
            } else if (cnt == max_f) {
                ans.push_back(x);
            }
            pre = x;
            dfs(root->right);
        };

        dfs(root);
        return ans;
    }

}

/* ========================================================= 
   Problem 502: IPO
   ========================================================= */

namespace p502 {

    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int i, int j) {
            return capital[i] < capital[j];
        });

        int ans = w;
        priority_queue<int> pq;
        int i = 0;
        while (k--) {
            while (i < n && capital[idx[i]] <= ans) {
                pq.push(profits[idx[i]]);
                i++;
            }
            if (pq.empty()) {
                break;
            }
            ans += pq.top();
            pq.pop();
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 503: Next Greater Element II
   ========================================================= */

namespace p503 {

    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> a(nums);
        a.insert(a.begin(), nums.begin(), nums.end());
        vector<int> ans(n, -1);
        stack<int> stk;
        for (int i = 0; i < n * 2; i++) {
            while (stk.size() && a[stk.top()] < a[i]) {
                ans[stk.top() % n] = a[i];
                stk.pop();
            }
            stk.push(i);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 504: Base 7
   ========================================================= */

namespace p504 {

    string convertToBase7(int x) {
        if (x == 0) {
            return "0";
        }

        int is_neg = 0;
        if (x < 0) {
            is_neg = 1;
            x = -x;
        }
        
        string ans;
        while (x) {
            ans.push_back('0' + x % 7);
            x /= 7;
        }
        if (is_neg) {
            ans.push_back('-');
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }

}

// /* ========================================================= 
//    Problem 505: The Maze II
//    ========================================================= */

// namespace p505 {

//     int shortestDistance(vector<vector<int>>& maze, vector<int>& start, vector<int>& destination) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 506: Relative Ranks
   ========================================================= */

namespace p506 {

    vector<string> findRelativeRanks(vector<int>& a) {
        int n = a.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int i, int j) {
            return a[i] > a[j];
        });
        vector<string> ans(n);
        for (int i = 0; i < n; i++) {
            if (i == 0) {
                ans[idx[i]] = "Gold Medal";
            } else if (i == 1) {
                ans[idx[i]] = "Silver Medal";
            } else if (i == 2) {
                ans[idx[i]] = "Bronze Medal";
            } else {
                ans[idx[i]] = to_string(i + 1);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 507: Perfect Number
   ========================================================= */

namespace p507 {

    bool checkPerfectNumber(int x) {
        if (x == 1) {
            return false;
        }
        int y = 1;
        for (int i = 2; i <= sqrt(x); i++) {
            if (x % i == 0) {
                y += i;
                int j = x / i;
                if (j != i) {
                    y += j;
                }
            }
        }
        return x == y;
    }

}

/* ========================================================= 
   Problem 508: Most Frequent Subtree Sum
   ========================================================= */

namespace p508 {

    vector<int> findFrequentTreeSum(TreeNode* root) {
        unordered_map<int, int> mp;
        function<int(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return 0;
            }
            
            int ans = root->val + dfs(root->left) + dfs(root->right);
            mp[ans]++;
            return ans;
        };
        dfs(root);
        int max_f = 0;
        for (auto& [x, cnt] : mp) {
            max_f = max(max_f, cnt);
        }
        vector<int> ans;
        for (auto& [x, cnt] : mp) {
            if (cnt == max_f) {
                ans.push_back(x);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 509: Fibonacci Number
   ========================================================= */

namespace p509 {

    int fib(int n) {
        if (n == 0 || n == 1) {
            return n;
        }
        int f0 = 0;
        int f1 = 1;
        while (--n) {
            int x = f0 + f1;
            f0 = f1;
            f1 = x;
        }
        return f1;
    }

}

// /* ========================================================= 
//    Problem 510: Inorder Successor in BST II
//    ========================================================= */

// namespace p510 {

//     Node* inorderSuccessor(Node* node) {
//         // implementation
//     }

// }
