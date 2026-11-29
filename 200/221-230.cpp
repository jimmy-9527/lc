#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 221–230  
   ========================================================= */

/* 221. Maximal Square
   222. Count Complete Tree Nodes
   223. Rectangle Area
   224. Basic Calculator
   225. Implement Stack using Queues
   226. Invert Binary Tree
   227. Basic Calculator II
   228. Summary Ranges
   229. Majority Element II
   230. Kth Smallest Element in a BST */

/* ========================================================= 
   Problem 221: Maximal Square
   ========================================================= */

namespace p221 {

    int maximalSquare(vector<vector<char>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int ans = 0;
        vector<vector<int>> f(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            if (mat[i][0] == '1') {
                f[i][0] = 1;
                ans = 1;
            }
        }
        for (int j = 0; j < n; j++) {
            if (mat[0][j] == '1') {
                f[0][j] = 1;
                ans = 1;
            }
        }
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (mat[i][j] == '1') {
                    f[i][j] = min({f[i - 1][j - 1], f[i - 1][j], f[i][j - 1]}) + 1;
                    ans = max(ans, f[i][j]);
                }
            }
        }
        return ans * ans;
    }

}

/* ========================================================= 
   Problem 222: Count Complete Tree Nodes
   ========================================================= */

namespace p222 {

    int countNodes(TreeNode* root) {
        function<int(TreeNode*)> dfs = [&](TreeNode* root) {
            int cnt = 0;
            while (root) {
                cnt++;
                root = root->left;
            }
            return cnt;
        };
        if (!root) {
            return 0;
        }
        int l_h = dfs(root->left);
        int r_h = dfs(root->right);
        if (l_h == r_h) {
            return pow(2, l_h) - 1 + countNodes(root->right) + 1;
        } else {
            return countNodes(root->left) + pow(2, r_h) - 1 + 1;
        }
    }

}

/* ========================================================= 
   Problem 223: Rectangle Area
   ========================================================= */

namespace p223 {

    int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
        int xl = max(ax1, bx1);
        int xr = min(ax2, bx2);
        int yb = max(ay1, by1);
        int yt = min(ay2, by2);
        int a1 = (ax2 - ax1) * (ay2 - ay1);
        int a2 = (bx2 - bx1) * (by2 - by1);
        int ans = a1 + a2;
        if (xl <= xr && yb <= yt) {
            ans -= (xr - xl) * (yt - yb);
        }
        
        return ans;
    }

}

/* ========================================================= 
   Problem 224: Basic Calculator
   ========================================================= */

namespace p224 {

    int calculate(string s) {
        string str;
        for (char ch : s) {
            if (ch == ' ') {
                continue;
            }
            if (ch == '-' && (str.empty() || (!isdigit(str.back()) && str.back() != ')'))) {
                str += '0';
            }
            str += ch;
        }

        int n = str.size();
        stack<long> nums;
        stack<char> ops;

        function<void(void)> eval = [&]() {
            char ch = ops.top();
            ops.pop();
            long y = nums.top();
            nums.pop();
            long x = nums.top();
            nums.pop();

            long z;
            if (ch == '+') {
                z = x + y;
            } else if (ch == '-') {
                z = x - y;
            } else if (ch == '*') {
                z = x * y;
            } else {
                z = x / y;
            }
            nums.push(z);
        };

        int i = 0;
        while (i < n) {
            char ch = str[i];
            if (isdigit(ch)) {
                int left = i;
                while (i < n && isdigit(str[i])) {
                    i++;
                }
                long x = stol(str.substr(left, i - left));
                nums.push(x);
            } else {
                if (ch == '+' || ch == '-') {
                    while (ops.size() && ops.top() != '(') {
                        eval();
                    }
                    ops.push(ch);
                } else if (ch == '(') {
                    ops.push(ch);
                } else if (ch == ')') {
                    while (ops.size() && ops.top() != '(') {
                        eval();
                    }
                    ops.pop();
                } else {
                    throw;
                }

                i++;
            }
        }
        while (ops.size()) {
            eval();
        }
        return nums.top();
    }

}

/* ========================================================= 
   Problem 225: Implement Stack using Queues
   ========================================================= */

namespace p225 {

    class MyStack {
    public:
        queue<int> q;
        
