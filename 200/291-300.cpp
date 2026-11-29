#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 291–300  
   ========================================================= */

/* 291. Word Pattern II
   292. Nim Game
   293. Flip Game
   294. Flip Game II
   295. Find Median from Data Stream
   296. Best Meeting Point
   297. Serialize and Deserialize Binary Tree
   298. Binary Tree Longest Consecutive Sequence
   299. Bulls and Cows
   300. Longest Increasing Subsequence */

// /* ========================================================= 
//    Problem 291: Word Pattern II
//    ========================================================= */

// namespace p291 {

//     bool wordPatternMatch(string pattern, string s) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 292: Nim Game
   ========================================================= */

namespace p292 {

    bool canWinNim(int n) {
        return n % 4;
    }

}

// /* ========================================================= 
//    Problem 293: Flip Game
//    ========================================================= */

// namespace p293 {

//     vector<string> generatePossibleNextMoves(string currentState) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 294: Flip Game II
//    ========================================================= */

// namespace p294 {

//     bool canWin(string currentState) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 295: Find Median from Data Stream
   ========================================================= */

namespace p295 {

    class MedianFinder {
    public:
        priority_queue<int, vector<int>> pq1;
        priority_queue<int, vector<int>, greater<int>> pq2;
        
        void addNum(int x) {
            if (pq1.empty() || x <= pq1.top()) {
                pq1.push(x);
            } else {
                pq2.push(x);
            }

            if (pq1.size() > pq2.size() + 1) {
                int x = pq1.top();
                pq1.pop();
                pq2.push(x);
            } else if (pq1.size() < pq2.size()) {
                int x = pq2.top();
                pq2.pop();
                pq1.push(x);
            }
        }
        
        double findMedian() {
            if (pq1.size() > pq2.size()) {
                return pq1.top();
            }
            return (pq1.top() + pq2.top()) / 2.0;
        }
    };

}

// /* ========================================================= 
//    Problem 296: Best Meeting Point
//    ========================================================= */

// namespace p296 {

//     int minTotalDistance(vector<vector<int>>& grid) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 297: Serialize and Deserialize Binary Tree
   ========================================================= */

namespace p297 {

    class Codec {
    public:
        string serialize(TreeNode* root) {
            string ans;
            function<void(TreeNode*)> dfs = [&](TreeNode* root) {
                if (!root) {
                    ans += "# ";
                    return;
                }
                ans += to_string(root->val);
                ans += " ";
                dfs(root->left);
                dfs(root->right);
            };
            dfs(root);
            ans.pop_back();
            return ans;
        }

        TreeNode* deserialize(string str) {
            int n = str.size();
            function<TreeNode*(int&)> dfs = [&](int& i) -> TreeNode* {
                if (str[i] == '#') {
                    i += 2;
                    return nullptr;
                }
                int left = i;
                while (i < n && str[i] != ' ') {
                    i++;
                }
                int x = stoi(str.substr(left, i - left));
                i++;
                TreeNode* root = new TreeNode(x);
                root->left = dfs(i);
                root->right = dfs(i);
                return root;
            };
            int u = 0;
            return dfs(u);
        }
    };

}

// /* ========================================================= 
//    Problem 298: Binary Tree Longest Consecutive Sequence
//    ========================================================= */

// namespace p298 {

//     int longestConsecutive(TreeNode* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 299: Bulls and Cows
   ========================================================= */

namespace p299 {

    string getHint(string secret, string guess) {
        int n = secret.size();
        unordered_map<int, int> mp;
        int count_a = 0;
        for (int i = 0; i < n; i++) {
            if (secret[i] == guess[i]) {
                count_a++;
            } else {
                mp[secret[i]]++;
            }
        }
        int count_b = 0;
        for (int i = 0; i < n; i++) {
            if (secret[i] == guess[i]) {
                continue;
            }
            if (mp[guess[i]] > 0) {
                count_b++;
                mp[guess[i]]--;
            }

        }
        return to_string(count_a) + "A" + to_string(count_b) + "B";
    }

}

/* ========================================================= 
   Problem 300: Longest Increasing Subsequence
   ========================================================= */

namespace p300 {

    int lengthOfLIS(vector<int>& nums) {
        vector<int> q;
        for (int x : nums) {
            auto it = lower_bound(q.begin(), q.end(), x);
            if (it == q.end()) {
                q.push_back(x);
            } else {
                *it = x;
            }
        }
        return q.size(); 
    }

}
