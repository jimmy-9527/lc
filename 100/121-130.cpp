#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 121–130  
   ========================================================= */

/* 121. Best Time to Buy and Sell Stock
   122. Best Time to Buy and Sell Stock II
   123. Best Time to Buy and Sell Stock III
   124. Binary Tree Maximum Path Sum
   125. Valid Palindrome
   126. Word Ladder II
   127. Word Ladder
   128. Longest Consecutive Sequence
   129. Sum Root to Leaf Numbers
   130. Surrounded Regions */

/* ========================================================= 
   Problem 121: Best Time to Buy and Sell Stock
   ========================================================= */

namespace p121 {

    int maxProfit(vector<int>& a) {
        int n = a.size();
        int ans = 0;
        int min_v = a[0];
        for (int i = 1; i < n; i++) {
            ans = max(ans, a[i] - min_v);
            min_v = min(min_v, a[i]);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 122: Best Time to Buy and Sell Stock II
   ========================================================= */

namespace p122 {

    int maxProfit(vector<int>& a) {
        int n = a.size();
        int ans = 0;
        for (int i = 1; i < n; i++) {
            if (a[i] > a[i - 1]) {
                ans += a[i] - a[i - 1];
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 123: Best Time to Buy and Sell Stock III
   ========================================================= */

namespace p123 {

    int maxProfit(vector<int>& a) {
        int n = a.size();
        vector<int> f1(n), f2(n);
        int min_v = a[0];
        for (int i = 1; i < n; i++) {
            f1[i] = max(f1[i - 1], a[i] - min_v);
            min_v = min(min_v, a[i]);
        }
        int max_v = a[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            f2[i] = max(f2[i + 1], max_v - a[i]);
            max_v = max(max_v, a[i]);
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = max(ans, f1[i] + f2[i]);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 124: Binary Tree Maximum Path Sum
   ========================================================= */

namespace p124 {

    int maxPathSum(TreeNode* root) {
        int ans = INT_MIN;
        function<int(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return 0;
            }
            int x = root->val;
            int l = dfs(root->left);
            int r = dfs(root->right);
            ans = max(ans, x + max(l, 0) + max(r, 0));
            return x + max({l, r, 0});
        };
        dfs(root);
        return ans;
    }

}

/* ========================================================= 
   Problem 125: Valid Palindrome
   ========================================================= */

namespace p125 {

    bool isPalindrome(string s) {
        int n = s.size();
        int i = 0, j = n - 1;
        while (i < j) {
            while (i < j && !isalnum(s[i])) {
                i++;
            }

            if (i == j) {
                break;
            }
            while (i < j && !isalnum(s[j])) {
                j--;
            }

            if (tolower(s[i]) != tolower(s[j])) {
                return false;
            }
            i++;
            j--;
        }
        return true;
    }

}

/* ========================================================= 
   Problem 126: Word Ladder II
   ========================================================= */

namespace p126 {

    vector<vector<string>> findLadders(string start, string target, vector<string>& words) {
        unordered_map<string, unordered_set<string>> g;
        unordered_map<string, int> dist;
        function<int(string, string, vector<string>&)> bfs = [&](string start, string target, vector<string>& words) {
            queue<string> q;
            q.push(start);
            dist[start] = 1;
            unordered_set<string> s(words.begin(), words.end());
            if (!s.contains(target)) {
                return 0;
            }
            int step = 1;
            bool found = false;  // +
            while (q.size()) {
                if (found) {  // +
                    break;
                }
                step++;
                int sz = q.size();
                for (int i = 0; i < sz; i++) {
                    string cur = q.front();
                    q.pop();

                    for (int j = 0; j < cur.size(); j++) {
                        string nxt = cur;
                        for (char ch = 'a'; ch <= 'z'; ch++) {
                            if (ch == cur[j]) {
                                continue;
                            }

                            nxt[j] = ch;
                            g[nxt].insert(cur);  // +
                            if (nxt == target) {
                                found = true;  // +
                            }
                            if (s.contains(nxt)) {
                                if (dist.contains(nxt)) {
                                    continue;
                                }
                                dist[nxt] = step;
                                q.push(nxt);
                            }
                        }
                    }
                }
            }
            return found ? step : 0;  // +
        };

        int cnt = bfs(start, target, words);
        if (cnt == 0) {
            return {};
        }

        vector<vector<string>> ans;
        vector<string> path;
        // unordered_set<string> visited;
        function<void(string, int)> dfs = [&](string cur, int cnt) {
            if (cur == start) {
                ans.push_back({path.rbegin(), path.rend()});
                return;
            }
            for (string nxt : g[cur]) {
                int step = dist[nxt];
                if (step != cnt - 1) {
                    continue;
                }
                // if (visited.contains(nxt)) {
                //     continue;
                // }
                // visited.insert(nxt);
                path.push_back(nxt);
                dfs(nxt, cnt - 1);
                path.pop_back();
                // visited.erase(nxt);
            }
        };
        path.push_back(target);
        assert(dist[target] == cnt);
        dfs(target, cnt);
        return ans;
    }

}

/* ========================================================= 
   Problem 127: Word Ladder
   ========================================================= */

namespace p127 {

    int ladderLength(string start, string target, vector<string>& words) {
        queue<string> q;
        unordered_map<string, int> dist;
        q.push(start);
        dist[start] = 1;
        unordered_set<string> s(words.begin(), words.end());
        if (!s.contains(target)) {
            return 0;
        }
        int step = 1;
        while (q.size()) {
            step++;
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                string cur = q.front();
                q.pop();

                for (int j = 0; j < cur.size(); j++) {
                    string nxt = cur;
                    for (char ch = 'a'; ch <= 'z'; ch++) {
                        if (ch == cur[j]) {
                            continue;
                        }

                        nxt[j] = ch;
                        if (nxt == target) {
                            return step;
                        }
                        if (s.contains(nxt)) {
                            if (dist.contains(nxt)) {
                                continue;
                            }
                            dist[nxt] = step;
                            q.push(nxt);
                        }
                    }
                }
            }
        }
        return 0;
    }

}

/* ========================================================= 
   Problem 128: Longest Consecutive Sequence
   ========================================================= */

namespace p128 {

    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> s(nums.begin(), nums.end());
        int ans = 0;
        for (int x : nums) {
            if (s.contains(x - 1)) {
                continue;
            }
            int cnt = 1;
            x++;
            while (s.contains(x)) {
                s.erase(x);  // otherwise TLE
                cnt++;
                x++;
            }
            ans = max(ans, cnt);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 129: Sum Root to Leaf Numbers
   ========================================================= */

namespace p129 {

    int sumNumbers(TreeNode* root) {
        int ans = 0;
        function<void(TreeNode*, int)> dfs = [&](TreeNode* root, int sum) {
            if (!root) return;

            sum = sum * 10 + root->val;
            if (!root->left && !root->right) {
                ans += sum;
                return;
            }

            dfs(root->left, sum);
            dfs(root->right, sum);
        };

        dfs(root, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 130: Surrounded Regions
   ========================================================= */

namespace p130 {

    void solve(vector<vector<char>>& mat) {
        int m = mat.size(), n = mat[0].size();
        queue<pair<int, int>> q;

        for (int i = 0; i < m; i++) {
            if (mat[i][0] == 'O') {
                q.push({i, 0});
                mat[i][0] = 'Y';
            }
            if (n > 1 && mat[i][n - 1] == 'O') {
                q.push({i, n - 1});
                mat[i][n - 1] = 'Y';
            }
        }

        for (int j = 1; j < n - 1; j++) {
            if (mat[0][j] == 'O') {
                q.push({0, j});
                mat[0][j] = 'Y';
            }
            if (m > 1 && mat[m - 1][j] == 'O') {
                q.push({m - 1, j});
                mat[m - 1][j] = 'Y';
            }
        }

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();

            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k];
                int ny = j + dy[k];

                if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                    continue;
                }
                if (mat[nx][ny] == 'X' || mat[nx][ny] == 'Y') {
                    continue;
                }

                q.push({nx, ny});
                mat[nx][ny] = 'Y';
            }
        }

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 'Y') {
                    mat[i][j] = 'O';
                } else if (mat[i][j] == 'O') {
                    mat[i][j] = 'X';
                }
            }
        }
    }

}
