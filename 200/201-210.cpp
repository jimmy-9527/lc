#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 201–210  
   ========================================================= */

/* 201. Bitwise AND of Numbers Range
   202. Happy Number
   203. Remove Linked List Elements
   204. Count Primes
   205. Isomorphic Strings
   206. Reverse Linked List
   207. Course Schedule
   208. Implement Trie (Prefix Tree)
   209. Minimum Size Subarray Sum
   210. Course Schedule II */

/* ========================================================= 
   Problem 201: Bitwise AND of Numbers Range
   ========================================================= */

namespace p201 {

    int rangeBitwiseAnd(int left, int right) {
        int ans = 0;
        for (int i = 30; i >= 0; i--) {
            if ((left >> i & 1) != (right >> i & 1)) {
                break;
            }
            if (left >> i & 1) {
                ans |= 1 << i;
            }
        }
        return ans;
    }

    // int rangeBitwiseAnd(int left, int right) {
    //     int shift = 0;
    //     while (left != right) {
    //         left >>= 1;
    //         right >>= 1;
    //         shift++;
    //     }
    //     return left << shift;
    // }

}

/* ========================================================= 
   Problem 202: Happy Number
   ========================================================= */

namespace p202 {

    bool isHappy(int x) {
        unordered_set<int> s;
        while (x != 1 && !s.contains(x)) {
            s.insert(x);
            
            int y = 0;
            while (x) {
                int d = x % 10;
                y += d * d;
                x /= 10;   
            }
            
            x = y;
        }
        return x == 1;
    }

}

/* ========================================================= 
   Problem 203: Remove Linked List Elements
   ========================================================= */

namespace p203 {

    ListNode* removeElements(ListNode* head, int val) {
        ListNode dummy;
        ListNode* cur = &dummy;
        while (head) {
            if (head->val != val) {
                cur->next = head;
                cur = cur->next;
            }
            head = head->next;
        }
        cur->next = nullptr;
        return dummy.next;
    }

}

/* ========================================================= 
   Problem 204: Count Primes
   ========================================================= */

namespace p204 {

    int countPrimes(int n) {
        vector<int> f(n, 1);
        int cnt = 0;
        for (int x = 2; x < n; x++) {
            if (!f[x]) {
                continue;
            }
            cnt++;

            for (long y = 1LL * x * x; y < n; y += x) {
                f[y] = false;
            }
        }
        return cnt;
    }

}

/* ========================================================= 
   Problem 205: Isomorphic Strings
   ========================================================= */

namespace p205 {

    bool isIsomorphic(string s, string t) {
        unordered_map<char, char> mp1;
        unordered_map<char, char> mp2;
        int n = s.size();
        for (int i = 0; i < n; i++) {
            char ch1 = s[i];
            char ch2 = t[i];
            if (mp1.contains(ch1) && mp1[ch1] != ch2) {
                return false;
            }
            if (mp2.contains(ch2) && mp2[ch2] != ch1) {
                return false;
            }
            mp1[ch1] = ch2;
            mp2[ch2] = ch1;
        }
        return true;
    }

}

/* ========================================================= 
   Problem 206: Reverse Linked List
   ========================================================= */

namespace p206 {

    ListNode* reverseList(ListNode* head) {
        ListNode* cur = head;
        ListNode* pre = nullptr;
        while (cur) {
            ListNode* nxt = cur->next;
            cur->next = pre;
            pre = cur;
            cur = nxt;
        }
        return pre;
    }

}

/* ========================================================= 
   Problem 207: Course Schedule
   ========================================================= */

namespace p207 {

    bool canFinish(int n, vector<vector<int>>& prerequisites) {
        unordered_map<int, vector<int>> g;
        vector<int> degree(n);
        for (vector<int> prerequisite : prerequisites) {
            int v = prerequisite[0];
            int u = prerequisite[1];
            g[u].push_back(v);
            degree[v]++;
        }
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (!degree[i]) {
                q.push(i);
            }
        }
        int cnt = 0;
        while (q.size()) {
            int u = q.front();
            q.pop();
            cnt++;
            for (int v : g[u]) {
                degree[v]--;
                if (degree[v] == 0) {
                    q.push(v);
                }
            }
        }
        return cnt == n;
    }

}

/* ========================================================= 
   Problem 208: Implement Trie (Prefix Tree)
   ========================================================= */

namespace p208 {

    class Trie {
    public:
        struct Node {
            bool is_word = false;
            Node* children[26]{};
        };

        Node* root = new Node();
        Trie() {}
        
        void insert(string word) {
            Node* cur = root;
            for (char ch : word) {
                int c = ch - 'a';
                if (!cur->children[c]) {
                    cur->children[c] = new Node();
                }
                cur = cur->children[c];
            }
            cur->is_word = true;
        }
        
        bool search(string word) {
            Node* cur = root;
            for (char ch : word) {
                int c = ch - 'a';
                if (!cur->children[c]) {
                    return false;
                }
                cur = cur->children[c];
            }
            return cur->is_word;
        }
        
        bool startsWith(string word) {
            Node* cur = root;
            for (char ch : word) {
                int c = ch - 'a';
                if (!cur->children[c]) {
                    return false;
                }
                cur = cur->children[c];
            }
            return true;
        }
    };

}

/* ========================================================= 
   Problem 209: Minimum Size Subarray Sum
   ========================================================= */

namespace p209 {

    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size();
        int ans = INT_MAX;
        int sum = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            sum += nums[j];
            while (sum - nums[i] >= target) {
                sum -= nums[i];
                i++;
            }
            if (sum >= target) {
                ans = min(ans, j - i + 1);
            }
        }
        if (ans == INT_MAX) {
            return 0;
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 210: Course Schedule II
   ========================================================= */

namespace p210 {

    vector<int> findOrder(int n, vector<vector<int>>& prerequisites) {
        unordered_map<int, vector<int>> g;
        vector<int> degree(n);
        for (vector<int> prerequisite : prerequisites) {
            int v = prerequisite[0];
            int u = prerequisite[1];
            g[u].push_back(v);
            degree[v]++;
        }
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (!degree[i]) {
                q.push(i);
            }
        }
        vector<int> ans;
        while (q.size()) {
            int u = q.front();
            q.pop();
            ans.push_back(u);
            for (int v : g[u]) {
                degree[v]--;
                if (degree[v] == 0) {
                    q.push(v);
                }
            }
        }
        if (ans.size() != n) {
            return {};
        }
        return ans;
    }

}
