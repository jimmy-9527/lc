#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 281–290  
   ========================================================= */

/* 281. Zigzag Iterator
   282. Expression Add Operators
   283. Move Zeroes
   284. Peeking Iterator
   285. Inorder Successor in BST
   286. Walls and Gates
   287. Find the Duplicate Number
   288. Unique Word Abbreviation
   289. Game of Life
   290. Word Pattern */

// /* ========================================================= 
//    Problem 281: Zigzag Iterator
//    ========================================================= */

// namespace p281 {

//     class ZigzagIterator {
//     public:
//         ZigzagIterator(vector<int>& v1, vector<int>& v2) {
//             // implementation
//         }

//         int next() {
//             // implementation
//         }

//         bool hasNext() {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 282: Expression Add Operators
   ========================================================= */

namespace p282 {

    vector<string> addOperators(string str, int target) {
        int n = str.size();
        vector<string> ans;
        string path;

        function<void(int, long, long)> dfs = [&](int u, long sum, long last) {
            if (u == n) {
                if (sum == target) {
                    ans.push_back(path);
                }
                return;
            }

            long x = 0;
            int len = path.size();
            for (int i = u; i < n; i++) {
                int d = str[i] - '0';
                x = x * 10 + d;

                path += (path.empty() ? "" : "+") + to_string(x);
                dfs(i + 1, sum + x, x);
                path.resize(len);

                if (path.size()) {
                    path += "-" + to_string(x);
                    dfs(i + 1, sum - x, -x);
                    path.resize(len);

                    path += "*" + to_string(x);
                    dfs(i + 1, sum - last + last * x, last * x);
                    path.resize(len);
                }

                if (i == u && x == 0) {
                    break;
                }
            }

        };
        dfs(0, 0, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 283: Move Zeroes
   ========================================================= */

namespace p283 {

    void moveZeroes(vector<int>& nums) {
        int n = nums.size();
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i]) {
                swap(nums[k++], nums[i]);
            }
        }
    }

}

/* ========================================================= 
   Problem 284: Peeking Iterator
   ========================================================= */

namespace p284 {

    class PeekingIterator : public Iterator {
    public:
        int peek() {
            Iterator obj(*this);
            return obj.next();
        }
        
        int next() {
            return Iterator::next();
        }
        
        bool hasNext() const {
            return Iterator::hasNext();
        }
    };

    

}

// /* ========================================================= 
//    Problem 285: Inorder Successor in BST
//    ========================================================= */

// namespace p285 {

//     TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 286: Walls and Gates
//    ========================================================= */

// namespace p286 {

//     void wallsAndGates(vector<vector<int>>& rooms) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 287: Find the Duplicate Number
   ========================================================= */

namespace p287 {

    int findDuplicate(vector<int>& nums) {
        int n = nums.size() - 1;
        int l = 1, r = n;
        function<bool(int)> has_dup = [&](int y) {
            int cnt = 0;
            for (int x : nums) {
                if (x <= y) {
                    cnt++;
                }
            }
            return cnt > y;
        };
        
        while (l < r) {
            int mid = (l + r) / 2;
            if (has_dup(mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return l;
    }

}

// /* ========================================================= 
//    Problem 288: Unique Word Abbreviation
//    ========================================================= */

// namespace p288 {

//     class ValidWordAbbr {
//     public:
//         ValidWordAbbr(vector<string>& dictionary) {
//             // implementation
//         }

//         bool isUnique(string word) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 289: Game of Life
   ========================================================= */

namespace p289 {

    void gameOfLife(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        vector<vector<int>> mat2(m, vector<int>(n));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int x = mat[i][j];
                int cnt = 0;
                for (int i2 = i - 1; i2 <= i + 1; i2++) {
                    for (int j2 = j - 1; j2 <= j + 1; j2++) {
                        if (i2 < 0 || i2 >= m || j2 < 0 || j2 >= n) {
                            continue;
                        }
                        if (i2 == i && j2 == j) {
                            continue;
                        }
                        if (mat[i2][j2]) {
                            cnt++;
                        }
                    }
                }
                if (x) {
                    if (cnt == 2 || cnt == 3) {
                        mat2[i][j] = 1;
                    }
                } else {
                    if (cnt == 3) {
                        mat2[i][j] = 1;
                    }
                }
            }
        }
        mat = move(mat2);
    }

}

/* ========================================================= 
   Problem 290: Word Pattern
   ========================================================= */

namespace p290 {

    bool wordPattern(string pattern, string s) {
        unordered_map<char, string> mp1;
        unordered_map<string, char> mp2;
        int n = s.size();
        int i = 0;
        for (char ch : pattern) {
            if (i >= n) {
                return false;
            }
            string word;

            int left = i;
            while (i < n && s[i] != ' ') {
                i++;
            }
            word = s.substr(left, i - left);
                i++;

            if (mp1.contains(ch) && mp1[ch] != word) {
                return false;
            }
            if (mp2.contains(word) && mp2[word] != ch) {
                return false;
            }
            mp1[ch] = word;
            mp2[word] = ch;    
        }

        return i >= n;
    }

}
