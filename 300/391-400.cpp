#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 391–400  
   ========================================================= */

/* 391. Perfect Rectangle
   392. Is Subsequence
   393. UTF-8 Validation
   394. Decode String
   395. Longest Substring with At Least K Repeating Characters
   396. Rotate Function
   397. Integer Replacement
   398. Random Pick Index
   399. Evaluate Division
   400. Nth Digit */

/* ========================================================= 
   Problem 391: Perfect Rectangle
   ========================================================= */

namespace p391 {

    bool isRectangleCover(vector<vector<int>>& rectangles) {
        long long area = 0;
        map<pair<int, int>, int> mp;

        int x1_min = INT_MAX, y1_min = INT_MAX;
        int x2_max = INT_MIN, y2_max = INT_MIN;

        for (auto& rec : rectangles) {
            int x1 = rec[0], y1 = rec[1];
            int x2 = rec[2], y2 = rec[3];

            x1_min = min(x1_min, x1);
            y1_min = min(y1_min, y1);
            x2_max = max(x2_max, x2);
            y2_max = max(y2_max, y2);

            area += 1LL * (x2 - x1) * (y2 - y1);

            mp[{x1, y1}]++;
            mp[{x1, y2}]++;
            mp[{x2, y1}]++;
            mp[{x2, y2}]++;
        }

        if (area != 1LL * (x2_max - x1_min) * (y2_max - y1_min)) {
            return false;
        }

        int cnt = 0;
        for (auto& [p, c] : mp) {
            if (c == 2 || c == 4) {
                continue;
            }

            int x = p.first, y = p.second;
            if (c != 1 ||
                (x != x1_min && x != x2_max) ||
                (y != y1_min && y != y2_max)) {
                return false;
            }

            cnt++;
        }

        return cnt == 4;
    }

}

/* ========================================================= 
   Problem 392: Is Subsequence
   ========================================================= */

namespace p392 {

    bool isSubsequence(string s, string t) {
        int n = t.size();
        int i = 0;
        for (char ch : s) {
            while (i < n && t[i] != ch) {
                i++;
            }
            if (i == n) {
                return false;
            }
            if (t[i] != ch) {
                return false;
            }
            i++;
        }
        return true;
    }

}

/* ========================================================= 
   Problem 393: UTF-8 Validation
   ========================================================= */

namespace p393 {

    bool validUtf8(vector<int>& data) {
        function<int(int)> count_ones = [](int x) {
            int cnt = 0;
            int mask = 1 << 7;
            for (int i = 0; i < 5; i++) {
                if (x & mask) {
                    cnt++;
                } else {
                    break;
                }
                mask >>= 1;
            }
            return cnt;
        };
        int n = data.size();
        int i = 0;
        while (i < n) {
            int cnt = count_ones(data[i]);
            if (cnt == 1 || cnt > 4) {
                return false;
            } else if (cnt == 0) {
                i++;
            } else {
                i++;
                while (--cnt) {
                    int x = data[i];
                    if (i == n) {
                        return false;
                    }
                    if (x >> 6 != 2) {
                        return false;
                    }
                    i++;
                }
            }
        }
        return true;
    }

}

/* ========================================================= 
   Problem 394: Decode String
   ========================================================= */

namespace p394 {

    string decodeString(string s) {
        int n = s.size();
        int i = 0;
        while (i < n && isalpha(s[i])) {
            i++;
        }
        if (i != 0) {
            if (i == n) {
                return s;
            }
            return s.substr(0, i) + decodeString(s.substr(i));
        }

        while (i < n && isdigit(s[i])) {
            i++;
        }
        if (i == n) {
            return s;
        }
        int x = stoi(s.substr(0, i));
        int cnt = 0;
        int left = i;
        while (i < n) {
            if (s[i] == '[') {
                cnt++;
            } else if (s[i] == ']') {
                cnt--;
            }
            i++;
            if (cnt == 0) {
                break;
            }
        }
        string temp = decodeString(s.substr(left + 1, i - left - 2));
        string res;
        while (x--) {
            res += temp;
        }
        return res + decodeString(s.substr(i));
    }

}

