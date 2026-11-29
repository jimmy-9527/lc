#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 641–650  
   ========================================================= */

/* 641. Design Circular Deque
   642. Design Search Autocomplete System
   643. Maximum Average Subarray I
   644. Maximum Average Subarray II
   645. Set Mismatch
   646. Maximum Length of Pair Chain
   647. Palindromic Substrings
   648. Replace Words
   649. Dota2 Senate
   650. 2 Keys Keyboard */

/* ========================================================= 
   Problem 641: Design Circular Deque
   ========================================================= */

namespace p641 {

    class MyCircularDeque {
    public:
        vector<int> q;
        int front = 0;
        int cnt = 0;
        int n;
        MyCircularDeque(int k) {
            q.resize(k);
            n = k;
        }
        
        bool insertFront(int x) {
            if (isFull()) {
                return false;
            }
            front = (front - 1 + n) % n;
            q[front] = x;
            cnt++;
            return true;
        }
        
        bool insertLast(int x) {
            if (isFull()) {
                return false;
            }
            int rear = (front + cnt) % n;
            q[rear] = x;
            cnt++;
            return true;
        }
        
        bool deleteFront() {
            if (isEmpty()) {
                return false;
            }
            front = (front + 1) % n;
            cnt--;
            return true;
        }
        
        bool deleteLast() {
            if (isEmpty()) {
                return false;
            }
            cnt--;
            return true;
        }
        
        int getFront() {
            if (isEmpty()) {
                return -1;
            }
            return q[front];
        }
        
        int getRear() {
            if (isEmpty()) {
                return -1;
            }
            return q[(front + cnt - 1) % n];
        }
        
        bool isEmpty() {
            return cnt == 0;
        }
        
        bool isFull() {
            return cnt == n;
        }
    };

}

// /* ========================================================= 
//    Problem 642: Design Search Autocomplete System
//    ========================================================= */

// namespace p642 {

//     class AutocompleteSystem {
//     public:
//         AutocompleteSystem(vector<string>& sentences, vector<int>& times) {
//             // implementation
//         }

//         vector<string> input(char c) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 643: Maximum Average Subarray I
   ========================================================= */

namespace p643 {

    double findMaxAverage(vector<int>& nums, int k) {
        int ans = INT_MIN;
        int n = nums.size();
        int s = 0;
        for (int i = 0; i < n; i++) {
            s += nums[i];
            if (i >= k) {
                s -= nums[i - k];
            }
            if (i >= k - 1) {
                ans = max(ans, s);
            }
        }
        return 1.0 * ans / k;
    }

}

// /* ========================================================= 
//    Problem 644: Maximum Average Subarray II
//    ========================================================= */

// namespace p644 {

//     double findMaxAverage(vector<int>& nums, int k) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 645: Set Mismatch
   ========================================================= */

namespace p645 {

    vector<int> findErrorNums(vector<int>& nums) {
        unordered_set<int> s;
        int ans1 = -1;
        int total = 0;
        for (int x : nums) {
            if (s.contains(x)) {
                ans1 = x;
            } else {
                s.insert(x);
                total += x;
            }
        }
        int n = nums.size();
        int ans2 = (n + 1) * n / 2 - total;
        return {ans1, ans2};
    }

}

/* ========================================================= 
   Problem 646: Maximum Length of Pair Chain
   ========================================================= */

namespace p646 {

    int findLongestChain(vector<vector<int>>& a) {
        ranges::sort(a, [](vector<int>& x, vector<int>& y) {
            return x[1] < y[1];
        });
        int cnt = 1;
        int r = a[0][1];
        int n = a.size();
        for (int i = 1; i < n; i++) {
            vector<int> p = a[i];
            int x1 = p[0], x2 = p[1];
            if (x1 <= r) {
                continue;
            }
            cnt++;
            r = x2;
        }
        return cnt;
    }

}

/* ========================================================= 
   Problem 647: Palindromic Substrings
   ========================================================= */

namespace p647 {

    int countSubstrings(string s) {
        int n = s.size();
        int ans = n;
        vector<vector<int>> f(n, vector<int>(n, 1));
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j] && f[i + 1][j - 1]) {
                    ans++;
                    f[i][j] = 1;
                } else {
                    f[i][j] = 0;
                }
            }
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 648: Replace Words
   ========================================================= */

namespace p648 {

    string replaceWords(vector<string>& dictionary, string sentence) {
        unordered_set<string> s(dictionary.begin(), dictionary.end());
        string ans;
        int n = sentence.size();
        int i = 0;
        while (i < n) {
            int left = i;
            while (i < n && sentence[i] != ' ') {
                i++;
            }
            string word = sentence.substr(left, i - left);
            int m = word.size();
            bool found = false;
            for (int j = 1; j <= m; j++) {
                string prefix = word.substr(0, j);
                if (s.contains(prefix)) {
                    ans += prefix;
                    found = true;
                    break;
                }
            }
            if (!found) {
                ans += word;
            }
            ans += " ";
            i++;
        }
        ans.pop_back();
        return ans;
    }

}

/* ========================================================= 
   Problem 649: Dota2 Senate
   ========================================================= */

namespace p649 {

    string predictPartyVictory(string senate) {
        int n = senate.size();
        queue<int> r, d;
        for (int i = 0; i < senate.size(); i++) {
            char ch = senate[i];
            if (ch == 'R') {
                r.push(i);
            } else {
                d.push(i);
            }
        }
        while (r.size() && d.size()) {
            int r0 = r.front();
            r.pop();
            int d0 = d.front();
            d.pop();
            if (r0 < d0) {
                r.push(r0 + n);
            } else {
                d.push(d0 + n);
            }
        }
        if (r.size()) {
            return "Radiant";
        } else {
            return "Dire";
        }
    }

}

/* ========================================================= 
   Problem 650: 2 Keys Keyboard
   ========================================================= */

namespace p650 {

    int minSteps(int n) {
        vector<int> f(n + 1, INT_MAX);
        f[1] = 0;
        for (int i = 2; i <= n; i++) {
            f[i] = min(f[i], i);
            for (int j = i * 2; j <= n; j += i) {
                f[j] = min(f[j], f[i] + j / i);
            }
        }
        return f[n];
    }

}
