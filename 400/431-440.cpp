#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 431–440  
   ========================================================= */

/* 431. Encode N-ary Tree to Binary Tree
   432. All O`one Data Structure
   433. Minimum Genetic Mutation
   434. Number of Segments in a String
   435. Non-overlapping Intervals
   436. Find Right Interval
   437. Path Sum III
   438. Find All Anagrams in a String
   439. Ternary Expression Parser
   440. K-th Smallest in Lexicographical Order */

// /* ========================================================= 
//    Problem 431: Encode N-ary Tree to Binary Tree
//    ========================================================= */

// namespace p431 {

//     class Codec {
//     public:
//         TreeNode* encode(Node* root) {
//             // implementation
//         }

//         Node* decode(TreeNode* root) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 432: All O`one Data Structure
   ========================================================= */

namespace p432 {

    class AllOne {
    public:
        struct Bucket {
            int cnt;
            unordered_set<string> keys;
        };
        list<Bucket> lst;
        unordered_map<string, list<Bucket>::iterator> mp;
        
        void inc(string key) {
            if (!mp.contains(key)) {
                if (lst.empty() || lst.begin()->cnt != 1) {
                    lst.insert(lst.begin(), {1, {}});
                }
                lst.begin()->keys.insert(key);
                mp[key] = lst.begin();
            } else {
                auto it = mp[key];
                int cnt = it->cnt;
                auto nxt = next(it);
                if (nxt == lst.end() || nxt->cnt != cnt + 1) {
                    nxt = lst.insert(nxt, {cnt + 1, {}});
                }
                nxt->keys.insert(key);
                mp[key] = nxt;

                it->keys.erase(key);
                if (it->keys.empty()) {
                    lst.erase(it);
                }
            }
        }
        
        void dec(string key) {
            auto it = mp[key];
            int cnt = it->cnt;
            if (cnt == 1) {
                mp.erase(key);
            } else {
                auto pre = it;
                if (it == lst.begin() || prev(it)->cnt != cnt - 1) {
                    pre = lst.insert(it, {cnt - 1, {}});
                } else {
                    pre = prev(it);
                }
                pre->keys.insert(key);
                mp[key] = pre;
            }

            it->keys.erase(key);
            if (it->keys.empty()) {
                lst.erase(it);
            }
        }
        
        string getMaxKey() {
            if (lst.empty()) {
                return "";
            }
            return *lst.back().keys.begin();
        }
        
        string getMinKey() {
            if (lst.empty()) {
                return "";
            }
            return *lst.front().keys.begin();
        }
    };

}

/* ========================================================= 
   Problem 433: Minimum Genetic Mutation
   ========================================================= */

namespace p433 {

    int minMutation(string start, string target, vector<string>& bank) {
        unordered_set<string> s(bank.begin(), bank.end());
        queue<string> q;
        unordered_set<string> f;
        q.push(start);
        f.insert(start);
        int cnt = 0;
        while (q.size()) {
            cnt++;
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                string u = q.front();
                q.pop();
                for (int j = 0; j < u.size(); j++) {
                    for (char ch : "ATGC") {
                        string v = u;
                        if (v[j] == ch) {
                            continue;
                        }
                        v[j] = ch;
                        if (!s.contains(v)) {
                            continue;
                        }

                        if (v == target) {
                            return cnt;
                        }

                        if (f.contains(v)) {
                            continue;
                        }
                        f.insert(v);
                        q.push(v);
                    }
                }
            }
        }
        return -1;
    }

}

/* ========================================================= 
   Problem 434: Number of Segments in a String
   ========================================================= */

namespace p434 {

