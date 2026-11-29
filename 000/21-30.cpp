#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 021–030  
   ========================================================= */

/* 21. Merge Two Sorted Lists
   22. Generate Parentheses
   23. Merge k Sorted Lists
   24. Swap Nodes in Pairs
   25. Reverse Nodes in k-Group
   26. Remove Duplicates from Sorted Array
   27. Remove Element
   28. Find the Index of the First Occurrence in a String
   29. Divide Two Integers
   30. Substring with Concatenation of All Words */

/* ========================================================= 
   Problem 21: Merge Two Sorted Lists
   ========================================================= */

namespace p21 {

    ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
        ListNode dummy = ListNode(-1);
        ListNode* cur = &dummy;
        while (l1 && l2) {
            if (l1->val < l2->val) {
                cur->next = l1;
                l1 = l1->next;
            } else {
                cur->next = l2;
                l2 = l2->next;
            }

            cur = cur->next;
        }
        if (l1) {
            cur->next = l1;
        }
        if (l2) {
            cur->next = l2;
        }
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 22: Generate Parentheses
   ========================================================= */

namespace p22 {

    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        string path(n * 2, 0);
        function<void(int, int)> dfs = [&](int left, int right) {
            if (right == n) {
                ans.push_back(path);
                return;
            }
            if (left < n) {
                path[left + right] ='(';
                dfs(left + 1, right);
            }
            if (left > right) {
                path[left + right] =')';
                dfs(left, right + 1);
            }
        };
        dfs(0, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 23: Merge k Sorted Lists
   ========================================================= */

namespace p23 {

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto cmp = [](ListNode* node1, ListNode* node2) {
            return node1->val > node2->val;
        };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq;
        for (ListNode* l : lists) {
            if (l) {
                pq.push(l);
            }
        }

        ListNode dummy = ListNode(-1);
        ListNode* cur = &dummy;
        while (pq.size()) {
            ListNode* t = pq.top();
            pq.pop();

            if (t->next) {
                pq.push(t->next);
            }
            cur->next = t;
            cur = cur->next;
        }
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 24: Swap Nodes in Pairs
   ========================================================= */

namespace p24 {

    ListNode* swapPairs(ListNode* head) {
        ListNode dummy = ListNode(-1, head);
        ListNode* cur = &dummy;
        while (cur->next && cur->next->next) {
            ListNode* p1 = cur->next;
            ListNode* p2 = p1->next;

            ListNode* nxt = p2->next;
            cur->next = p2;
            p2->next = p1;
            p1->next = nxt;

            cur = p1;
        }
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 25: Reverse Nodes in k-Group
   ========================================================= */

namespace p25 {

    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy = ListNode(-1, head);
        ListNode* cur = &dummy;

        while (true) {
            bool has_k = true;
            ListNode* kth = cur;
            for (int i = 0; i < k; i++) {
                if (!kth->next) {
                    has_k = false;
                    break;
                }
                kth = kth->next;
            }

            if (!has_k) {
                break;
            }

            ListNode* kth_nxt = kth->next;
            ListNode* p = cur->next;
            ListNode* pp = kth_nxt;
            while (p != kth_nxt) {
                ListNode* nxt = p->next;
                p->next = pp;
                pp = p;
                p = nxt;
            }

            ListNode* nxt = cur->next;
            cur->next = kth;
            nxt->next = kth_nxt;

            cur = nxt;
        }
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 26: Remove Duplicates from Sorted Array
   ========================================================= */

namespace p26 {

    int removeDuplicates(vector<int>& nums) {
        int n = nums.size();
        int k = 1;
        for (int i = 1; i < n; i++) {
            if (nums[i] != nums[i - 1]) {
                nums[k] = nums[i];
                k++; 
            }
        }
        return k;
    }

}

/* ========================================================= 
   Problem 27: Remove Element
   ========================================================= */

namespace p27 {

    int removeElement(vector<int>& nums, int x) {
        int n = nums.size();
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] != x) {
                nums[k] = nums[i];
                k++;
            }
        }
        return k;
    }

}

/* ========================================================= 
   Problem 28: Find the Index of the First Occurrence in a String
   ========================================================= */

namespace p28 {

    int strStr(string s, string p) {
        int n = s.size();
        int m = p.size();
        for (int i = 0; i <= n - m; i++) {
            int j = 0;
            while (j < m && s[i + j] == p[j]) {
                j++;
            }
            if (j == m) {
                return i;
            }
        }
        return -1;
    }

}

/* ========================================================= 
   Problem 29: Divide Two Integers
   ========================================================= */

namespace p29 {

    int divide(int x, int y) {
        long a = x;
        long b =y;
        int sign = (a > 0 && b < 0) || (a < 0 && b > 0) ? -1 : 1;
        if (a < 0) {
            a = -a;
        }
        if (b < 0) {
            b = -b;
        }

        long ans = 0;
        while (a >= b) {
            long q = 1;
            long c = b;
            while (c << 1 <= a) {
                c <<= 1;
                q <<= 1;
            }
            a -= c;
            ans += q;
        }
        
        ans = sign == 1 ? ans : -ans;
        if (ans > INT_MAX) {
            return INT_MAX;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 30: Substring with Concatenation of All Words
   ========================================================= */

namespace p30 {

    vector<int> findSubstring(string s, vector<string>& words) {
        int n = s.size();
        int len = words[0].size();

        unordered_map<string, int> cp;
        for (string word : words) {
            cp[word]++;
        }

        vector<int> ans;
        for (int k = 0; k < len; k++) {
            unordered_map<string, int> mp(cp);
            int cnt = mp.size();

            int i = k;
            for (int j = k; j < n; j += len) {
                string word = s.substr(j, len);
                if (!mp.contains(word)) {
                    mp = cp;
                    cnt = mp.size();
                    i = j + len;
                    continue;
                }

                mp[word]--;
                if (mp[word] == 0) {
                    cnt--;
                }

                // while (mp[s.substr(i, len)] < 0) {
                //     mp[s.substr(i, len)]++;
                //     i += len;
                // }

                // if (j + len - i == len * words.size() && cnt == 0) {  // both are needed
                //     ans.push_back(i);
                // }

                while (mp[word] < 0) {
                    string word2 = s.substr(i, len);
                    if (mp[word2] == 0) {
                        cnt++;
                    }
                    mp[word2]++;
                    i += len;
                }

                if (cnt == 0) {
                    ans.push_back(i);
                }
            }
        }
        return ans;
    }

}
