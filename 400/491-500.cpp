#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 491–500  
   ========================================================= */

/* 491. Increasing Subsequences
   492. Construct the Rectangle
   493. Reverse Pairs
   494. Target Sum
   495. Teemo Attacking
   496. Next Greater Element I
   497. Random Point in Non-overlapping Rectangles
   498. Diagonal Traverse
   499. The Maze III
   500. Keyboard Row */

/* ========================================================= 
   Problem 491: Increasing Subsequences
   ========================================================= */

namespace p491 {

    vector<vector<int>> findSubsequences(vector<int>& nums) {
        vector<vector<int>> ans;
        int n = nums.size();
        vector<int> path;
        function<void(int)> dfs = [&](int u) {
            if (path.size() >= 2) {
                ans.push_back(path);
            }

            unordered_set<int> st;
            for (int i = u; i < n; i++) {
                
                if (st.contains(nums[i])) {
                    continue;
                }
                st.insert(nums[i]);
                
                if (path.empty() || path.back() <= nums[i]) {
                    path.push_back(nums[i]);
                    dfs(i + 1);
                    path.pop_back();
                }
            }
        };

        dfs(0);
        return ans;
    }

}

/* ========================================================= 
   Problem 492: Construct the Rectangle
   ========================================================= */

namespace p492 {

    vector<int> constructRectangle(int area) {
        for (int w = sqrt(area); w >= 1; w--) {
            if (area % w == 0) {
                return {area / w, w};
            }
        }
        return {};
    }

}

/* ========================================================= 
   Problem 493: Reverse Pairs
   ========================================================= */

namespace p493 {

    int reversePairs(vector<int>& nums) {
        vector<int> b;
        for (int x : nums) {
            b.push_back(x);
        }
        ranges::sort(b);
        b.erase(unique(b.begin(), b.end()), b.end());
        auto get = [&](double x) {
            return lower_bound(b.begin(), b.end(), x) - b.begin();
        };

        int n = b.size();
        vector<int> tr(n + 1);
        auto query = [&](int idx) {
            int sum = 0;
            for (int i = idx; i > 0; i -= (i & -i)) {
                sum += tr[i];
            }
            return sum;
        };
        auto update = [&](int idx, int diff) {
            for (int i = idx; i <= n; i += (i & -i)) {
                tr[i] += diff;
            }
        };

        int ans = 0;
        for (int i = nums.size() - 1; i >= 0; i--) {
            int x = nums[i];
            int idx = get(x / 2.0);
            ans += query(idx);
            idx = get(x);
            update(idx + 1, 1);
        }

        return ans;
    }

    int reversePairs_v2(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        function<void(int, int)> merge = [&](int l, int r) {
            if (l >= r) {
                return;
            }
            int mid = (l + r) / 2;
            merge(l, mid);
            merge(mid + 1, r);

            vector<int> cp;
            int j = mid + 1;
            int j2 = mid + 1;
            for (int i = l; i <= mid; i++) {
                while (j <= r && nums[idx[i]] > nums[idx[j]]) {
                    cp.push_back(idx[j]);
                    j++;
                }
                cp.push_back(idx[i]);

                while (j2 <= r && nums[idx[i]] > nums[idx[j2]] * 2LL) {
                    j2++;
                }
                ans += j2 - mid - 1;
            }
            while (j <= r) {
                cp.push_back(idx[j]);
                j++;
            }
            for (int i = l; i <= r; i++) {
                idx[i] = cp[i - l]; 
            }
        };

        merge(0, n - 1);
        return ans;
    }

}

/* ========================================================= 
   Problem 494: Target Sum
   ========================================================= */

namespace p494 {

    int findTargetSumWays(vector<int>& nums, int target) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        int m = total - target;
        if (m < 0 || m % 2) {
            return 0;
        }
        m /= 2;
        vector<int> f(m + 1);
        f[0] = 1;
        for (int x : nums) {
            for (int i = m; i >= x; i--) {
                f[i] += f[i - x];
            }
        }
        return f[m];
    }

}