/* ========================================================= 
   Problem 395: Longest Substring with At Least K Repeating Characters
   ========================================================= */

namespace p395 {

    int longestSubstring(string s, int k) {
        int n = s.size();
        int ans = 0;
        for (int t = 1; t <= 26; t++) {
            unordered_map<char, int> mp;
            int cnt1 = 0, cnt2 = 0;
            int i = 0;
            for (int j = 0; j < n; j++) {
                char ch = s[j];
                mp[ch]++;
                if (mp[ch] == 1) {
                    cnt1++;
                }
                if (mp[ch] == k) {
                    cnt2++;
                }

                while (cnt1 > t) {
                    mp[s[i]]--;
                    if (mp[s[i]] == k - 1) {
                        cnt2--;
                    }
                    if (mp[s[i]] == 0) {
                        cnt1--;
                    }
                    i++;
                }

                if (cnt1 == cnt2) {
                    ans = max(ans, j - i + 1);
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 396: Rotate Function
   ========================================================= */

namespace p396 {

    int maxRotateFunction(vector<int>& nums) {
        long ans = 0;
        long s = 0;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            ans += i * nums[i];
            s += nums[i];
        }
        long pre = ans;
        for (int i = 1; i < n; i++) {
            long cur = pre + s - n * nums[n - i];
            ans = max(ans, cur);
            pre = cur;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 397: Integer Replacement
   ========================================================= */

namespace p397 {

    int integerReplacement(int n) {
        unordered_map<long, int> f;
        function<int(long)> dfs = [&](long x) {
            if (f.contains(x)) {
                return f[x];
            }

            if (x == 1) {
                return f[x] = 0;
            }
            if (x % 2 == 0) {
                return f[x] = dfs(x / 2) + 1;
            }
            return f[x] = min(dfs(x - 1), dfs(x + 1)) + 1;
        };
        return dfs(n);
    }

}

/* ========================================================= 
   Problem 398: Random Pick Index
   ========================================================= */

namespace p398 {

    class Solution {
    public:
        unordered_map<int, vector<int>> mp;
        Solution(vector<int>& nums) {
            for (int i = 0; i < nums.size(); i++) {
                mp[nums[i]].push_back(i);
            }
        }
        
        int pick(int x) {
            vector<int>& a = mp[x];
            return a[rand() % a.size()];
        }
    };

}

/* ========================================================= 
   Problem 399: Evaluate Division
   ========================================================= */

namespace p399 {

    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        unordered_map<string, unordered_map<string, double>> g;
        int m = equations.size();
        for (int i = 0; i < m; i++) {
            string u = equations[i][0];
            string v = equations[i][1];
            double w = values[i];
            g[u][v] = w;
            g[v][u] = 1.0 / w;
        }

        unordered_set<string> visited;
        function<double(const string&, const string&)> dfs = [&](const string& u, const string& target) {
            if (u == target) {
                return 1.0;
            }
            for (auto& [v, w] : g[u]) {
                if (visited.contains(v)) {
                    continue;
                }
                visited.insert(v);

                double res = dfs(v, target);
                if (res >= 0) {
                    return res * w;
                }
            }
            return -1.0;
        };

        vector<double> ans;
        for (auto& query : queries) {
            string u = query[0];
            string v = query[1];
            if (!g.contains(u) || !g.contains(v)) {
                ans.push_back(-1.0);
            } else {
                visited.clear();
                visited.insert(u);
                ans.push_back(dfs(u, v));
            }
        }

        return ans;
    }

}

/* ========================================================= 
   Problem 400: Nth Digit
   ========================================================= */

namespace p400 {

    int findNthDigit(int n) {
        if (n < 10) {
            return n;
        }
        int len = 1;
        int cnt = 9;
        while (n > 1LL * len * cnt) {
            n -= len * cnt;
            len++;
            cnt *= 10;
        }
        int base = cnt / 9 - 1;
        int x = base + (n + len - 1) / len;
        int d = (n - 1) % len;
        vector<int> a;
        while (x) {
            a.push_back(x % 10);
            x /= 10;
        }
        reverse(a.begin(), a.end());
        return a[d];
    }

}
