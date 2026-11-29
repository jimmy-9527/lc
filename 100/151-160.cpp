#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 151–160  
   ========================================================= */

/* 151. Reverse Words in a String
   152. Maximum Product Subarray
   153. Find Minimum in Rotated Sorted Array
   154. Find Minimum in Rotated Sorted Array II
   155. Min Stack
   156. Binary Tree Upside Down
   157. Read N Characters Given Read4
   158. Read N Characters Given Read4 II
   159. Longest Substring with At Most Two Distinct Characters
   160. Intersection of Two Linked Lists */

/* ========================================================= 
   Problem 151: Reverse Words in a String
   ========================================================= */

namespace p151 {

    string reverseWords(string s) {
        ranges::reverse(s);
        int n = s.size();
        string ans = "";
        int i = 0;
        while (i < n) {
            while (i < n && s[i] == ' ') {
                i++;
            }

            if (i == n) {
                break;
            }

            int left = i;
            while (i < n && s[i] != ' ') {
                i++;
            }
            string str = s.substr(left, i - left);
            ranges::reverse(str);
            ans += str + " ";
        }
        if (ans.size()) {
            ans.pop_back();
        }

        return ans;
    }

}

/* ========================================================= 
   Problem 152: Maximum Product Subarray
   ========================================================= */

namespace p152 {

    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        int max_v = nums[0];
        int min_v = nums[0];
        int ans = nums[0];
        for (int i = 1; i < n; i++) {
            int x = nums[i];
            int mx = max({x, max_v * x, min_v * x});
            int mn = min({x, max_v * x, min_v * x});

            max_v = mx;
            min_v = mn;
            ans = max(ans, max_v);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 153: Find Minimum in Rotated Sorted Array
   ========================================================= */

namespace p153 {

    int findMin(vector<int>& nums) {
        int n = nums.size();
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r) / 2;
            if (nums[mid] < nums[r]) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return nums[l];
    }

}

/* ========================================================= 
   Problem 154: Find Minimum in Rotated Sorted Array II
   ========================================================= */

namespace p154 {

    int findMin(vector<int>& nums) {
        int n = nums.size();
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r) / 2;
            if (nums[mid] < nums[r]) {
                r = mid;
            } else if (nums[mid] > nums[r]) {
                l = mid + 1;
            } else {
                r--;
            }
        }
        return nums[l];
    }

}

/* ========================================================= 
   Problem 155: Min Stack
   ========================================================= */

namespace p155 {

    class MinStack {
    public:
        stack<int> stk;
        stack<int> min_stk;

        MinStack() {
        }
        
        void push(int x) {
            stk.push(x);
            if (min_stk.size()) {
                min_stk.push(min(min_stk.top(), x));
            } else {
                min_stk.push(x);
            }
        }
        
        void pop() {
            stk.pop();
            min_stk.pop();
        }
        
        int top() {
            return stk.top();
        }
        
        int getMin() {
            return min_stk.top();
        }
    };

}

// /* ========================================================= 
//    Problem 156: Binary Tree Upside Down
//    ========================================================= */

// namespace p156 {

//     TreeNode* upsideDownBinaryTree(TreeNode* root) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 157: Read N Characters Given Read4
//    ========================================================= */

// namespace p157 {

//     int read(char* buf, int n) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 158: Read N Characters Given Read4 II
//    ========================================================= */

// namespace p158 {

//     int read(char* buf, int n) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 159: Longest Substring with At Most Two Distinct Characters
//    ========================================================= */

// namespace p159 {

//     int lengthOfLongestSubstringTwoDistinct(string s) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 160: Intersection of Two Linked Lists
   ========================================================= */

namespace p160 {

    ListNode *getIntersectionNode(ListNode *l1, ListNode *l2) {
        int m = 0;
        ListNode* cur = l1;
        while (cur) {
            m++;
            cur = cur->next;
        }

        int n = 0;
        cur = l2;
        while (cur) {
            n++;
            cur = cur->next;
        }

        while (m > n) {
            l1 = l1->next;
            m--;
        }
        while (n > m) {
            l2 = l2->next;
            n--;
        }

        while (l1 != l2) {
            l1 = l1->next;
            l2 = l2->next;
        }

        return l1;
    }

}
