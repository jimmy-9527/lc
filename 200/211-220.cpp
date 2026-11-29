#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 211–220  
   ========================================================= */

/* 211. Design Add and Search Words Data Structure
   212. Word Search II
   213. House Robber II
   214. Shortest Palindrome
   215. Kth Largest Element in an Array
   216. Combination Sum III
   217. Contains Duplicate
   218. The Skyline Problem
   219. Contains Duplicate II
   220. Contains Duplicate III */

/* ========================================================= 
   Problem 211: Design Add and Search Words Data Structure
   ========================================================= */

namespace p211 {

    class WordDictionary {
    public:
        struct Node {
            bool is_word = false;
            Node* children[26]{};
        }* root = new Node();

        WordDictionary() {
        }
        
        void addWord(string word) {
            Node* cur = root;
            for (char ch : word) {
                int c = ch - 'a';
                if (!cur->children[c]) {
                    cur->children[c] = new Node();
                }
                cur = cur->children[c];
            }
            cur->is_word = true;
        }
        
        bool search(string word) {
            int n = word.size();
            function<bool(int, Node*)> dfs = [&](int u, Node* cur) {
                if (u == n) {
                    return cur->is_word;
                }
                if (word[u] == '.') {
                    for (int c = 0; c < 26; c++) {
                        if (cur->children[c]) {
                            if (dfs(u + 1, cur->children[c])) {
                                return true;
                            }
                        }
                    }
                    return false;
                } else {
                    int c = word[u] - 'a';
                    if (!cur->children[c]) {
                        return false;
                    }
                    return dfs(u + 1, cur->children[c]);
                }
            };
            return dfs(0, root);
        }
    };

}

/* ========================================================= 
   Problem 212: Word Search II
   ========================================================= */

namespace p212 {

    vector<string> findWords(vector<vector<char>>& mat, vector<string>& words) {
        struct Node {
            bool is_word = false;
            Node* children[26]{};
        }* root = new Node();
        for (string word : words) {
            Node* cur = root;
            for (char ch : word) {
                int c = ch - 'a';
                if (!cur->children[c]) {
                    cur->children[c] = new Node();
                }
                cur = cur->children[c];
            }
            cur->is_word = true;
        }

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        int m = mat.size();
        int n = mat[0].size();

        unordered_set<string> ans;
        string path;

        function<void(int, int, Node*)> dfs = [&](int i, int j, Node* cur) {
            if (cur->is_word) {
                ans.insert(path);
            }
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k];
                int ny = j + dy[k];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                    continue;
                }
                if (mat[nx][ny] != '#') {
                    char ch = mat[nx][ny];
                    int c = ch - 'a';
                    mat[nx][ny] = '#';
                    if (cur->children[c]) {
                        path.push_back(ch);
                        dfs(nx, ny, cur->children[c]);
                        path.pop_back();
                    }
                    mat[nx][ny] = ch;
                }
            }
        };
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                char ch = mat[i][j];
                int c = ch - 'a';
                if (root->children[c]) {
                    path.push_back(mat[i][j]);
                    mat[i][j] = '#';
                    dfs(i, j, root->children[c]);
                    mat[i][j] = ch;
                    path.pop_back();
                }
            }
        }
        return vector<string>(ans.begin(), ans.end());
    }

}

/* ========================================================= 
   Problem 213: House Robber II
   ========================================================= */

namespace p213 {

    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums[0];
        }
        vector<int> f(n), g(n);
        f[0] = nums[0], f[1] = max(nums[0], nums[1]);
        for (int i = 2; i < n - 1; i++) {
            f[i] = max(f[i - 1], f[i - 2] + nums[i]);
        }

        g[0] = 0, g[1] = nums[1];
        for (int i = 2; i < n; i++) {
            g[i] = max(g[i - 1], g[i - 2] + nums[i]);
        }
        return max(f[n - 2], g[n - 1]);
    }

}

/* ========================================================= 
   Problem 214: Shortest Palindrome
   ========================================================= */

namespace p214 {

    string shortestPalindrome(string s) {
        // implementation
    }

}

/* ========================================================= 
   Problem 215: Kth Largest Element in an Array
   ========================================================= */

namespace p215 {

    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        function<int(int, int, int)> sort = [&](int left, int right, int k) {
            if (left == right) {
                return nums[k];
            }
            int i = left, j = right;
            int x = nums[i + j >> 1];
            while (i <= j) {
                while (i <= j && nums[i] < x) {
                    i++;
                }
                while (i <= j && nums[j] > x) {
                    j--;
                }
                if (i <= j) {
                    swap(nums[i], nums[j]);
                    i++;
                    j--;
                }
            }
            if (k <= i - 1) {
                return sort(left, i - 1, k);  // must use i, j could be -1
            } else {
                return sort(i, right, k);
            }
        };
        return sort(0, n - 1, n - k);
    }

}

/* ========================================================= 
   Problem 216: Combination Sum III
   ========================================================= */

namespace p216 {

    vector<vector<int>> combinationSum3(int k, int target) {
        vector<vector<int>> ans;
        vector<int> path;
        function<void(int, int)> dfs = [&](int x, int sum) {
            if (path.size() == k) {
                if (sum == target) {
                    ans.push_back(path);
                }
                return;
            }
            for (int y = x; y <= 9; y++) {
                path.push_back(y);
                dfs(y + 1, sum + y);
                path.pop_back();
            }
        };
        dfs(1, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 217: Contains Duplicate
   ========================================================= */

namespace p217 {

    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> s;
        for (int x : nums) {
            if (s.contains(x)) {
                return true;
            }
            s.insert(x);
        }
        return false;
    }

}

/* ========================================================= 
   Problem 218: The Skyline Problem
   ========================================================= */

namespace p218 {

    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        vector<vector<int>> ans;
        vector<pair<int, int>> a;
        for (vector<int>& building : buildings) {
            int x1 = building[0];
            int x2 = building[1];
            int y = building[2];
            a.push_back({x1, -y});
            a.push_back({x2, y});
        }
        ranges::sort(a);
        int pre = -1;
        multiset<int, greater<int>> s;
        for (auto [x, y] : a) {
            if (y < 0) {
                s.insert(-y);
            } else {
                auto it = s.find(y);
                s.erase(it);
            }
            int cur = *s.begin();
            if (cur != pre) {
                ans.push_back({x, cur});
                pre = cur;
            }
        
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 219: Contains Duplicate II
   ========================================================= */

namespace p219 {

    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_set<int> s;
        for (int i = 0; i < n; i++) {
            if (i >= k + 1) {
                s.erase(nums[i - k - 1]);
            }
            int x = nums[i];
            if (s.contains(x)) {
                return true;
            }
            s.insert(x);
        }
        return false;
    }

}

/* ========================================================= 
   Problem 220: Contains Duplicate III
   ========================================================= */

namespace p220 {

    bool containsNearbyAlmostDuplicate(vector<int>& nums, int k, int diff) {
        int n = nums.size();
        multiset<int> s;
        for (int i = 0; i < n; i++) {
            if (i >= k + 1) {
                auto it = s.find(nums[i - k - 1]);
                s.erase(it);
            }
            int x = nums[i];
            auto it = s.lower_bound(x - diff);
            if (it != s.end()) {
                int y = *it;
                if (y <= x + diff) {
                    return true;
                }
            }
            s.insert(x);
        }
        return false;
    }

}