    int countSegments(string s) {
        int n = s.size();
        int ans = 0;
        int i = 0;
        while (i < n) {
            while (i < n && s[i] == ' ') {
                i++;
            }
            if (i < n) {
                ans++;
                while (i < n && s[i] != ' ') {
                    i++;
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 435: Non-overlapping Intervals
   ========================================================= */

namespace p435 {

    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        ranges::sort(intervals, [](vector<int>& a, vector<int>& b) {
            return a[1] < b[1];
        });

        int n = intervals.size();
        int r = intervals[0][1];
        int cnt = 1;
        for (int i = 1; i < n; i++) {
            vector<int>& interval = intervals[i];
            int x1 = interval[0];
            int x2 = interval[1];
            if (x1 < r) {
                continue;
            } else {
                cnt++;
                r = x2;
            }
        }
        return n - cnt;
    }

}

/* ========================================================= 
   Problem 436: Find Right Interval
   ========================================================= */

namespace p436 {

    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<pair<int, int>> a;
        for (int i = 0; i < n; i++) {
            vector<int> interval = intervals[i];
            int l = interval[0];
            a.push_back({l, i});
        }
        ranges::sort(a);

        vector<int> ans;
        for (int i = 0; i < n; i++) {
            int r = intervals[i][1];
            int idx = lower_bound(a.begin(), a.end(), pair{r, 0}) - a.begin();
            ans.push_back(idx == n ? -1 : a[idx].second);
        }
        return ans;
    }

    vector<int> findRightInterval_v2(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        vector<int> a;
        for (auto& interval : intervals) {
            a.push_back(interval[0]);
        }
        ranges::sort(idx, [&](int i, int j) {
            return a[i] < a[j];
        });

        vector<int> ans;
        for (auto& interval : intervals) {
            int r = interval[1];
            int i = lower_bound(idx.begin(), idx.end(), r, [&](int i, int x) {
                return a[i] < x;
            }) - idx.begin();
            ans.push_back(i == n ? -1 : idx[i]);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 437: Path Sum III
   ========================================================= */

namespace p437 {

    int pathSum(TreeNode* root, int target) {
        int ans = 0;
        unordered_map<long, int> mp;
        mp[0] = 1;
        function<void(TreeNode*, long)> dfs = [&](TreeNode* root, long sum) {
            if (!root) {
                return;
            }
            sum += root->val;
            ans += mp[sum - target];
            mp[sum]++;
            dfs(root->left, sum);
            dfs(root->right, sum);
            mp[sum]--;
        };
        dfs(root, 0);
        return ans;
    }

}

/* ========================================================= 
   Problem 438: Find All Anagrams in a String
   ========================================================= */

namespace p438 {

    vector<int> findAnagrams(string s, string p) {
        vector<int> ans;
        int m = p.size();
        unordered_map<char, int> mp;
        for (char ch : p) {
            mp[ch]++;
        }
        int cnt = mp.size();
        int n = s.size();
        int i = 0;
        for (int j = 0; j < n; j++) {
            char ch = s[j];
            mp[ch]--;
            if (mp[ch] == 0) {
                cnt--;
            }

            // while (mp[s[i]] < 0) {
            //     mp[s[i]]++;
            //     i++;
            // }

            // if (j - i + 1 == m && cnt == 0) {
            //     ans.push_back(i);
            // }

            while (mp[ch] < 0) {
                mp[s[i]]++;
                if (mp[s[i]] == 1) {
                    cnt++;
                }
                i++;
            }

            if (cnt == 0) {
                ans.push_back(i);
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 439: Ternary Expression Parser
//    ========================================================= */

// namespace p439 {

//     string parseTernary(string expression) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 440: K-th Smallest in Lexicographical Order
   ========================================================= */

namespace p440 {

    int findKthNumber(int n, int k) {
        int x = 1;
        k--;

        function<long(int)> count = [&](int x) {
            long ans = 0;
            long first = x, last = x;
            while (first <= n) {
                ans += min(last, (long)n) - first + 1;
                first *= 10;
                last = last * 10 + 9;
            }
            return ans;
        };

        while (k > 0) {
            int cnt = count(x);
            if (k >= cnt) {
                x++;
                k -= cnt;
            } else {
                x *= 10;
                k--;
            }
        }
        return x;
    }

}
