#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 351–360  
   ========================================================= */

/* 351. Android Unlock Patterns
   352. Data Stream as Disjoint Intervals
   353. Design Snake Game
   354. Russian Doll Envelopes
   355. Design Twitter
   356. Line Reflection
   357. Count Numbers with Unique Digits
   358. Rearrange String k Distance Apart
   359. Logger Rate Limiter
   360. Sort Transformed Array */

// /* ========================================================= 
//    Problem 351: Android Unlock Patterns
//    ========================================================= */

// namespace p351 {

//     int numberOfPatterns(int m, int n) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 352: Data Stream as Disjoint Intervals
   ========================================================= */

namespace p352 {

    class SummaryRanges {
    public:
        set<pair<int,int>> s;
        SummaryRanges() {
            s.insert({INT_MIN, INT_MIN});
            s.insert({INT_MAX, INT_MAX});
        }
        
        void addNum(int x) {
            auto it2 = s.lower_bound({x, x});
            auto it1 = prev(it2);
            int x1 = it1->first, y1 = it1->second;
            int x2 = it2->first, y2 = it2->second;

            if ((x >= x1 && x <= y1) || (x >= x2 && x <= y2)) {
                return;
            }
            if (it1->second + 1 == x && x + 1 < it2->first) {
                s.erase(it1);
                s.insert({x1, x});
            } else if (it1->second + 1 < x && x + 1 == it2->first) {
                s.erase(it2);
                s.insert({x, y2});
            } else if (it1->second + 1 == x && x + 1 == it2->first) {
                s.erase(it2);
                s.erase(it1);
                s.insert({x1, y2});
            } else {
                s.insert({x, x});
            }
        }
        
        vector<vector<int>> getIntervals() {
            vector<vector<int>> ans;
            for (auto p : s) {
                if (p.first == INT_MIN || p.first == INT_MAX) {
                    continue;
                }
                ans.push_back({p.first, p.second});
            }
            return ans;
        }
    };

}

// /* ========================================================= 
//    Problem 353: Design Snake Game
//    ========================================================= */

// namespace p353 {

//     class SnakeGame {
//     public:
//         SnakeGame(int width, int height, vector<vector<int>>& food) {
//             // implementation
//         }

//         int move(string direction) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 354: Russian Doll Envelopes
   ========================================================= */

namespace p354 {

    int maxEnvelopes(vector<vector<int>>& envelopes) {
        ranges::sort(envelopes, [](const auto& a, const auto& b) {
            if (a[0] != b[0]) return a[0] < b[0];
            return a[1] > b[1];
        });

        vector<int> q;
        for (int i = 0; i < envelopes.size(); i++) {
            int x = envelopes[i][1];
            auto it = lower_bound(q.begin(), q.end(), x);
            if (it == q.end()) {
                q.push_back(x);
            } else {
                *it = x;
            }
        }
        return q.size();
    }

}

/* ========================================================= 
   Problem 355: Design Twitter
   ========================================================= */

namespace p355 {

    class Twitter {
    public:
        unordered_map<int, unordered_set<int>> friends;
        unordered_map<int, vector<pair<int, int>>> tweets;
        int t = 0;
        
        void postTweet(int userId, int tweetId) {
            tweets[userId].push_back({t++, tweetId});
        }
        
        vector<int> getNewsFeed(int userId) {
            vector<pair<int, int>> res(tweets[userId]);
            for (int friend_id : friends[userId]) {
                res.insert(res.end(), tweets[friend_id].begin(), tweets[friend_id].end());
            }
            ranges::sort(res, greater<>());
            vector<int> ans;
            for (int i = 0; i < min((int)res.size(), 10); i++) {
                ans.push_back(res[i].second);
            }
            return ans;
        }
        
        void follow(int followerId, int followeeId) {
            friends[followerId].insert(followeeId);
        }
        
        void unfollow(int followerId, int followeeId) {
            friends[followerId].erase(followeeId);
        }
    };


}

// /* ========================================================= 
//    Problem 356: Line Reflection
//    ========================================================= */

// namespace p356 {

//     bool isReflected(vector<vector<int>>& points) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 357: Count Numbers with Unique Digits
   ========================================================= */

namespace p357 {

    int countNumbersWithUniqueDigits(int n) {
        if (n == 0) {
            return 1;
        }
        assert(n < 10);
        vector<int> f(n + 1);
        f[0] = 1;
        f[1] = 9;
        int ans = 10;
        for (int i = 2; i <= n; i++) {
            f[i] = f[i - 1] * (11 - i);
            ans += f[i];
        }

        return ans;
    }

}

// /* ========================================================= 
//    Problem 358: Rearrange String k Distance Apart
//    ========================================================= */

// namespace p358 {

//     string rearrangeString(string s, int k) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 359: Logger Rate Limiter
//    ========================================================= */

// namespace p359 {

//     class Logger {
//     public:
//         Logger() {
//             // implementation
//         }

//         bool shouldPrintMessage(int timestamp, string message) {
//             // implementation
//         }
//     };

// }

// /* ========================================================= 
//    Problem 360: Sort Transformed Array
//    ========================================================= */

// namespace p360 {

//     vector<int> sortTransformedArray(vector<int>& nums, int a, int b, int c) {
//         // implementation
//     }

// }
