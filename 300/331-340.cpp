#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 331–340  
   ========================================================= */

/* 331. Verify Preorder Serialization of a Binary Tree
   332. Reconstruct Itinerary
   333. Largest BST Subtree
   334. Increasing Triplet Subsequence
   335. Self Crossing
   336. Palindrome Pairs
   337. House Robber III
   338. Counting Bits
   339. Nested List Weight Sum
   340. Longest Substring with At Most K Distinct Characters */

/* ========================================================= 
   Problem 331: Verify Preorder Serialization of a Binary Tree
   ========================================================= */

namespace p331 {

    bool isValidSerialization(string preorder) {
        int n = preorder.size();
        int u = 0;

        function<bool(int&)> dfs = [&](int& u) {
            if (u >= n) return false;


            if (preorder[u] == '#') {
                u++;
                if (u < n && preorder[u] == ',') u++;
                
                return true;
            } else {
                while (u < n && isdigit(preorder[u])) {
                    u++;
                }
                u++;
            }
            return dfs(u) && dfs(u);
        };

        return dfs(u) && u == n;
    }

}

/* ========================================================= 
   Problem 332: Reconstruct Itinerary
   ========================================================= */

namespace p332 {

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, map<string, int>> g;

        for (auto& ticket : tickets) {
            g[ticket[0]][ticket[1]]++;
        }

        vector<string> ans;

        function<void(string)> dfs = [&](string u) {
            for (auto& [v, cnt] : g[u]) {
                while (cnt > 0) {
                    cnt--;
                    dfs(v);
                }
            }
            ans.push_back(u);
        };

        dfs("JFK");
        reverse(ans.begin(), ans.end());

        return ans;
    }

}

// /* ========================================================= 
//    Problem 333: Largest BST Subtree
//    ========================================================= */

// namespace p333 {

//     int largestBSTSubtree(TreeNode* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 334: Increasing Triplet Subsequence
   ========================================================= */

namespace p334 {

    bool increasingTriplet(vector<int>& nums) {
        int min1 = INT_MAX, min2 = INT_MAX;
        for (int x : nums) {
            if (min2 < x) {
                return true;
            }
            if (min1 > x) {
                min1 = x;
            } else if (min1 == x) {
                continue;
            } else if (min2 > x) {
                min2 = x;
            }
        }
        return false;
    }

}

/* ========================================================= 
   Problem 335: Self Crossing
   ========================================================= */

namespace p335 {

    bool isSelfCrossing(vector<int>& distance) {
        // implementation
    }

}

/* ========================================================= 
   Problem 336: Palindrome Pairs
   ========================================================= */

namespace p336 {

    vector<vector<int>> palindromePairs(vector<string>& words) {
        struct Node {
            Node* children[26]{};
            vector<int> valid_ids;
            int word_id = -1;
        }* root = new Node();

        auto is_palindrome = [](string& str, int l, int r) {
            while (l < r) {
                if (str[l] != str[r]) {
                    return false;
                }
                l++;
                r--;
            }
            return true;
        };

        int n = words.size();
        for (int i = 0; i < n; i++) {
            string word = words[i];
            Node* cur = root;
            int m = word.size();
            for (int j = 0; j < m; j++) {
                if (is_palindrome(word, j, m - 1)) {
                    cur->valid_ids.push_back(i);
                }

                char ch = word[j];
                int c = ch - 'a';
                if (!cur->children[c]) {
                    cur->children[c] = new Node();
                }
                cur = cur->children[c];
            }
            cur->word_id = i;
            cur->valid_ids.push_back(i);
        }

        vector<vector<int>> ans;
        for (int i = 0; i < n; i++) {
            string word = words[i];
            
            function<void(string&)> search = [&](string& word) {
                Node* cur = root;
                int m = word.size();
                for (int j = m - 1; j >= 0; j--) {
                    if (is_palindrome(word, 0, j)) {
                        if (cur->word_id != -1 && cur->word_id != i) {
                            ans.push_back({cur->word_id, i});
                        }
                    }
                    char ch = word[j];
                    int c = ch - 'a';
                    if (!cur->children[c]) {
                        return;
                    }
                    cur = cur->children[c];
                }
                for (int id : cur->valid_ids) {
                    if (id != i) {
                        ans.push_back({id, i});
                    }
                }
            };

            search(word);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 337: House Robber III
   ========================================================= */

namespace p337 {

    int rob(TreeNode* root) {
        function<pair<int, int>(TreeNode*)> dfs = [&](TreeNode* root) -> pair<int, int> {
            if (!root) {
                return {INT_MIN / 2, 0};  // {0, 0}
            }

            int x = root->val;
            auto [l_res1, l_res2] = dfs(root->left);
            auto [r_res1, r_res2] = dfs(root->right);

            return {
                x + l_res2 + r_res2,
                max(l_res1, l_res2) + max(r_res1, r_res2)
            };
        };

        auto [ans1, ans2] = dfs(root);
        return max(ans1, ans2);
    }

}

/* ========================================================= 
   Problem 338: Counting Bits
   ========================================================= */

namespace p338 {

    vector<int> countBits(int n) {
        vector<int> f(n + 1);
        for (int i = 1; i <= n; i++) {
            f[i] = f[i / 2] + (i % 2 == 1);
        }
        return f;
    }

}

// /* ========================================================= 
//    Problem 339: Nested List Weight Sum
//    ========================================================= */

// namespace p339 {

//     int depthSum(vector<NestedInteger>& nestedList) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 340: Longest Substring with At Most K Distinct Characters
//    ========================================================= */

// namespace p340 {

//     int lengthOfLongestSubstringKDistinct(string s, int k) {
//         // implementation
//     }

// }
