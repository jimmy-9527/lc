#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 411–420  
   ========================================================= */

/* 411. Minimum Unique Word Abbreviation
   412. Fizz Buzz
   413. Arithmetic Slices
   414. Third Maximum Number
   415. Add Strings
   416. Partition Equal Subset Sum
   417. Pacific Atlantic Water Flow
   418. Sentence Screen Fitting
   419. Battleships in a Board
   420. Strong Password Checker */

// /* ========================================================= 
//    Problem 411: Minimum Unique Word Abbreviation
//    ========================================================= */

// namespace p411 {

//     string minAbbreviation(string target, vector<string>& dictionary) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 412: Fizz Buzz
   ========================================================= */

namespace p412 {

    vector<string> fizzBuzz(int n) {
        vector<string> ans;
        for (int i = 1; i <= n; i++) {
            if (i % 3 == 0 && i % 5 == 0) {
                ans.push_back("FizzBuzz");
            } else if (i % 3 == 0) {
                ans.push_back("Fizz");
            } else if (i % 5 == 0) {
                ans.push_back("Buzz");
            } else {
                ans.push_back(to_string(i));
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 413: Arithmetic Slices
   ========================================================= */

namespace p413 {

    int numberOfArithmeticSlices(vector<int>& nums) {
        int ans = 0;
        int cnt = 0;
        int n = nums.size();
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                cnt++;
                ans += cnt;
            } else {
                cnt = 0;
            }
        }
        return ans;
    }

    int numberOfArithmeticSlices_v2(vector<int>& nums) {
        int n = nums.size();
        if (n < 3) {
            return 0;
        }
        int ans = 0;
        vector<pair<int, int>> f(n);
        f[1] = {nums[1] - nums[0], 0};
        for (int i = 2; i < n; i++) {
            int diff = nums[i] - nums[i - 1];
            if (f[i - 1].first == diff) {
                f[i] = {diff, f[i - 1].second + 1};
                ans += f[i].second;
            } else {
                f[i] = {diff, 0};
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 414: Third Maximum Number
   ========================================================= */

namespace p414 {

    int thirdMax(vector<int>& nums) {
        long max1 = LLONG_MIN, max2 = LLONG_MIN, max3 = LLONG_MIN;

        for (int x : nums) {
            if (x == max1 || x == max2 || x == max3) {
                continue;
            }

            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }
        }

        return max3 == LLONG_MIN ? max1 : max3;
    }

}

/* ========================================================= 
   Problem 415: Add Strings
   ========================================================= */

namespace p415 {

    string addStrings(string num1, string num2) {
        string ans;
        int i = num1.size() - 1, j = num2.size() - 1;
        int t = 0;

        while (i >= 0 || j >= 0 || t) {
            if (i >= 0) t += num1[i--] - '0';
            if (j >= 0) t += num2[j--] - '0';

            ans.push_back(t % 10 + '0');
            t /= 10;
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }

}

/* ========================================================= 
   Problem 416: Partition Equal Subset Sum
   ========================================================= */

namespace p416 {

    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) {
            return false;
        }
        int m = total / 2;
        vector<int> f(m + 1);
        f[0] = 1;
        for (int x : nums) {
            for (int j = m; j >= x; j--) {
                f[j] |= f[j - x];
            }
        }
        return f[m];
    }

}

/* ========================================================= 
   Problem 417: Pacific Atlantic Water Flow
   ========================================================= */

namespace p417 {

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        queue<pair<int, int>> p, a;
        set<pair<int, int>> ps, as;
        for (int i = 0; i < m; i++) {
            p.push({i, 0});
            ps.insert({i, 0});

            a.push({i, n - 1});
            as.insert({i, n - 1});
        }
        for (int j = 1; j < n; j++) {
            p.push({0, j});
            ps.insert({0, j});
        }
        for (int j = 0; j < n - 1; j++) {
            a.push({m - 1, j});
            as.insert({m - 1, j});
        }

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        auto bfs = [&](queue<pair<int, int>>& p, set<pair<int, int>>& ps, int t) {
            while (p.size()) {
                int sz = p.size();
                for (int i = 0; i < sz; i++) {
                    auto [x, y] = p.front();
                    p.pop();

                    for (int k = 0; k < 4; k++) {
                        int nx = x + dx[k];
                        int ny = y + dy[k];
                        if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                            continue;
                        }
                        if (mat[nx][ny] < mat[x][y]) {
                            continue;
                        }
                        if (ps.contains({nx, ny})) {
                            continue;
                        }
                        ps.insert({nx, ny});
                        p.push({nx, ny});
                    }
                }
            }
        };
        bfs(p, ps, 1);
        bfs(a, as, 2);
        vector<vector<int>> ans;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (ps.contains({i, j}) && as.contains({i, j})) {
                    ans.push_back({i, j});
                }
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 418: Sentence Screen Fitting
//    ========================================================= */

// namespace p418 {

//     int wordsTyping(vector<string>& sentence, int rows, int cols) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 419: Battleships in a Board
   ========================================================= */

namespace p419 {

    int countBattleships(vector<vector<char>>& mat) {
        int m = mat.size(), n = mat[0].size();
        int cnt = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] != 'X') {
                    continue;
                }

                if ((i == 0 || mat[i - 1][j] != 'X') &&
                    (j == 0 || mat[i][j - 1] != 'X')) {
                    cnt++;
                }
            }
        }

        return cnt;
    }

}

/* ========================================================= 
   Problem 420: Strong Password Checker
   ========================================================= */

namespace p420 {

    int strongPasswordChecker(string password) {
        // implementation
    }

}
