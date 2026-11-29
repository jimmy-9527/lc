#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 461–470  
   ========================================================= */

/* 461. Hamming Distance
   462. Minimum Moves to Equal Array Elements II
   463. Island Perimeter
   464. Can I Win
   465. Optimal Account Balancing
   466. Count The Repetitions
   467. Unique Substrings in Wraparound String
   468. Validate IP Address
   469. Convex Polygon
   470. Implement Rand10() Using Rand7() */

/* ========================================================= 
   Problem 461: Hamming Distance
   ========================================================= */

namespace p461 {

    int hammingDistance(int x, int y) {
        x = x ^ y;
        return __builtin_popcount(x);
    }

}

/* ========================================================= 
   Problem 462: Minimum Moves to Equal Array Elements II
   ========================================================= */

namespace p462 {

    int minMoves2(vector<int>& nums) {
        int n = nums.size();
        ranges::sort(nums);
        int ans = 0;
        int mid = n / 2;
        for (int x : nums) {
            ans += abs(nums[mid] - x);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 463: Island Perimeter
   ========================================================= */

namespace p463 {

    int islandPerimeter(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int ans = 0;
        vector<vector<int>> f(m, vector<int>(n));
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        function<void(int, int)> dfs = [&](int x, int y) {
            if (f[x][y]) {
                return;
            }
            f[x][y] = 1;
            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) {
                    ans++;
                    continue;
                }
                if (mat[nx][ny] == 0) {
                    ans++;
                    continue;
                }
                dfs(nx, ny);
            }
        };

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j]) {
                    dfs(i, j);
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 464: Can I Win
   ========================================================= */

namespace p464 {

    bool canIWin(int m, int total) {
        if (m * (m + 1) / 2 < total) {
            return false;
        }
        vector<int> f(1 << m + 1, -1);
        function<int(int, int)> dfs = [&](int state, int total) -> int {
            if (f[state] != -1) {
                return f[state];
            }
            for (int x = 1; x <= m; x++) {
                if (state >> x & 1) {
                    continue;
                }
                if (x >= total) {
                    return f[state] = true;
                }
                if (!dfs(state | 1 << x, total - x)) {
                    return f[state] = true;
                }
            }
            return f[state] = false;
        };

        return dfs(0, total);
    }

}

// /* ========================================================= 
//    Problem 465: Optimal Account Balancing
//    ========================================================= */

// namespace p465 {

//     int minTransfers(vector<vector<int>>& transactions) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 466: Count The Repetitions
   ========================================================= */

namespace p466 {

    int getMaxRepetitions(string s1, int n1, string s2, int n2) {
        // implementation
    }

}

/* ========================================================= 
   Problem 467: Unique Substrings in Wraparound String
   ========================================================= */

namespace p467 {

    int findSubstringInWraproundString(string s) {
        int n = s.size();
        int f[26]{};

        int i = 0;
        while (i < n) {
            int left = i++;

            while (i < n && (s[i] - s[i - 1] + 26) % 26 == 1) {
                i++;
            }

            for (int j = left; j < i; j++) {
                f[s[j] - 'a'] = max(f[s[j] - 'a'], j - left + 1);
            }
        }

        return accumulate(f, f + 26, 0);
    }

}

/* ========================================================= 
   Problem 468: Validate IP Address
   ========================================================= */

namespace p468 {

    string validIPAddress(string s) {
        auto validIPv4 = [&]() {
            stringstream ss(s);
            string part;
            int cnt = 0;

            while (getline(ss, part, '.')) {
                cnt++;

                if (cnt > 4 || part.empty() || part.size() > 3) {
                    return false;
                }

                if (part.size() > 1 && part[0] == '0') {
                    return false;
                }

                int x = 0;
                for (char ch : part) {
                    if (!isdigit(ch)) {
                        return false;
                    }
                    x = x * 10 + ch - '0';
                }

                if (x > 255) {
                    return false;
                }
            }

            return cnt == 4 && s.back() != '.';
        };

        auto validIPv6 = [&]() {
            stringstream ss(s);
            string part;
            int cnt = 0;

            while (getline(ss, part, ':')) {
                cnt++;

                if (cnt > 8 || part.empty() || part.size() > 4) {
                    return false;
                }

                for (char ch : part) {
                    if (!isxdigit(ch)) {
                        return false;
                    }
                }
            }

            return cnt == 8 && s.back() != ':';
        };

        if (s.find('.') != string::npos) {
            return validIPv4() ? "IPv4" : "Neither";
        }

        if (s.find(':') != string::npos) {
            return validIPv6() ? "IPv6" : "Neither";
        }

        return "Neither";
    }

}

// /* ========================================================= 
//    Problem 469: Convex Polygon
//    ========================================================= */

// namespace p469 {

//     bool isConvex(vector<vector<int>>& points) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 470: Implement Rand10() Using Rand7()
   ========================================================= */

namespace p470 {

    int rand10() {
        while (true) {
            int x = (rand7() - 1) * 7 + rand7();

            if (x <= 40) {
                return (x - 1) % 10 + 1;
            }
        }
    }

}
