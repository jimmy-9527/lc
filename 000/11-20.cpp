#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 011–020  
   ========================================================= */

/* 11. Container With Most Water
   12. Integer to Roman
   13. Roman to Integer
   14. Longest Common Prefix
   15. 3Sum
   16. 3Sum Closest
   17. Letter Combinations of a Phone Number
   18. 4Sum
   19. Remove Nth Node From End of List
   20. Valid Parentheses */

/* ========================================================= 
   Problem 11: Container With Most Water
   ========================================================= */

namespace p11 {

    int maxArea(vector<int>& a) {
        int i = 0, j = a.size() - 1;
        int ans = 0;
        while (i < j) {
            ans = max(ans, min(a[i], a[j]) * (j - i));
            if (a[i] < a[j]) {
                i++;
            } else {
                j--;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 12: Integer to Roman
   ========================================================= */

namespace p12 {

    string intToRoman(int x) {
        vector<string> strs = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
        vector<int> nums =   {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
        string ans = "";
        for (int i = 0; i < nums.size(); i++) {
            int d = nums[i];
            string str = strs[i];
            if (x >= d) {
                int cnt = x / d;
                for (int j = 0; j < cnt; j++) {
                    ans += str;
                }
                x %= d;
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 13: Roman to Integer
   ========================================================= */

namespace p13 {

    int romanToInt(string s) {
        unordered_map<char, int> mp{{'I', 1}, {'V', 5}, {'X', 10}, {'L', 50}, {'C', 100}, {'D', 500}, {'M', 1000}};
        int ans = 0;
        int n = s.size();
        for (int i = 0; i < n; i++) {
            if (i != n - 1 && mp[s[i]] < mp[s[i + 1]]) {
                ans -= mp[s[i]];
            } else {
                ans += mp[s[i]];
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 14: Longest Common Prefix
   ========================================================= */

namespace p14 {

    string longestCommonPrefix(vector<string>& strs) {
        int n = strs.size();
        string str0 = strs[0];
        for (int j = 0; j < str0.size(); j++) {
            char ch = str0[j];
            for (int i = 1; i < n; i++) {
                if (strs[i].size() == j || strs[i][j] != ch) {
                    return str0.substr(0, j);
                }
            }
        }
        return str0;
    }

}

/* ========================================================= 
   Problem 15: 3Sum
   ========================================================= */

namespace p15 {

    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        int n = nums.size();
        for (int i = 0; i < n - 2; i++) {
            if (i && nums[i - 1] == nums[i]) {
                continue;
            }
            int j = i + 1, k = n - 1;
            while (j < k) {
                int sum = nums[i] + nums[j] + nums[k];
                if (sum == 0) {
                    ans.push_back({nums[i], nums[j], nums[k]});
                }
                
                if (sum <= 0) {
                    j++;
                    while (j < k && nums[j - 1] == nums[j]) {
                        j++;
                    }
                } else {
                    k--;
                    while (j < k && nums[k] == nums[k + 1]) {
                        k--;
                    }
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 16: 3Sum Closest
   ========================================================= */

namespace p16 {

    int threeSumClosest(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int ans = nums[0] + nums[1] + nums[2];
        for (int i = 0; i < n; i++) {
            if (i && nums[i] == nums[i - 1]) {
                continue;
            }
            int j = i + 1, k = n - 1;
            while (j < k) {
                int sum = nums[i] + nums[j] + nums[k];
                if (abs(sum - target) < abs(ans - target)) {
                    ans = sum;
                }
                if (sum <= target) {
                    j++;
                    // while (j < k && nums[j - 1] == nums[j]) {
                    //     j++;
                    // }
                } else {
                    k--;
                    // while (j < k && nums[k] == nums[k + 1]) {
                    //     k--;
                    // }
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 17: Letter Combinations of a Phone Number
   ========================================================= */

namespace p17 {

    vector<string> letterCombinations(string str) {
        vector<string> dict{"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        int n = str.size();
        vector<string> ans;
        string path(n, ' ');
        function<void(int)> dfs = [&](int i) {
            if (i == n) {
                ans.push_back(path);
                return;
            }

            int c = str[i] - '0';
            string str = dict[c];
            for (char ch : str) {
                path[i] = ch;
                dfs(i + 1);
            }
        };

        dfs(0);
        return ans;
    }

}

/* ========================================================= 
   Problem 18: 4Sum
   ========================================================= */

namespace p18 {

    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            if (i && nums[i - 1] == nums[i]) {
                continue;
            }
            for (int j = i + 1; j < n; j++) {
                if (j > i + 1 && nums[j - 1] == nums[j]) {
                    continue;
                }

                int k1 = j + 1, k2 = n - 1;
                while (k1 < k2) {
                    long sum = 0LL + nums[i] + nums[j] + nums[k1] + nums[k2];
                    if (sum == target) {
                        ans.push_back({nums[i], nums[j], nums[k1], nums[k2]});
                    }
                    
                    if (sum <= target) {
                        k1++;
                        while (k1 < k2 && nums[k1 - 1] == nums[k1]) {
                            k1++;
                        }
                    } else {
                        k2--;
                        while (k1 < k2 && nums[k2] == nums[k2 + 1]) {
                            k2--;
                        }
                    }
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 19: Remove Nth Node From End of List
   ========================================================= */

namespace p19 {

    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy = ListNode(-1, head);
        ListNode* left = &dummy;
        ListNode* right = left;
        while (n--) {
            right = right->next;
        }
        
        while (right->next) {
            right = right->next;
            left = left->next;
        }
        ListNode* nxt = left->next;
        left->next = left->next->next;
        delete nxt;
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 20: Valid Parentheses
   ========================================================= */

namespace p20 {

    bool isValid(string s) {
        unordered_map<char, char> mp{{'(', ')'}, {'[', ']'}, {'{', '}'}};
        stack<char> stk;
        for (char ch : s) {
            if (mp.contains(ch)) {
                stk.push(ch);
            } else {
                if (stk.empty() || mp[stk.top()] != ch) {
                    return false;
                }
                stk.pop();
            }
        }
        return stk.empty();
    }

}
