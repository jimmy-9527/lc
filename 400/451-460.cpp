#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 451–460  
   ========================================================= */

/* 451. Sort Characters By Frequency
   452. Minimum Number of Arrows to Burst Balloons
   453. Minimum Moves to Equal Array Elements
   454. 4Sum II
   455. Assign Cookies
   456. 132 Pattern
   457. Circular Array Loop
   458. Poor Pigs
   459. Repeated Substring Pattern
   460. LFU Cache */

/* ========================================================= 
   Problem 451: Sort Characters By Frequency
   ========================================================= */

namespace p451 {

    string frequencySort(string s) {
        unordered_map<char, int> mp;
        for (char ch : s) {
            mp[ch]++;
        }
        ranges::sort(s, [&](char ch1, char ch2) {
            if (mp[ch1] == mp[ch2]) {
                return ch1 < ch2;
            }
            return mp[ch1] > mp[ch2];
        });
        return s;
    }

}

/* ========================================================= 
   Problem 452: Minimum Number of Arrows to Burst Balloons
   ========================================================= */

namespace p452 {

    int findMinArrowShots(vector<vector<int>>& intervals) {
        ranges::sort(intervals, [&](vector<int>& a, vector<int>& b) {
            return a[1] < b[1];
        });
        int n = intervals.size();
        int r = intervals[0][1];
        int cnt = 1;
        for (int i = 1; i < n; i++) {
            int x1 = intervals[i][0];
            int x2 = intervals[i][1];
            if (x1 <= r) {
                continue;
            } else {
                cnt++;
                r = x2;
            }
        }
        return cnt;
    }

}

/* ========================================================= 
   Problem 453: Minimum Moves to Equal Array Elements
   ========================================================= */

namespace p453 {

    int minMoves(vector<int>& nums) {
        int minv = *min_element(nums.begin(), nums.end());
        int ans = 0;
        for (int x : nums) {
            ans += x - minv;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 454: 4Sum II
   ========================================================= */

namespace p454 {

    int fourSumCount(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
        int n = nums1.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            int x1 = nums1[i];
            for (int j = 0; j < n; j++) {
                int x2 = nums2[j];
                mp[x1 + x2]++;
            }
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            int x3 = nums3[i];
            for (int j = 0; j < n; j++) {
                int x4 = nums4[j];
                int y = x3 + x4;
                if (mp.contains(-y)) {
                    ans += mp[-y];
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 455: Assign Cookies
   ========================================================= */

namespace p455 {

    int findContentChildren(vector<int>& g, vector<int>& s) {
        ranges::sort(g);
        ranges::sort(s);
        int n = s.size();
        int i = 0;
        int cnt = 0;
        for (int x : g) {
            while (i < n && s[i] < x) {
                i++;
            }
            if (i < n) {
                cnt++;
                i++;
            } else {
                break;
            }
        }
        return cnt;
    }

}

/* ========================================================= 
   Problem 456: 132 Pattern
   ========================================================= */

namespace p456 {

    bool find132pattern(vector<int>& nums) {
        int n = nums.size();
        stack<int> stk;
        int s2 = INT_MIN;
        for (int i = n - 1; i >= 0; i--) {
            int x = nums[i];
            if (x < s2) {
                return true;
            }
            while (stk.size() && x > stk.top()) {
                s2 = max(s2, stk.top());
                stk.pop();
            }
            stk.push(x);
        }
        return false;
    }

}

/* ========================================================= 
   Problem 457: Circular Array Loop
   ========================================================= */

namespace p457 {

    bool circularArrayLoop(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            int j = (i + x % n + n) % n;
            if (j == i || nums[j] * x < 0) {
                continue;
            }
            int cnt = 2;
            while (j != i) {
                cnt++;

                j = (j + nums[j] % n + n) % n;
                if (nums[j] * x < 0) {
                    break;
                }
                if (cnt > n) {
                    break;
                }
            }
            if (i == j) {
                return true;
            }
            
        }
        return false;
    }

}

/* ========================================================= 
   Problem 458: Poor Pigs
   ========================================================= */

namespace p458 {

    int poorPigs(int m, int minutesToDie, int minutesToTest) {
        int b = minutesToTest / minutesToDie + 1;
        return ceil(log(m) / log(b) - 1e-12);
    }

}

/* ========================================================= 
   Problem 459: Repeated Substring Pattern
   ========================================================= */

namespace p459 {

    bool repeatedSubstringPattern(string s) {
        int n = s.size();
        for (int len = 1; len <= n / 2; len++) {
            if (n % len) {
                continue;
            }
            string pattern = s.substr(0, len);
            int j = len;
            while (j < n) {
                string temp = s.substr(j, len);
                if (temp != pattern) {
                    break;
                }
                j += len;
            }
            if (j == n) {
                return true;
            }
        }
        return false;
    }

}

/* ========================================================= 
   Problem 460: LFU Cache
   ========================================================= */

namespace p460 {

    class LFUCache {
    public:
        int n = 0;
        int min_freq = 0;
        unordered_map<int, tuple<int, int, list<int>::iterator>> mp;
        unordered_map<int, list<int>> freq;
        LFUCache(int capacity) {
            n = capacity;
        }
        
        int get(int key) {
            if (!mp.contains(key)) {
                return -1;
            }
            auto& [value, cnt, it] = mp[key];
            freq[cnt].erase(it);
            if (freq[cnt].empty()) {
                freq.erase(cnt);
                if (cnt == min_freq) {
                    min_freq++;
                }
            }

            freq[cnt + 1].push_front(key);
            it = freq[cnt + 1].begin();
            cnt++;

            return value;
        }
        
        void put(int key, int value) {
            if (mp.contains(key)) {
                get<0>(mp[key]) = value;
                get(key);
                return;
            }
            if (mp.size() == n) {
                int del = freq[min_freq].back();
                freq[min_freq].pop_back();
                mp.erase(del);
            }
            freq[1].push_front(key);
            mp[key] = {value, 1, freq[1].begin()};
            min_freq = 1;
        }
    };

}
