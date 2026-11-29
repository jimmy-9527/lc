#include <bits/stdc++.h>
using namespace std;

/* ========================================================= 
   Problems 421–430  
   ========================================================= */

/* 421. Maximum XOR of Two Numbers in an Array
   422. Valid Word Square
   423. Reconstruct Original Digits from English
   424. Longest Repeating Character Replacement
   425. Word Squares
   426. Convert Binary Search Tree to Sorted Doubly Linked List
   427. Construct Quad Tree
   428. Serialize and Deserialize N-ary Tree
   429. N-ary Tree Level Order Traversal
   430. Flatten a Multilevel Doubly Linked List */

/* ========================================================= 
   Problem 421: Maximum XOR of Two Numbers in an Array
   ========================================================= */

namespace p421 {

    int findMaximumXOR(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;
        unordered_set<int> s;
        for (int i = 30; i >= 0; i--) {
            int candidate = (ans | (1 << i)) >> i;
            s.clear();
            for (int x : nums) {
                x >>= i;
                s.insert(x);
            }

            for (int x : s) {
                if (s.contains(x ^ candidate)) {
                    ans |= 1 << i;
                    break;
                }
            }
        }
        return ans;
    }

    struct Node {
        Node* children[2];
        int y = -1;
    } *root = new Node();
    int findMaximumXOR_v2(vector<int>& nums) {
        for (int x : nums) {
            Node* cur = root;
            for (int i = 30; i >= 0; i--) {
                int d = x >> i & 1;
                if (!cur->children[d]) {
                    cur->children[d] = new Node();
                }
                cur = cur->children[d];
            }
            cur->y = x;
        }
        int ans = 0;
        for (int x : nums) {
            Node* cur = root;
            for (int i = 30; i >= 0; i--) {
                int d = x >> i & 1;
                if (cur->children[1 - d]) {
                    cur = cur->children[1 - d];
                } else {
                    cur = cur->children[d];
                }
            }
            int y = cur->y;
            ans = max(ans, x ^ y);            
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 422: Valid Word Square
//    ========================================================= */

// namespace p422 {

//     bool validWordSquare(vector<string>& words) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 423: Reconstruct Original Digits from English
   ========================================================= */

namespace p423 {

    string originalDigits(string s) {
        vector<int> cnt(26), f(10);

        for (char ch : s) {
            cnt[ch - 'a']++;
        }

        f[0] = cnt['z' - 'a'];
        f[2] = cnt['w' - 'a'];
        f[4] = cnt['u' - 'a'];
        f[6] = cnt['x' - 'a'];
        f[8] = cnt['g' - 'a'];

        f[3] = cnt['h' - 'a'] - f[8];
        f[5] = cnt['f' - 'a'] - f[4];
        f[7] = cnt['s' - 'a'] - f[6];

        f[1] = cnt['o' - 'a'] - f[0] - f[2] - f[4];
        f[9] = cnt['i' - 'a'] - f[5] - f[6] - f[8];

        string ans;
        for (int i = 0; i < 10; i++) {
            ans += string(f[i], '0' + i);
        }

        return ans;
    }

}

/* ========================================================= 
   Problem 424: Longest Repeating Character Replacement
   ========================================================= */

namespace p424 {

    int characterReplacement(string s, int k) {
        int cnt[26]{};
        int n = s.size();
        int max_freq = 0;
        int ans = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            int c = s[j] - 'A';
            cnt[c]++;
            max_freq = max(max_freq, cnt[c]);

            while (j - i + 1 > max_freq + k) {
                cnt[s[i] - 'A']--;
                i++;
            }

            ans = max(ans, j - i + 1);
        }
        return ans;
    }

    int characterReplacement_v2(string s, int k) {
        int ans = 0;
        int n = s.size();
        for (char ch = 'A'; ch <= 'Z'; ch++) {
            int cnt = 0;
            int i = 0;
            for (int j = 0; j < n; j++) {
                char ch2 = s[j];
                if (ch2 == ch) {
                    cnt++;
                }

                while (j - i + 1 - cnt > k) {
                    if (s[i] == ch) {
                        cnt--;
                    }
                    i++;
                }
                ans = max(ans, j - i + 1);
            }
        }
        return ans;
    }

}

// /* ========================================================= 
//    Problem 425: Word Squares
//    ========================================================= */

// namespace p425 {

//     vector<vector<string>> wordSquares(vector<string>& words) {
//         // implementation
//     }

// }

// /* ========================================================= 
//    Problem 426: Convert Binary Search Tree to Sorted Doubly Linked List
//    ========================================================= */

// namespace p426 {

//     Node* treeToDoublyList(Node* root) {
//         // implementation
//     }

// }

/* ========================================================= 
   Problem 427: Construct Quad Tree
   ========================================================= */

namespace p427 {

    Node* construct(vector<vector<int>>& mat) {
        int n = mat.size();
        vector<vector<int>> s(n + 1, vector<int>(n + 1));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + mat[i - 1][j - 1];
            }
        }

        function<Node*(int, int, int, int)> dfs = [&](int x1, int y1, int x2, int y2) -> Node* {
            int n = x2 - x1 + 1;
            if (n <= 0) {
                return nullptr;
            }
            int sum = s[x2][y2] - s[x2][y1 - 1] - s[x1 - 1][y2] + s[x1 - 1][y1 - 1];
            if (sum == 0) {
                return new Node(0, true);
            } else if (sum == n * n) {
                return new Node(1, true);
            }

            Node* ans = new Node(0, false);

            int x_mid = (x1 + x2) / 2;
            int y_mid = (y1 + y2) / 2;
            ans->topLeft = dfs(x1, y1, x_mid, y_mid);
            ans->topRight = dfs(x1, y_mid + 1, x_mid, y2);
            ans->bottomLeft = dfs(x_mid + 1, y1, x2, y_mid);
            ans->bottomRight = dfs(x_mid + 1, y_mid + 1, x2, y2);
            return ans;
        };

        return dfs(1, 1, n, n);
    }

}

// /* ========================================================= 
//    Problem 428: Serialize and Deserialize N-ary Tree
//    ========================================================= */

// namespace p428 {

//     class Codec {
//     public:
//         string serialize(Node* root) {
//             // implementation
//         }

//         Node* deserialize(string data) {
//             // implementation
//         }
//     };

// }

/* ========================================================= 
   Problem 429: N-ary Tree Level Order Traversal
   ========================================================= */

namespace p429 {

    vector<vector<int>> levelOrder(Node* root) {
        if (!root) {
            return {};
        }
        vector<vector<int>> ans;
        queue<Node*> q;
        q.push(root);
        
        while (q.size()) {
            int sz = q.size();
            vector<int> line;
            for (int i = 0; i < sz; i++) {
                Node* u = q.front();
                q.pop();
                line.push_back(u->val);
                for (Node* v : u->children) {
                    q.push(v);
                }
            }
            ans.push_back(line);
        }
        return ans;
    }

}

/* ========================================================= 
   Problem 430: Flatten a Multilevel Doubly Linked List
   ========================================================= */

namespace p430 {

    Node* flatten(Node* head) {
        Node* cur = head;
        while (cur) {
            if (cur->child) {
                Node* child = cur->child;
                Node* next = cur->next;
                Node* tail = child;
                while (tail->next) {
                    tail = tail->next;
                }
                cur->next = child;
                child->prev = cur;

                if (next) {
                    tail->next = next;
                    next->prev = tail;
                }

                cur->child = nullptr;
            }

            cur = cur->next;
        }
        return head;
    }

}
