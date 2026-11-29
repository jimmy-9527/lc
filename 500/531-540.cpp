#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 531–540  
   ========================================================= */

/* 531. Lonely Pixel I
   532. K-diff Pairs in an Array
   533. Lonely Pixel II
   534. Game Play Analysis III
   535. Encode and Decode TinyURL
   536. Construct Binary Tree from String
   537. Complex Number Multiplication
   538. Convert BST to Greater Tree
   539. Minimum Time Difference
   540. Single Element in a Sorted Array */

// /* ========================================================= 
//    Problem 531: Lonely Pixel I
//    ========================================================= */

// namespace p531 {

//     int findLonelyPixel(vector<vector<char>>& picture) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 532: K-diff Pairs in an Array
   ========================================================= */

namespace p532 {

    int findPairs(vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        for (int x : nums) {
            mp[x]++;
        }
        int ans = 0;
        for (auto [x, cnt] : mp) {
            if (k == 0) {
                ans += cnt > 1;
            } else {
                if (mp.contains(x + k)) {
                    ans++;
                }
            }

        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 533: Lonely Pixel II
//    ========================================================= */

// namespace p533 {

//     int findLonelyPixel(vector<vector<char>>& picture, int target) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 534: Game Play Analysis III
//    ========================================================= */

// namespace p534 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 535: Encode and Decode TinyURL
   ========================================================= */

namespace p535 {

    class Solution {
    public:
        unordered_map<string, string> short_long;
        string prefix = "http://tinyurl.com/";
        int prefix_len = string("http://tinyurl.com/").size();

        char get() {
            int x = rand() % 36;
            return x < 10 ? '0' + x : 'a' + (x - 10);
        }
        // Encodes a URL to a shortened URL.
        string encode(string longUrl) {
            string ans;
            while (true) {
                string res;
                for (int i = 0; i < 5; i++) {
                    res.push_back(get());
                }
                if (!short_long.contains(res)) {
                    short_long[res] = longUrl;
                    ans = res;
                    break;
                }
            }
            return prefix + ans;
        }

        // Decodes a shortened URL to its original URL.
        string decode(string shortUrl) {
            string code = shortUrl.substr(prefix_len);
            return short_long[code];
        }
    };

}

// /* ========================================================= 
//    Problem 536: Construct Binary Tree from String
//    ========================================================= */

// namespace p536 {

//     TreeNode* str2tree(string s) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 537: Complex Number Multiplication
   ========================================================= */

namespace p537 {

    string complexNumberMultiply(string num1, string num2) {
        int idx1 = num1.find('+');
        int a = stoi(num1.substr(0, idx1));
        int b = stoi(num1.substr(idx1 + 1));
        int idx2 = num2.find('+');
        int c = stoi(num2.substr(0, idx2));
        int d = stoi(num2.substr(idx2 + 1));
        int real = a * c - b * d;
        int imaginary = a * d + b * c;
        return to_string(real) + "+" + to_string(imaginary) + "i";
    }

}

/* ========================================================= 
   Problem 538: Convert BST to Greater Tree
   ========================================================= */

namespace p538 {

    TreeNode* convertBST(TreeNode* root) {
        int ans = 0;
        function<void(TreeNode*)> dfs = [&](TreeNode* root) {
            if (!root) {
                return;
            }
            dfs(root->right);
            int x = root->val;
            root->val += ans;
            ans += x;
            dfs(root->left);
        };

        dfs(root);
        return root;
    }

}

/* ========================================================= 
   Problem 539: Minimum Time Difference
   ========================================================= */

namespace p539 {

    int findMinDifference(vector<string>& timePoints) {
        ranges::sort(timePoints);
        int ans = INT_MAX;
        int n = timePoints.size();
        function<int(string, string)> get_diff = [&](string t1, string t2) {
            int hh1 = stoi(t1.substr(0, 2));
            int mm1 = stoi(t1.substr(3));
            int hh2 = stoi(t2.substr(0, 2));
            int mm2 = stoi(t2.substr(3));
            return (hh2 - hh1) * 60 + (mm2 - mm1);
        };
        for (int i = 1; i < n; i++) {
            int diff = min(ans, get_diff(timePoints[i - 1], timePoints[i]));
            ans = min(ans, diff);
        }
        ans = min(ans, 1440 - get_diff(timePoints[0], timePoints[n - 1]));
        return ans;
    }

}

/* ========================================================= 
   Problem 540: Single Element in a Sorted Array
   ========================================================= */

namespace p540 {

    int singleNonDuplicate(vector<int>& nums) {
        int n = nums.size();
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r + 1) / 2;
            int i = mid / 2 * 2;
            if (nums[i] == nums[i + 1]) {
                l = i + 2;
            } else {
                r = i;
            }
        }
        return nums[l];
    }

}
