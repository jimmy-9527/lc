#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 471–480  
   ========================================================= */

/* 471. Encode String with Shortest Length
   472. Concatenated Words
   473. Matchsticks to Square
   474. Ones and Zeroes
   475. Heaters
   476. Number Complement
   477. Total Hamming Distance
   478. Generate Random Point in a Circle
   479. Largest Palindrome Product
   480. Sliding Window Median */

// /* ========================================================= 
//    Problem 471: Encode String with Shortest Length
//    ========================================================= */

// namespace p471 {

//     string encode(string s) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 472: Concatenated Words
   ========================================================= */

namespace p472 {

    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        vector<string> ans;
        unordered_set<string> s(words.begin(), words.end());

        function<bool(const string&)> is_valid = [&](const string& word) {
            int n = word.size();
            s.erase(word);

            vector<int> f(n + 1);
            f[0] = 1;

            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= i; j++) {
                    if (!f[j - 1]) {
                        continue;
                    }

                    string str = word.substr(j - 1, i - j + 1);
                    if (s.contains(str)) {
                        f[i] = 1;
                        break;
                    }
                }
            }

            s.insert(word);
            return f[n];
        };

        for (const string& word : words) {
            if (is_valid(word)) {
                ans.push_back(word);
            }
        }

        return ans;
    }

}

/* ========================================================= 
   Problem 473: Matchsticks to Square
   ========================================================= */

namespace p473 {

    bool makesquare(vector<int>& a) {
        int n = a.size();
        int total = accumulate(a.begin(), a.end(), 0);
        if (total % 4) {
            return false;
        }
        total /= 4;

        sort(a.rbegin(), a.rend());
        if (a[0] > total) {
            return false;
        }

        vector<int> f(1 << n, -1);
        function<int(int, int)> dfs = [&](int state, int sum) {
            if (state == (1 << n) - 1) {
                return f[state] = 1;
            }
            if (f[state] != -1) {
                return f[state];
            }
            for (int i = 0; i < n; i++) {
                if (state >> i & 1) {
                    continue;
                }
                int x = a[i];
                int next = sum + x;
                if (next <= total) {

                    if (next == total) {
                        next = 0;
                    }
                    if (dfs(state | 1 << i, next)) {
                        return f[state] = 1;
                    }
                }
            }
            return f[state] = 0;
        };

        return dfs(0, 0);
    }

}

/* ========================================================= 
   Problem 474: Ones and Zeroes
   ========================================================= */

namespace p474 {

    int findMaxForm(vector<string>& strs, int m, int n) {
        vector<vector<int>> f(m + 1, vector<int>(n + 1));
        for (string& str : strs) {
            int cnt0 = 0, cnt1 = 0;
            for (char ch : str) {
                if (ch == '0') {
                    cnt0++;
                } else {
                    cnt1++;
                }
            }
            for (int i = m; i >= cnt0; i--) {
                for (int j = n; j >= cnt1; j--) {
                    f[i][j] = max(f[i][j], f[i - cnt0][j - cnt1] + 1);
                }
            }
        }
        return f[m][n];
    }

}

/* ========================================================= 
   Problem 475: Heaters
   ========================================================= */

namespace p475 {

    int findRadius(vector<int>& houses, vector<int>& a) {
        ranges::sort(houses);
        ranges::sort(a);
        int n = a.size();
        int ans = 0;
        for (int h : houses) {
            int idx = lower_bound(a.begin(), a.end(), h) - a.begin();
            int res = INT_MAX;
            if (idx != n) {
                res = min(res, a[idx] - h);    
            }
            if (idx != 0) {
                res = min(res, h - a[idx - 1]);
            }
            ans = max(ans, res);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 476: Number Complement
   ========================================================= */

namespace p476 {

    int findComplement(int x) {
        int mask = 1;
        while (mask < x) {
            mask = mask << 1 | 1;
        }
        return x ^ mask;
    }

}

/* ========================================================= 
   Problem 477: Total Hamming Distance
   ========================================================= */

namespace p477 {

    int totalHammingDistance(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;
        for (int i = 30; i >= 0; i--) {
            int cnt0 = 0;
            for (int x : nums) {
                if ((x >> i & 1) == 0) {
                    cnt0++;
                }
            }
            int cnt1 = n - cnt0;
            ans += cnt0 * cnt1;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 478: Generate Random Point in a Circle
   ========================================================= */

namespace p478 {

    class Solution {
    public:
        double r0, x0, y0;
        Solution(double radius, double x_center, double y_center) {
            r0 = radius;
            x0 = x_center;
            y0 = y_center;
        }
        
        vector<double> randPoint() {
            double rand1 = (double)rand() / RAND_MAX;
            double rand2 = (double)rand() / RAND_MAX;
            double r = r0 * sqrt(rand1);
            double theta = 2 * M_PI * rand2;
            return {x0 + r * cos(theta), y0 + r * sin(theta)};
        }
    };

}

/* ========================================================= 
   Problem 479: Largest Palindrome Product
   ========================================================= */

namespace p479 {

    int largestPalindrome(int n) {
        if (n == 1) {
            return 9;
        }
        int mx = pow(10, n) - 1;
        int mn = pow(10, n - 1);
        for (int x = mx; x >= mn; x--) {
            string s = to_string(x);
            string t(s);
            reverse(t.begin(), t.end());
            long p = stoll(s + t);
            for (int a = mx; 1LL * a * a >= p; a--) {
                if (p % a == 0) {
                    int b = p / a;
                    if (mn <= b && b <= mx) {
                        return p % 1337;
                    }
                }
            }
        }
        return -1;
    }

}

/* ========================================================= 
   Problem 480: Sliding Window Median
   ========================================================= */

namespace p480 {

    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        priority_queue<int> pq1;
        priority_queue<int, vector<int>, greater<int>> pq2;
        unordered_map<int, int> mp;
        int sz1 = 0, sz2 = 0;
        vector<double> ans;
        auto prune = [&](auto& pq) {
            while (pq.size() && mp[pq.top()] > 0) {
                mp[pq.top()]--;
                pq.pop();
            }
        };
        auto balance = [&]() {
            if (sz1 > sz2 + 1) {
                pq2.push(pq1.top());
                pq1.pop();
                sz1--;
                sz2++;
                prune(pq1);
            } else if (sz1 < sz2) {
                pq1.push(pq2.top());
                pq2.pop();
                sz1++;
                sz2--;
                prune(pq2);
            }
        };
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            if (pq1.empty() || x <= pq1.top()) {
                pq1.push(x);
                sz1++;
            } else {
                pq2.push(x);
                sz2++;
            }

            balance();

            if (i >= k) {
                int y = nums[i - k];
                mp[y]++;

                if (y <= pq1.top()) {
                    sz1--;
                    if (y == pq1.top()) {
                        prune(pq1);
                    }
                } else {
                    sz2--;
                    if (pq2.size() && y == pq2.top()) {
                        prune(pq2);
                    }
                }

                balance();
            }

            if (i >= k - 1) {
                prune(pq1);
                prune(pq2);
                if (k % 2) {
                    ans.push_back(pq1.top());
                } else {
                    ans.push_back(((double)pq1.top() + pq2.top()) / 2.0);
                }
            }
        }
        return ans;
    }

}
