#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 381–390  
   ========================================================= */

/* 381. Insert Delete GetRandom O(1) - Duplicates allowed
   382. Linked List Random Node
   383. Ransom Note
   384. Shuffle an Array
   385. Mini Parser
   386. Lexicographical Numbers
   387. First Unique Character in a String
   388. Longest Absolute File Path
   389. Find the Difference
   390. Elimination Game */

/* ========================================================= 
   Problem 381: Insert Delete GetRandom O(1) - Duplicates allowed
   ========================================================= */

namespace p381 {

    class RandomizedCollection {
    public:
        vector<int> a;
        unordered_map<int, unordered_set<int>> mp;
        
        bool insert(int x) {
            a.push_back(x);
            mp[x].insert(a.size() - 1);
            return mp[x].size() == 1;
        }
        
        bool remove(int x) {
            if (!mp.contains(x)) {
                return false;
            }
            int idx = *mp[x].begin();
            int y = a.back();
            if (idx != a.size() - 1 && x != y) {
                swap(a[idx], a.back());
                mp[x].erase(idx);
                mp[x].insert(a.size() - 1);
                mp[y].erase(a.size() - 1);
                mp[y].insert(idx);
            }
            mp[x].erase(a.size() - 1);
            if (mp[x].empty()) {
                mp.erase(x);
            }
            a.pop_back();
            return true;
        }
        
        int getRandom() {
            int idx = rand() % a.size();
            return a[idx];
        }
    };

}

/* ========================================================= 
   Problem 382: Linked List Random Node
   ========================================================= */

namespace p382 {

    class Solution {
    public:
        int n = 0;
        ListNode* head;
        Solution(ListNode* cur) {
            head = cur;
            while (cur) {
                n++;
                cur = cur->next;
            }
        }
        
        int getRandom() {
            ListNode* cur = head;
            int m = n;
            while (cur) {
                int x = rand() % m;
                if (x == 0) {
                    return cur->val;
                }
                m--;
                cur = cur->next;
            }
            throw;
            return -1;
        }
    };

}

/* ========================================================= 
   Problem 383: Ransom Note
   ========================================================= */

namespace p383 {

    bool canConstruct(string ransomNote, string magazine) {
        unordered_map<char, int> mp;
        for (char ch : magazine) {
            mp[ch]++;
        }
        for (char ch : ransomNote) {
            mp[ch]--;
            if (mp[ch] < 0) {
                return false;
            }
        }
        return true;
    }

}

/* ========================================================= 
   Problem 384: Shuffle an Array
   ========================================================= */

namespace p384 {

    class Solution {
    public:
        vector<int> a;
        vector<int> cp;
        Solution(vector<int>& nums) {
            a = nums;
            cp = a;
        }
        
        vector<int> reset() {
            return cp;
        }
        
        vector<int> shuffle() {
            int n = a.size();
            for (int i = 0; i < n; i++) {
                int j = rand() % (n - i);
                swap(a[i], a[j]);
            }
            return a;
        }
    };

}

/* ========================================================= 
   Problem 385: Mini Parser
   ========================================================= */

namespace p385 {

    NestedInteger deserialize(string s) {
        if (s[0] != '[') {
            return NestedInteger(stoi(s));
        }

        NestedInteger ni;
        int n = s.size();
        int i = 1;
        while (i < n - 1) {
            if (s[i] != '[') {
                int left = i;
                while (i < n - 1 && s[i] != ',') {
                    i++;
                }
                string str = s.substr(left, i - left);
                ni.add(NestedInteger(stoi(str)));
            } else {
                int cnt = 0;
                int left = i;
                while (i < n - 1) {
                    if (s[i] == '[') {
                        cnt++;
                    } else if (s[i] == ']') {
                        cnt--;
                    }
                    if (cnt == 0) {
                        break;
                    }
                    i++;
                }

                string str = s.substr(left, i - left + 1);
                ni.add(deserialize(str));
                i++;
            }

            i++;
        }
        return ni;
    }

}

/* ========================================================= 
   Problem 386: Lexicographical Numbers
   ========================================================= */

namespace p386 {

    vector<int> lexicalOrder(int n) {
        vector<int> ans;
        function<void(int)> dfs = [&](int x) {
            if (x <= n) {
                ans.push_back(x);
            } else {
                return;
            }
            for (int i = 0; i <= 9; i++) {
                dfs(x * 10 + i);
            }
        };
        for (int i = 1; i <= 9; i++) {
            dfs(i);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 387: First Unique Character in a String
   ========================================================= */

namespace p387 {

    int firstUniqChar(string s) {
        unordered_map<char, int> mp;
        int n = s.size();
        for (int i = 0; i < n; i++) {
            mp[s[i]]++;
        }

        for (int i = 0; i < n; i++) {
            if (mp[s[i]] == 1) {
                return i;
            }
        }
        return -1;
    }

}

/* ========================================================= 
   Problem 388: Longest Absolute File Path
   ========================================================= */

namespace p388 {

    int lengthLongestPath(string str) {
        int n = str.size();
        int i = 0;
        int ans = 0;
        stack<pair<int, int>> stk;
        while (i < n) {
            if (str[i] == '\n') {
                i++;
            }
            int cnt = 0;
            while (i < n && str[i] == '\t') {
                cnt++;
                i++;
            }
            int left = i;
            bool is_file = false;
            while (i < n && str[i] != '\n') {
                if (str[i] == '.') {
                    is_file = true;
                }
                i++;
            }
            int len = i - left;

            while (stk.size() && stk.top().first >= cnt) {
                stk.pop();
            }
            if (stk.size()) {
                len += stk.top().second;
            }
            
            if (is_file) {
                ans = max(ans, len + cnt);
            }

            stk.push({cnt, len});
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 389: Find the Difference
   ========================================================= */

namespace p389 {

    char findTheDifference(string s, string t) {
        unordered_map<char, int> mp;
        for (char ch : s) {
            mp[ch]++;
        }
        for (char ch : t) {
            mp[ch]--;
            if (mp[ch] < 0) {
                return ch;
            }
        }
        throw;
        return -1;
    }

}

/* ========================================================= 
   Problem 390: Elimination Game
   ========================================================= */

namespace p390 {

    int lastRemaining(int n) {
        if (n == 1) {
            return 1;
        }

        int k = n / 2;
        return 2 * (k + 1 - lastRemaining(k));
    }

}
