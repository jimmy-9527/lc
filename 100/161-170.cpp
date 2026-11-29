#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 161–170  
   ========================================================= */

/* 161. One Edit Distance
   162. Find Peak Element
   163. Missing Ranges
   164. Maximum Gap
   165. Compare Version Numbers
   166. Fraction to Recurring Decimal
   167. Two Sum II - Input Array Is Sorted
   168. Excel Sheet Column Title
   169. Majority Element
   170. Two Sum III - Data Structure Design */

// /* ========================================================= 
//    Problem 161: One Edit Distance
//    ========================================================= */

// namespace p161 {

//     bool isOneEditDistance(string s, string t) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 162: Find Peak Element
   ========================================================= */

namespace p162 {

    int findPeakElement(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return 0;
        }
        if (nums[0] > nums[1]) {
            return 0;
        }
        if (nums[n - 2] < nums[n - 1]) {
            return n - 1;
        }
        int l = 1, r = n - 2;
        while (l < r) {
            int mid = (l + r) / 2;
            if (nums[mid - 1] < nums[mid] && nums[mid] > nums[mid + 1]) {
                return mid;
            } else if (nums[mid - 1] > nums[mid]) {  // by definition
                r = mid- 1;
            } else {
                l = mid + 1;
            }
        }
        return l;
    }

}

// /* ========================================================= 
//    Problem 163: Missing Ranges
//    ========================================================= */

// namespace p163 {

//     vector<vector<int>> findMissingRanges(vector<int>& nums, int lower, int upper) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 164: Maximum Gap
   ========================================================= */

namespace p164 {

    int maximumGap(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return 0;
        }
        int max_v = INT_MIN;
        int min_v = INT_MAX;
        for (int x : nums) {
            max_v = max(max_v, x);
            min_v = min(min_v, x);
        }

        int gap = (max_v - min_v + n - 2) / (n - 1);
        vector<pair<int, int>> a(n - 1, {INT_MAX, INT_MIN});
        for (int x : nums) {
            if (x == max_v || x == min_v) {
                continue;
            }
            int idx = (x - min_v) / gap;
            a[idx].first = min(a[idx].first, x);
            a[idx].second = max(a[idx].second, x);
        }

        int ans = 0;
        int r = min_v;
        for (auto [left, right] : a) {
            if (left == INT_MAX) {
                continue;
            }
            ans = max(ans, left - r);
            r = max(r, right);
        }
        ans = max(ans, max_v - r);
        return ans;
    }

}

/* ========================================================= 
   Problem 165: Compare Version Numbers
   ========================================================= */

namespace p165 {

    int compareVersion(string version1, string version2) {
        int m = version1.size();
        int n = version2.size();
        int i = 0, j = 0;
        while (i < m || j < n) {
            long x = 0, y = 0;

            while (i < m && version1[i] != '.') {
                x = x * 10 + version1[i] - '0';
                i++;
            }

            while (j < n && version2[j] != '.') {
                y = y * 10 + version2[j] - '0';
                j++;
            }

            if (x != y) {
                return x > y ? 1 : -1;
            }

            i++;  // if (i < m) i++;
            j++;  // if (j < n) j++;
        }
        return 0;
    }

}

/* ========================================================= 
   Problem 166: Fraction to Recurring Decimal
   ========================================================= */

namespace p166 {

    string fractionToDecimal(int x, int y) {
        long a = x, b = y;
        if (a % b == 0) {
            return to_string(a / b);
        }
        string ans;
        if ((a < 0) ^ (b < 0)) {
            ans.push_back('-');
        }

        if (a < 0) a = -a;
        if (b < 0) b = -b;

        ans += to_string(a / b);
        ans.push_back('.');
        
        a %= b;
        unordered_map<int, int> mp;
        while (a != 0 && !mp.contains(a)) {
            int x = a * 10 / b;
            mp[a] = ans.size();
            ans.push_back('0' + x);

            a = a * 10 % b;
        }
        if (a == 0) {
            return ans;
        }
        int idx = mp[a];
        ans.insert(ans.begin() + idx, '(');
        ans.push_back(')');
        return ans;
    }

}

/* ========================================================= 
   Problem 167: Two Sum II - Input Array Is Sorted
   ========================================================= */

namespace p167 {

    vector<int> twoSum(vector<int>& nums, int target) {
        int n = nums.size();
        int i = 0, j = n - 1;
        while (i < j) {
            int sum = nums[i] + nums[j];
            if (sum == target) {
                return {i + 1, j + 1};
            } else if (sum < target) {
                i++;
            } else {
                j--;
            }
        }
        return {-1, -1};
    }

}

/* ========================================================= 
   Problem 168: Excel Sheet Column Title
   ========================================================= */

namespace p168 {

    string convertToTitle(int x) {
        string ans = "";
        while (x) {
            int a = (x - 1) % 26;
            ans.push_back('A' + a);
            x = (x - a - 1) / 26;
        }
        ranges::reverse(ans);
        return ans;
    }

}

/* ========================================================= 
   Problem 169: Majority Element
   ========================================================= */

namespace p169 {

    int majorityElement(vector<int>& nums) {
        int n = nums.size();
        int ans = nums[0];
        int cnt = 1;
        for (int i = 1; i < n; i++) {
            int x = nums[i];
            if (ans == x) {
                cnt++;
            } else {
                cnt--;
                if (cnt == 0) {
                    ans = x;
                    cnt = 1;
                }
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 170: Two Sum III - Data Structure Design
//    ========================================================= */

// namespace p170 {

//     class TwoSum {
//     public:
//         void add(int number) {
//             // implementation
//         }

//         bool find(int value) {
//             // implementation
//         }
//     };

// }
