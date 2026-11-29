#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 031–040  
   ========================================================= */

/* 31. Next Permutation
   32. Longest Valid Parentheses
   33. Search in Rotated Sorted Array
   34. Find First and Last Position of Element in Sorted Array
   35. Search Insert Position
   36. Valid Sudoku
   37. Sudoku Solver
   38. Count and Say
   39. Combination Sum
   40. Combination Sum II */

/* ========================================================= 
   Problem 31: Next Permutation
   ========================================================= */

namespace p31 {

    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int j = n - 1;
        while (j && nums[j - 1] >= nums[j]) {
            j--;
        }
        reverse(nums.begin() + j, nums.end());
        
        if (j == 0) {
            return;
        }

        int i = j - 1;
        j = upper_bound(nums.begin() + j, nums.end(), nums[i]) - nums.begin();
        swap(nums[i], nums[j]);
    }

}

/* ========================================================= 
   Problem 32: Longest Valid Parentheses
   ========================================================= */

namespace p32 {

    int longestValidParentheses(string s) {
        int n = s.size();
        stack<int> stk;
        int last = -1;
        int ans = 0;
        for (int i = 0; i < n; i++) {
            char ch = s[i];
            if (ch == '(') {
                stk.push(i);
            } else {
                if (stk.size()) {
                    stk.pop();
                    if (stk.size()) {
                        ans = max(ans, i - stk.top());
                    } else {
                        ans = max(ans, i - last);
                    }
                } else {
                    last = i;
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 33: Search in Rotated Sorted Array
   ========================================================= */

namespace p33 {

    int search(vector<int>& nums, int target) {
        int n = nums.size();
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r) / 2;
            if (nums[mid] == target) {
                return mid;
            }
            if (nums[mid] < nums[r]) {
                if (nums[mid] < target && target <= nums[r]) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            } else {
                if (nums[l] <= target && target < nums[mid]) {
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
        }
        if (nums[l] == target) {
            return l;
        }
        return -1;
    }

}

/* ========================================================= 
   Problem 34: Find First and Last Position of Element in Sorted Array
   ========================================================= */

namespace p34 {

    vector<int> searchRange(vector<int>& nums, int target) {
        auto it = lower_bound(nums.begin(), nums.end(), target);
        if (it == nums.end() || *it != target) {
            return {-1, -1};
        }
        int left = it - nums.begin();
        auto it2 = upper_bound(nums.begin(), nums.end(), target);
        int right = it2 - nums.begin() - 1;
        return {left, right};
    }

}

/* ========================================================= 
   Problem 35: Search Insert Position
   ========================================================= */

namespace p35 {

    int searchInsert(vector<int>& nums, int target) {
        return lower_bound(nums.begin(), nums.end(), target) - nums.begin();
    }

}

/* ========================================================= 
   Problem 36: Valid Sudoku
   ========================================================= */

namespace p36 {

    bool isValidSudoku(vector<vector<char>>& board) {
        int rows[9][9]{};
        int cols[9][9]{};
        int cells[3][3][9]{};
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                char ch = board[i][j];
                if (ch == '.') {
                    continue;
                }
                int c = ch - '1';
                if (rows[i][c] || cols[j][c] || cells[i / 3][j / 3][c]) {
                    return false;
                }
                rows[i][c] = cols[j][c] = cells[i / 3][j / 3][c] = true;
            }
        }
        return true;
    }

}

/* ========================================================= 
   Problem 37: Sudoku Solver
   ========================================================= */

namespace p37 {

    void solveSudoku(vector<vector<char>>& board) {
        int n = board.size();
        int rows[9][9]{};
        int cols[9][9]{};
        int cells[3][3][9]={};

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                char ch = board[i][j];
                if (ch == '.') {
                    continue;
                }
                int c = ch - '1';
                rows[i][c] = cols[j][c] = cells[i / 3][j / 3][c] = 1;
            }
        }

        function<bool(int)> dfs = [&](int u) {
            int x = u / n;
            if (x == n) {
                return true;
            }
            int y = u % n;
            char ch = board[x][y];
            if (ch != '.') {
                return dfs(u + 1);
            }

            for (char ch = '1'; ch <= '9'; ch++) {
                int c = ch - '1';
                if (rows[x][c] || cols[y][c] || cells[x / 3][y / 3][c]) {
                    continue;
                }

                rows[x][c] = cols[y][c] = cells[x / 3][y / 3][c] = true;
                board[x][y] = ch;
                if (dfs(u + 1)) {
                    return true;
                }
                board[x][y] = '.';
                rows[x][c] = cols[y][c] = cells[x / 3][y / 3][c] = false;
            }
            return false;
        };

        dfs(0);
    }

}

/* ========================================================= 
   Problem 38: Count and Say
   ========================================================= */

namespace p38 {

    string countAndSay(int n) {
        string str = "1";
        while (--n) {
            string tmp = "";
            int n = str.size();
            int i = 0;
            while (i < n) {
                int left = i;
                while (i < n && str[left] == str[i]) {
                    i++;
                }
                int cnt = i - left;
                tmp += to_string(cnt) + str[left];
            }
            str = tmp;
        }
        return str;
    }

}

/* ========================================================= 
   Problem 39: Combination Sum
   ========================================================= */

namespace p39 {

    vector<vector<int>> combinationSum(vector<int>& a, int target) {
        vector<vector<int>> ans;
        int n = a.size();
        vector<int> path;
        function<void(int, int)> dfs = [&](int u, int sum) {
            if (sum == target) {
                ans.push_back(path);
                return;
            }
            for (int i = u; i < n; i++) {
                int x = a[i];
                if (sum + x > target) {
                    continue;
                }
                path.push_back(x);
                dfs(i, sum + x);
                path.pop_back();
            }
        };

        dfs(0, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 40: Combination Sum II
   ========================================================= */

namespace p40 {

    vector<vector<int>> combinationSum2(vector<int>& a, int target) {
        int n = a.size();
        vector<vector<int>> ans;
        sort(a.begin(), a.end());
        vector<int> path;
        function<void(int, int)> dfs = [&](int u, int sum) {
            if (sum == target) {
                ans.push_back(path);
                return;
            }
            for (int i = u; i < n; i++) {
                if (i != u && a[i - 1] == a[i]) {
                    continue;
                }
                int x = a[i];
                if (sum + x > target) {
                    continue;
                }
                path.push_back(x);
                dfs(i + 1, sum + x);
                path.pop_back();
            }
        };
        dfs(0, 0);
        return ans;
    }

}
