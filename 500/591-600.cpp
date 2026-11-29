#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 591–600  
   ========================================================= */

/* 591. Tag Validator
   592. Fraction Addition and Subtraction
   593. Valid Square
   594. Longest Harmonious Subsequence
   595. Big Countries
   596. Classes More Than 5 Students
   597. Friend Requests I: Overall Acceptance Rate
   598. Range Addition II
   599. Minimum Index Sum of Two Lists
   600. Non-negative Integers without Consecutive Ones */

/* ========================================================= 
   Problem 591: Tag Validator
   ========================================================= */

namespace p591 {

    bool isValid(string code) {
        // implementation
    }

}

/* ========================================================= 
   Problem 592: Fraction Addition and Subtraction
   ========================================================= */

namespace p592 {

    string fractionAddition(string str) {
        int x = 0, y = 1;
        int n = str.size();
        int i = 0;
        while (i < n) {
            int left = i;
            while (i < n && str[i] != '/') {
                i++;
            }
            int a = stoi(str.substr(left, i - left));
            i++;

            left = i;
            while (i < n && isdigit(str[i])) {
                i++;
            }
            int b = stoi(str.substr(left, i - left));

            x = x * b + y * a;
            y *= b;
            int c = gcd(x, y);
            x /= c;
            y /= c;
        }
        string ans = to_string(x);
        ans += "/";
        ans += to_string(y);
        return ans;
    }

}

/* ========================================================= 
   Problem 593: Valid Square
   ========================================================= */

namespace p593 {

    bool validSquare(vector<int>& p1, vector<int>& p2, vector<int>& p3, vector<int>& p4) {
        vector<vector<int>> p{p1, p2, p3, p4};
        vector<int> d;
        for (int i = 0; i < 4; i++) {
            for (int j = i + 1; j < 4; j++) {
                int dx = p[i][0] - p[j][0];
                int dy = p[i][1] - p[j][1];
                d.push_back(dx * dx + dy * dy);
            }
        }
        sort(d.begin(), d.end());
        return d[0] > 0 && 
            d[1] == d[0] &&
            d[2] == d[1] &&
            d[3] == d[2] &&
            d[4] == d[5] &&
            d[5] == d[0] * 2;
    }

}

/* ========================================================= 
   Problem 594: Longest Harmonious Subsequence
   ========================================================= */

namespace p594 {

    int findLHS(vector<int>& nums) {
        ranges::sort(nums);
        int n = nums.size();
        int ans = 0;
        int i = 0;
        while (i < n) {
            int left = i;
            int x = nums[i];
            while (i < n && nums[i] == x) {
                i++;
            }
            int j = i;
            while (i < n && nums[i] == x + 1) {
                i++;
            }
            if (j < i) {
                ans = max(ans, i - left);
            }

            i = j;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 595: Big Countries
   ========================================================= */

namespace p595 {

    // SQL problem
    // implementation

}

/* ========================================================= 
   Problem 596: Classes More Than 5 Students
   ========================================================= */

namespace p596 {

    // SQL problem
    // implementation

}

// /* ========================================================= 
//    Problem 597: Friend Requests I: Overall Acceptance Rate
//    ========================================================= */

// namespace p597 {

//     // SQL problem
//     // implementation

// }

/* ========================================================= 
   Problem 598: Range Addition II
   ========================================================= */

namespace p598 {

    int maxCount(int m, int n, vector<vector<int>>& ops) {
        if (ops.empty()) {
            return m * n;
        }
        int min_x = INT_MAX;
        int min_y = INT_MAX;
        for (vector<int>& op : ops) {
            int x = op[0];
            int y = op[1];
            min_x = min(min_x, x);
            min_y = min(min_y, y);
        }
        return min_x * min_y;
    }

}

/* ========================================================= 
   Problem 599: Minimum Index Sum of Two Lists
   ========================================================= */

namespace p599 {

    vector<string> findRestaurant(vector<string>& list1, vector<string>& list2) {
        unordered_map<string, int> mp;
        for (int i = 0; i < list1.size(); i++) {
            mp[list1[i]] = i;
        }
        vector<string> ans;
        int min_v = INT_MAX;
        for (int i = 0; i < list2.size(); i++) {
            string word = list2[i];
            if (mp.contains(word)) {
                int sum = mp[word] + i;
                if (sum < min_v) {
                    min_v = sum;
                    ans = {word};
                } else if (sum == min_v) {
                    ans.push_back(word);
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 600: Non-negative Integers without Consecutive Ones
   ========================================================= */

namespace p600 {

    int findIntegers(int n) {
        int m = bit_width(unsigned(n)) - 1;
        vector<vector<int>> f(m + 1, vector<int>(2, -1));
        function<int(int, int, bool)> dfs = [&](int i, int pre, bool is_limit) -> int {
            if (i < 0) {
                return 1;
            }
            if (!is_limit && f[i][pre] != -1) {
                return f[i][pre];
            }
            int up = is_limit ? (n >> i & 1) : 1;
            int res = dfs(i - 1, 0, is_limit && up == 0);

            if (pre == 0 && up == 1) {
                res += dfs(i - 1, 1, is_limit && up == 1);
            }

            if (!is_limit) {
                f[i][pre] = res;
            }
            return res;
        };
        return dfs(m, 0, true);
    }


    int findIntegers_v2(int n) {
        int m = bit_width(unsigned(n)) - 1;
        vector<vector<int>> f(m, vector<int>(2, -1));
        function<int(int, int, bool, bool)> dfs = [&](int i, int pre, bool is_limit, bool is_num) -> int {
            if (i < 0) {
                return 1;
            }
            if (!is_limit && is_num && f[i][pre] != -1) {
                return f[i][pre];
            }
            int res = 0;
            if (!is_num) {
                res = dfs(i - 1, 0, false, false);
            }
            int up = is_limit ? (n >> i & 1) : 1;
            for (int d = 1 - is_num; d <= up; d++) {
                if (pre == 1 && d == 1) {
                    continue;
                }
                res += dfs(i - 1, d, is_limit && d == up, true);
            }
            if (!is_limit && is_num) {
                f[i][pre] = res;
            }
            return res;
        };
        return dfs(m, 0, true, false);
    }

}
