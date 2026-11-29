#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 621–630  
   ========================================================= */

/* 621. Task Scheduler
   622. Design Circular Queue
   623. Add One Row to Tree
   624. Maximum Distance in Arrays
   625. Minimum Factorization
   626. Exchange Seats
   627. Swap Salary
   628. Maximum Product of Three Numbers
   629. K Inverse Pairs Array
   630. Course Schedule III */

/* ========================================================= 
   Problem 621: Task Scheduler
   ========================================================= */

namespace p621 {

    int leastInterval(vector<char>& tasks, int n) {
        int ans = 0;
        unordered_map<char, int> mp;
        for (char ch : tasks) {
            mp[ch]++;
        }
        priority_queue<pair<int, char>, vector<pair<int, char>>> pq;
        for (auto [ch, cnt] : mp) {
            pq.push({cnt, ch});
        }
        vector<pair<int, char>> cache;
        while (pq.size()) {
            int m = min((int)pq.size(), n + 1);
            cache.clear();
            for (int i = 0; i < m; i++) {
                auto [cnt, ch] = pq.top();
                pq.pop();
                cnt--; 
                if (cnt > 0) {
                    cache.push_back({cnt, ch});
                }
            }
            for (auto p : cache) {
                pq.push(p);
            }
            if (!pq.size()) {
                ans += m;
            } else {
                ans += n + 1;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 622: Design Circular Queue
   ========================================================= */

namespace p622 {

    class MyCircularQueue {
    public:
        vector<int> q;
        int front = 0;
        int cnt = 0;
        int n;
        MyCircularQueue(int k) {
            q.resize(k);
            n = k;
        }
        
        bool enQueue(int x) {
            if (isFull()) {
                return false;
            }
            int rear = (front + cnt) % n;
            q[rear] = x;
            cnt++;
            return true;
        }
        
        bool deQueue() {
            if (isEmpty()) {
                return false;
            }
            front = (front + 1) % n;
            cnt--;
            return true;
        }
        
        int Front() {
            if (isEmpty()) {
                return -1;
            }
            return q[front];
        }
        
        int Rear() {
            if (isEmpty()) {
                return -1;
            }
            int rear = (front + cnt - 1) % n;
            return q[rear];
        }
        
        bool isEmpty() {
            return cnt == 0;
        }
        
        bool isFull() {
            return cnt == n;
        }
    };

}

/* ========================================================= 
   Problem 623: Add One Row to Tree
   ========================================================= */

namespace p623 {

    TreeNode* addOneRow(TreeNode* root, int x, int depth) {
        if (depth == 1) {
            TreeNode* node = new TreeNode(x);
            node->left = root;
            return node;
        }

        queue<TreeNode*> q;
        q.push(root);
        int cnt = 0;
        while (q.size()) {
            cnt++;

            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                TreeNode* t = q.front();
                q.pop();
                if (cnt < depth - 1) {
                    if (t->left) {
                        q.push(t->left);
                    }
                    if (t->right) {
                        q.push(t->right);
                    }
                } else {
                    TreeNode* left = new TreeNode(x);
                    TreeNode* right = new TreeNode(x);
                    left->left = t->left;
                    right->right = t->right;
                    t->left = left;
                    t->right = right;
                }
            }

            if (cnt == depth -1) {
                return root;
            }
        }
        return nullptr;
    }

}

// /* ========================================================= 
//    Problem 624: Maximum Distance in Arrays
//    ========================================================= */

namespace p624 {

    int maxDistance(vector<vector<int>>& arrays) {
        int max_v = INT_MIN, max_idx = -1;
        int max_v2 = INT_MIN, max_idx2 = -1;
        int min_v = INT_MAX, min_idx = -1;
        int min_v2 = INT_MAX, min_idx2 = -1;
        int n = arrays.size();
        for (int i = 0; i < n; i++) {
            vector<int>& a = arrays[i];
            int x = a[0], y = a.back();
            if (y > max_v) {
                max_v2 = max_v;
                max_idx2 = max_idx;
                max_v = y;
                max_idx = i;
            } else if (y > max_v2) {
                max_v2 = y;
                max_idx2 = i;
            }

            if (x < min_v) {
                min_v2 = min_v;
                min_idx2 = min_idx;
                min_v = x;
                min_idx = i;
            } else if (x < min_v2) {
                min_v2 = x;
                min_idx2 = i;
            }
        }
        if (max_idx != min_idx) {
            return max_v - min_v;
        }
        int res = max(max_v2 - min_v, max_v - min_v2);
        return res;
    }

}

// /* ========================================================= 
//    Problem 625: Minimum Factorization
//    ========================================================= */

// namespace p625 {

//     int smallestFactorization(int num) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 626: Exchange Seats
   ========================================================= */

namespace p626 {

    // SQL problem
    // implementation

}

/* ========================================================= 
   Problem 627: Swap Salary
   ========================================================= */

namespace p627 {

    // SQL problem
    // implementation

}

/* ========================================================= 
   Problem 628: Maximum Product of Three Numbers
   ========================================================= */

namespace p628 {

    int maximumProduct(vector<int>& nums) {
        ranges::sort(nums);
        int n = nums.size();
        int x1 = nums[n - 3] * nums[n - 2] * nums[n - 1];
        int x3 = nums[0] * nums[1] * nums[n - 1];
        return max({x1, x3});
    }

}

/* ========================================================= 
   Problem 629: K Inverse Pairs Array
   ========================================================= */

namespace p629 {

    int kInversePairs(int n, int k) {
        const int MOD = 1e9 + 7;
        vector<vector<int>> f(n, vector<int>(k + 1));
        f[0][0] = 1;
        for (int i = 1; i < n; i++) {
            f[i][0] = 1;
            long s = 1;
            for (int j = 1; j <= k; j++) {
                // for (int k = 0; k <= i; k++) {
                //     if (j - k < 0) {
                //         break;
                //     }
                //     f[i][j] += f[i - 1][j - k];
                //     f[i][j] %= MOD;
                // }

                s += f[i - 1][j];
                if (j - i - 1 >= 0) {
                    s -= f[i - 1][j - i - 1];
                }
                s = (s + MOD) % MOD;
                f[i][j] = s;
            }
        }

        return f[n - 1][k];
    }

}

/* ========================================================= 
   Problem 630: Course Schedule III
   ========================================================= */

namespace p630 {

    int scheduleCourse(vector<vector<int>>& a) {
        ranges::sort(a, [&](vector<int>& x, vector<int>& y) {
            return x[1] < y[1];
        });
        int total = 0;
        priority_queue<int> pq;
        for (auto v : a) {
            int duration = v[0];
            int t = v[1];
            pq.push(duration);
            total += duration;
            if (total > t) {
                total -= pq.top();
                pq.pop();
            }
        }
        return pq.size();
    }

}
