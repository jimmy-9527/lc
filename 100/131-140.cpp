#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 131–140  
   ========================================================= */

/* 131. Palindrome Partitioning
   132. Palindrome Partitioning II
   133. Clone Graph
   134. Gas Station
   135. Candy
   136. Single Number
   137. Single Number II
   138. Copy List with Random Pointer
   139. Word Break
   140. Word Break II */

/* ========================================================= 
   Problem 131: Palindrome Partitioning
   ========================================================= */

namespace p131 {

    vector<vector<string>> partition(string s) {
        int n = s.size();
        vector<vector<int>> g(n, vector<int>(n, 1));
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                g[i][j] = (s[i] == s[j]) && g[i + 1][j - 1];
            }
        }

        vector<vector<string>> ans;
        vector<string> path;
        function<void(int)> dfs = [&](int u) {
            if (u == n) {
                ans.push_back(path);
                return;
            }
            for (int i = u; i < n; i++) {
                if (!g[u][i]) {
                    continue;
                }
                string word = s.substr(u, i - u + 1);
                path.push_back(word);
                dfs(i + 1);
                path.pop_back();
            }
        };
        dfs(0);
        return ans;
    }

}

/* ========================================================= 
   Problem 132: Palindrome Partitioning II
   ========================================================= */

namespace p132 {

    int minCut(string s) {
        int n = s.size();
        vector<vector<int>> g(n, vector<int>(n, 1));
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                g[i][j] = (s[i] == s[j]) && g[i + 1][j - 1];
            }
        }

        vector<int> f(n, INT_MAX);
        f[0] = 1;
        for (int i = 1; i < n; i++) {
            f[i] = f[i - 1] + 1;
            for (int j = i - 1; j >= 0; j--) {
                if (g[j][i]) {
                    f[i] = min(f[i], (j ? f[j - 1] : 0) + 1);
                }
            }
        }
        return f[n - 1] - 1;
    }

}

/* ========================================================= 
   Problem 133: Clone Graph
   ========================================================= */

namespace p133 {

    Node* cloneGraph(Node* node) {
        unordered_map<Node*, Node*> f;
        function<Node*(Node*)> dfs = [&](Node* root) -> Node* {
            if (!root) {
                return nullptr;
            }
            if (f.contains(root)) {
                return f[root];
            }
            f[root] = new Node(root->val);
            for (Node* neighbor : root->neighbors) {
                f[root]->neighbors.push_back(dfs(neighbor));
            }
            return f[root];
        };
        return dfs(node);
    }

    // Node* cloneGraph(Node* node) {
    //     if (!node) {
    //         return nullptr;
    //     }
    //     queue<Node*> q;
    //     unordered_map<Node*, Node*> visited;
    //     q.push(node);
    //     visited[node] = new Node(node->val);
    //     while (q.size()) {
    //         int sz = q.size();
    //         for (int i = 0; i < sz; i++) {
    //             Node* cur = q.front();
    //             q.pop();
    //             for (Node* neighbor : cur->neighbors) {
    //                 if (!visited.contains(neighbor)) {
    //                     q.push(neighbor);
    //                     visited[neighbor] = new Node(neighbor->val);
    //                 }
    //                 visited[cur]->neighbors.push_back(visited[neighbor]);
    //             }
    //         }
    //     }
    //     return visited[node];
    // }

}

/* ========================================================= 
   Problem 134: Gas Station
   ========================================================= */

namespace p134 {

    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n = gas.size();
        int total = 0;
        int min_v = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            total += gas[i] - cost[i];
            if (total < min_v) {
                ans = i + 1;
                min_v = total;
            }
        }

        return total < 0 ? -1 : ans % n;
    }

}

/* ========================================================= 
   Problem 135: Candy
   ========================================================= */

namespace p135 {

    int candy(vector<int>& a) {
        int n = a.size();
        vector<int> f(n);
        for (int i = 1; i < n; i++) {
            if (a[i - 1] < a[i]) {
                f[i] = f[i - 1] + 1;
            }
        }
        int x = 0;
        for (int i = n - 2; i >= 0; i--) {
            if (a[i] > a[i + 1]) {
                x++;
            } else {
                x = 0;
            }
            f[i] = max(f[i], x);
        }
        return accumulate(f.begin(), f.end(), n);
    }

}

/* ========================================================= 
   Problem 136: Single Number
   ========================================================= */

namespace p136 {

    int singleNumber(vector<int>& nums) {
        int res = 0;
        for (int x : nums) {
            res ^= x;
        }
        return res;
    }

}

/* ========================================================= 
   Problem 137: Single Number II
   ========================================================= */

namespace p137 {

    int singleNumber(vector<int>& nums) {
        int ans = 0;
        for (int i = 0; i < 32; i++) {
            int cnt = 0;
            for (int x : nums) {
                cnt += (x >> i & 1);
            }
            if (cnt % 3 == 1) {
                ans |= (1 << i);
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 138: Copy List with Random Pointer
   ========================================================= */

namespace p138 {

    Node* copyRandomList(Node* head) {
        unordered_map<Node*, Node*> f;
        function<Node*(Node*)> dfs = [&](Node* head) -> Node* {
            if (!head) {
                return nullptr;
            }
            if (f.contains(head)) {
                return f[head];
            }
            f[head] = new Node(head->val);
            f[head]->next = dfs(head->next);
            f[head]->random = dfs(head->random);
            return f[head];
        };
        return dfs(head);
    }

}

/* ========================================================= 
   Problem 139: Word Break
   ========================================================= */

namespace p139 {

    bool wordBreak(string s, vector<string>& words) {
        unordered_set<string> dict(words.begin(), words.end());
        int n = s.size();
        vector<int> f(n + 1);
        f[0] = 1;
        for (int i = 1; i <= n; i++) {
            for (int j = i; j >= 1; j--) {
                if (!f[j - 1]) {
                    continue;
                }
                string word = s.substr(j - 1, i - j + 1);
                if (dict.contains(word)) {
                    f[i] |= f[j - 1];
                }
            }
        }
        return f[n];

        // f[n] = 1;
        // for (int i = n; i >= 0; i--) {
        //     for (int j = i; j < n; j++) {
        //         if (!f[j + 1]) {
        //             continue;
        //         }
        //         string word = s.substr(i, j - i + 1);
        //         if (dict.contains(word)) {
        //             f[i] |= f[j + 1];
        //         }
        //     }
        // }
        // return f[0];
    }

}

/* ========================================================= 
   Problem 140: Word Break II
   ========================================================= */

namespace p140 {

    vector<string> wordBreak(string s, vector<string>& words) {
        unordered_set<string> dict(words.begin(), words.end());
        int n = s.size();
        vector<int> f(n + 1);
        f[n] = 1;
        for (int i = n; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                string word = s.substr(i, j - i + 1);
                if (dict.contains(word)) {
                    f[i] |= f[j + 1];
                }
            }
        }

        if (!f[0]) {
            return {};
        }

        vector<string> ans;
        string path = "";
        function<void(int)> dfs = [&](int u) {
            if (u == n) {
                ans.push_back(path);
                return;
            }
            for (int i = u; i < n; i++) {
                if (!f[i + 1]) {
                    continue;
                }
                string word = s.substr(u, i - u + 1);
                if (dict.contains(word)) {
                    int len = path.size();
                    path = path.empty() ? word : path + " " + word;
                    dfs(i + 1);
                    path.resize(len);
                }
            }
        };

        dfs(0);
        return ans;
    }

}