        void push(int x) {
            int n = q.size();
            q.push(x);
            while (n--) {
                q.push(q.front());
                q.pop();
            }
        }
        
        int pop() {
            int res = q.front();
            q.pop();
            return res;
        }
        
        int top() {
            return q.front();
        }
        
        bool empty() {
            return q.empty();
        }
    };

}

/* ========================================================= 
   Problem 226: Invert Binary Tree
   ========================================================= */

namespace p226 {

    TreeNode* invertTree(TreeNode* root) {
        if (!root) {
            return nullptr;
        }
        TreeNode* l_res = invertTree(root->left);
        TreeNode* r_res = invertTree(root->right);
        root->left = r_res;
        root->right = l_res;
        return root;
    }

}

/* ========================================================= 
   Problem 227: Basic Calculator II
   ========================================================= */

namespace p227 {

    int calculate(string s) {
        string str;
        for (char ch : s) {
            if (ch == ' ') {
                continue;
            }
            if (ch == '-' && (str.empty() || (!isdigit(str.back()) && str.back() != ')'))) {
                str += '0';
            }
            str += ch;
        }

        int n = str.size();
        stack<int> nums;
        stack<char> ops;

        function<void(void)> eval = [&]() {
            char ch = ops.top();
            ops.pop();
            int y = nums.top();
            nums.pop();
            int x = nums.top();
            nums.pop();

            int z;
            if (ch == '+') {
                z = x + y;
            } else if (ch == '-') {
                z = x - y;
            } else if (ch == '*') {
                z = x * y;
            } else {
                z = x / y;
            }
            nums.push(z);
        };

        int i = 0;
        while (i < n) {
            char ch = str[i];
            if (isdigit(ch)) {
                int left = i;
                while (i < n && isdigit(str[i])) {
                    i++;
                }
                int x = stoi(str.substr(left, i - left));
                nums.push(x);
            } else {
                if (ch == '+' || ch == '-') {
                    while (ops.size()) {
                        eval();
                    }
                } else if (ch == '*' || ch == '/') {
                    while (ops.size() && (ops.top() == '*' || ops.top() == '/')) {
                        eval();
                    }
                } else {
                    throw;
                }
                ops.push(ch);
                i++;
            }
        }
        while (ops.size()) {
            eval();
        }
        return nums.top();
    }

}

/* ========================================================= 
   Problem 228: Summary Ranges
   ========================================================= */

namespace p228 {

    vector<string> summaryRanges(vector<int>& nums) {
        vector<string> ans;
        int n = nums.size();
        int i = 0;
        while (i < n) {
            int left = i;
            i++;
            while (i < n && nums[i - 1] + 1 == nums[i]) {
                i++;
            }
            string str = to_string(nums[left]);
            if (left < i - 1) {
                str += "->" + to_string(nums[i - 1]);
            }
            ans.push_back(str);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 229: Majority Element II
   ========================================================= */

namespace p229 {

vector<int> majorityElement(vector<int>& nums) {
    int n = nums.size();
    int x1 = INT_MIN;
    int x2 = INT_MIN;
    int cnt1 = 0;
    int cnt2 = 0;
    for (int x : nums) {
        if (x == x1) {
            cnt1++;
        } else if (x == x2) {
            cnt2++;
        } else if (cnt1 == 0) {
            x1 = x;
            cnt1++;
        } else if (cnt2 == 0) {
            x2 = x;
            cnt2++;
        } else {
            cnt1--;
            cnt2--;
        }
    }

    cnt1 = 0;
    cnt2 = 0;
    for (int x : nums) {
        if (x == x1) {
            cnt1++;
        } else if (x == x2) {
            cnt2++;
        }
    }
    vector<int> res;
    if (cnt1 > n / 3) {
        res.push_back(x1);
    }
    if (cnt2 > n / 3) {
        res.push_back(x2);
    }
    return res;
}

}

/* ========================================================= 
   Problem 230: Kth Smallest Element in a BST
   ========================================================= */

namespace p230 {

    int kthSmallest(TreeNode* root, int k) {
        int ans = -1;
        function<void(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return;
            }
            dfs(root->left);
            k--;
            if (k == 0) {
                ans = root->val;
            }
            if (k < 0) {
                return;
            }
            dfs(root->right);
        };

        dfs(root);
        return ans;
    }

}
