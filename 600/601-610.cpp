#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 601–610  
   ========================================================= */

/* 601. Human Traffic of Stadium
   602. Friend Requests II: Who Has the Most Friends
   603. Consecutive Available Seats
   604. Design Compressed String Iterator
   605. Can Place Flowers
   606. Construct String from Binary Tree
   607. Sales Person
   608. Tree Node
   609. Find Duplicate File in System
   610. Triangle Judgement */

/* ========================================================= 
   Problem 601: Human Traffic of Stadium
   ========================================================= */

namespace p601 {

    // SQL problem
    // implementation

}

// /* ========================================================= 
//    Problem 602: Friend Requests II: Who Has the Most Friends
//    ========================================================= */

// namespace p602 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 603: Consecutive Available Seats
//    ========================================================= */

// namespace p603 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 604: Design Compressed String Iterator
//    ========================================================= */

// namespace p604 {

//     class StringIterator {
//     public:
//         StringIterator(string compressedString) {
//             // implementation
//         }

//         char next() {
//             // implementation
//         }

//         bool hasNext() {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 605: Can Place Flowers
   ========================================================= */

namespace p605 {

    bool canPlaceFlowers(vector<int>& a, int x) {
        int n = a.size();

        int i = 0;
        int cnt = 0;

        int left = i;
        while (i < n && a[i] == 0) {
            i++;
        }
        
        if (i == n) {
            cnt += (i - left + 1) / 2;
        } else {
            cnt += (i - left) / 2;
        }
        
        while (i < n) {
            while (i < n && a[i] == 1) {
                i++;
            }
            int left = i;
            while (i < n && a[i] == 0) {
                i++;
            }
            if (i == n) {
                cnt += (i - left) / 2;
            } else {
                cnt += (i - left - 1) / 2;
            }
        }

        return cnt >= x;
    }

}

/* ========================================================= 
   Problem 606: Construct String from Binary Tree
   ========================================================= */

namespace p606 {

    string tree2str(TreeNode* root) {
        function<string(TreeNode*)> dfs = [&](TreeNode* root) -> string {
            if (!root) {
                return "";
            }
            string l_res = dfs(root->left);
            string r_res = dfs(root->right);
            string res = to_string(root->val);
            if (root->left || root->right) {
                res += "(" + l_res + ")";
            }
            if (root->right) {
                res += "(" +  r_res + ")";
            }
            return res;
        };

        return dfs(root);
    }

}

// /* ========================================================= 
//    Problem 607: Sales Person
//    ========================================================= */

// namespace p607 {

//     // SQL problem
//     // implementation

// }

// /* ========================================================= 
//    Problem 608: Tree Node
//    ========================================================= */

// namespace p608 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 609: Find Duplicate File in System
   ========================================================= */

namespace p609 {

    vector<vector<string>> findDuplicate(vector<string>& paths) {
        unordered_map<string, vector<string>> mp;
        for (string& path : paths) {
            int idx = path.find(' ');
            string dir = path.substr(0, idx);
            stringstream ss(path.substr(idx + 1));
            string part;
            while (ss >> part) {
                int idx = part.find('(');
                string path = part.substr(0, idx);
                string content = part.substr(idx + 1);
                content.pop_back();
                mp[content].push_back(dir + "/" + path);
            }
        }
        vector<vector<string>> ans;
        for (auto [c, files] : mp) {
            if (files.size() > 1) {
                ans.push_back(files);
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 610: Triangle Judgement
//    ========================================================= */

// namespace p610 {

//     // SQL problem
//     // implementation

// }