/* ========================================================= 
   Problem 495: Teemo Attacking
   ========================================================= */

namespace p495 {

    int findPoisonedDuration(vector<int>& a, int d) {
        int ans = d;
        int r = a[0] + d - 1;
        int n = a.size();
        for (int i = 1; i < n; i++) {
            int x = a[i];
            if (r < x) {
                ans += d;
            } else {
                ans += d - (r - x + 1);
            }
            r = x + d - 1;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 496: Next Greater Element I
   ========================================================= */

namespace p496 {

    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        int n = nums2.size();
        vector<int> g(n, -1);
        stack<int> stk;
        for (int i = n - 1; i >= 0; i--) {
            int x = nums2[i];
            while (stk.size() && x >= nums2[stk.top()]) {
                stk.pop();
            }
            if (stk.size()) {
                g[i] = nums2[stk.top()];
            }
            stk.push(i);
        }
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[nums2[i]] = g[i];
        }

        int m = nums1.size();
        vector<int> ans(m);
        for (int i = 0; i < m; i++) {
            int x = nums1[i];
            ans[i] = mp[x];
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 497: Random Point in Non-overlapping Rectangles
   ========================================================= */

namespace p497 {

    class Solution {
    public:
        vector<vector<int>> rects;
        vector<int> a;
        vector<int> s;
        int n;
        int total = 0;
        Solution(vector<vector<int>>& rects) : rects(rects) {
            n = rects.size();
            s.resize(n + 1);
            for (int i = 0; i < n; i++) {
                auto& rect = rects[i];
                int x1 = rect[0], y1 = rect[1], x2 = rect[2], y2 = rect[3];
                int area = (x2 - x1 + 1) * (y2 - y1 + 1);
                a.push_back(area);
                s[i + 1] = s[i] + a[i];
            }
            total = s[n];
        }
        
        vector<int> pick() {
            int x = rand() % total + 1;
            int idx = lower_bound(s.begin(), s.end(), x) - s.begin();
            idx--;
            auto& rect = rects[idx];
            int x1 = rect[0], y1 = rect[1], x2 = rect[2], y2 = rect[3];
            int len1 = x2 - x1 + 1;
            int len2 = y2 - y1 + 1;
            int a = rand() % len1;
            int b = rand() % len2;
            return {x1 + a, y1 + b};
        }
    };

}

/* ========================================================= 
   Problem 498: Diagonal Traverse
   ========================================================= */

namespace p498 {

    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        vector<int> ans;
        for (int d = 0; d <= m + n - 2; d++) {
            int i = (d < n) ? 0 : d - (n - 1);
            int j = (d < n) ? d : n - 1;
            vector<int> line;
            while (i < m && j >= 0) {
                line.push_back(mat[i][j]);
                i++;
                j--;
            }
            if (d % 2 == 0) {
                reverse(line.begin(), line.end());
            }
            ans.insert(ans.end(), line.begin(), line.end());
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 499: The Maze III
//    ========================================================= */

// namespace p499 {

//     string findShortestWay(vector<vector<int>>& maze, vector<int>& ball, vector<int>& hole) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 500: Keyboard Row
   ========================================================= */

namespace p500 {

    vector<string> findWords(vector<string>& words) {
        unordered_map<char, int> mp;
        vector<string> dict{"qwertyuiop", "asdfghjkl", "zxcvbnm"};

        for (int i = 0; i < dict.size(); i++) {
            for (char ch : dict[i]) {
                mp[ch] = i;
            }
        }

        vector<string> ans;
        for (string& word : words) {
            int x = mp[tolower(word[0])];
            bool is_valid = true;

            for (int i = 1; i < word.size(); i++) {
                if (x != mp[tolower(word[i])]) {
                    is_valid = false;
                    break;
                }
            }

            if (is_valid) {
                ans.push_back(word);
            }
        }

        return ans;
    }

}
