#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 521–530  
   ========================================================= */

/* 521. Longest Uncommon Subsequence I
   522. Longest Uncommon Subsequence II
   523. Continuous Subarray Sum
   524. Longest Word in Dictionary through Deleting
   525. Contiguous Array
   526. Beautiful Arrangement
   527. Word Abbreviation
   528. Random Pick with Weight
   529. Minesweeper
   530. Minimum Absolute Difference in BST */

/* ========================================================= 
   Problem 521: Longest Uncommon Subsequence I
   ========================================================= */

namespace p521 {

    int findLUSlength(string a, string b) {
        if (a == b) {
            return -1;
        }
        return max(a.size(), b.size());
    }

}

/* ========================================================= 
   Problem 522: Longest Uncommon Subsequence II
   ========================================================= */

namespace p522 {

    int findLUSlength(vector<string>& strs) {
        sort(strs.begin(), strs.end(), [&](string str1, string str2) {
            return str1.size() < str2.size();
        });
        auto is_subsequence = [](string& a, string& b) {
            int n = a.size();
            int j = 0, m = b.size();
            for (int i = 0; i < n; i++) {
                char ch = a[i];
                while (j < m && b[j] != ch) {
                    j++;
                }
                if (j == m) {
                    return false;
                }
                j++;
            }
            return true;
        };
        int n = strs.size();
        int ans = -1;
        for (int i = 0; i < n; i++) {
            bool is_ans = true;
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    continue;
                }
                if (is_subsequence(strs[i], strs[j])) {
                    is_ans = false;
                    break;
                }
            }
            if (is_ans) {
                ans = max(ans, (int)strs[i].size());
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 523: Continuous Subarray Sum
   ========================================================= */

namespace p523 {

    bool checkSubarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> mp{{0, -1}};
        int sum = 0;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            sum += x;
            sum %= k;
            if (mp.contains(sum)) {
                int j = mp[sum];
                if (i - j >= 2) {
                    return true;
                }
            } else {
                mp[sum] = i;
            }
        }
        return false;
    }

}

/* ========================================================= 
   Problem 524: Longest Word in Dictionary through Deleting
   ========================================================= */

namespace p524 {

    string findLongestWord(string s, vector<string>& words) {
        ranges::sort(words, [](string& a, string& b) {
            if (a.size() == b.size()) {
                return a < b;
            }
            return a.size() > b.size();
        });

        auto is_subsequence = [](string& a, string& b) {
            int n = a.size();
            int j = 0, m = b.size();
            for (int i = 0; i < n; i++) {
                char ch = a[i];
                while (j < m && b[j] != ch) {
                    j++;
                }
                if (j == m) {
                    return false;
                }
                j++;
            }
            return true;
        };
        int n = words.size();
        for (int i = 0; i < n; i++) {
            string& word = words[i];
            if (is_subsequence(word, s)) {
                return word;
            }
        }
        return "";
    }

}

/* ========================================================= 
   Problem 525: Contiguous Array
   ========================================================= */

namespace p525 {

    int findMaxLength(vector<int>& nums) {
        unordered_map<int, int> mp{{0, -1}};
        int ans = 0;
        int s = 0;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            s += x == 0 ? -1 : 1;
            if (mp.contains(s)) {
                ans = max(ans, i - mp[s]);
            } else {
                mp[s] = i;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 526: Beautiful Arrangement
   ========================================================= */

namespace p526 {

    int countArrangement(int n) {
        int ans = 0;

        unordered_set<int> s;
        function<void(int)> dfs = [&](int u) {
            if (u == n + 1) {
                ans++;
                return;
            }
            for (int i = 1; i <= n; i++) {
                if (s.contains(i)) {
                    continue;
                }
                if (i % u == 0 || u % i == 0) {
                    s.insert(i);
                    dfs(u + 1);
                    s.erase(i);
                }
            }
        };

        dfs(1);
        return ans;
    }

}

// /* ========================================================= 
//    Problem 527: Word Abbreviation
//    ========================================================= */

// namespace p527 {

//     vector<string> wordsAbbreviation(vector<string>& words) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 528: Random Pick with Weight
   ========================================================= */

namespace p528 {

    class Solution {
    public:
        vector<int> a;
        Solution(vector<int>& w) {
            a = w;
            for (int i = 1; i < a.size(); i++) {
                a[i] += a[i - 1];
            }
        }
        
        int pickIndex() {
            int total = a.back();
            int x = rand() % total;
            return upper_bound(a.begin(), a.end(), x) - a.begin();
        }
    };

}

/* ========================================================= 
   Problem 529: Minesweeper
   ========================================================= */

namespace p529 {

    vector<vector<char>> updateBoard(vector<vector<char>>& mat, vector<int>& click) {
        int m = mat.size();
        int n = mat[0].size();
        int x1 = click[0], y1 = click[1];
        function<void(int, int)> dfs = [&](int x, int y) {
            if (mat[x][y] == 'B' || isdigit(mat[x][y])) {
                return;
            }

            if (mat[x][y] == 'M') {
                mat[x][y] = 'X';
                return;
            }

            int cnt = 0;
            for (int dx : {-1, 0, 1}) {
                for (int dy : {-1, 0, 1}) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                        continue;
                    }

                    if (mat[nx][ny] == 'M') {
                        cnt++;
                    }
                }
            }
            if (cnt == 0) {
                mat[x][y] = 'B';
                for (int dx : {-1, 0, 1}) {
                    for (int dy : {-1, 0, 1}) {
                        if (dx == 0 && dy == 0) {
                            continue;
                        }
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                            continue;
                        }

                        dfs(nx, ny);
                    }
                }
            } else {
                mat[x][y] = '0' + cnt;
            }
        };
        dfs(x1, y1);
        return mat;
    }

}

/* ========================================================= 
   Problem 530: Minimum Absolute Difference in BST
   ========================================================= */

namespace p530 {

    int getMinimumDifference(TreeNode* root) {
        int ans = INT_MAX;
        int pre = -1;
        function<void(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return;
            }
            dfs(root->left);
            if (pre != -1) {
                ans = min(ans, root->val - pre);
            } 

            pre = root->val;
            dfs(root->right);
        };

        dfs(root);
        return ans;
    }

}
