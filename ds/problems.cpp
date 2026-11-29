#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   【算法题单】常用数据结构
   （前缀和 / 差分 / 栈 / 单调栈 / 队列 / 单调队列 /
     堆 / 字典树 / 并查集 / 树状数组 / 线段树）
   来源：https://leetcode.cn/discuss/post/3583665/
   作者：灵茶山艾府（EndlessCheng / 0x3f）
   ========================================================= */

/* ---------------------------------------------------------
   § 前缀和（Prefix Sum）
   ---------------------------------------------------------
   1480. Running Sum of 1d Array
   1413. Minimum Value to Get Positive Step by Step Sum
   2574. Left and Right Sum Differences
   2559. Count Vowel Strings in Ranges
   2438. Range Product Queries of Powers
   303.  Range Sum Query - Immutable
   304.  Range Sum Query 2D - Immutable
   560.  Subarray Sum Equals K
   974.  Subarray Sums Divisible by K
   1248. Count Number of Nice Subarrays
   523.  Continuous Subarray Sum
   525.  Contiguous Array
   437.  Path Sum III
   1480. Running Sum of 1d Array
   238.  Product of Array Except Self
   2381. Shifting Letters II
   1177. Can Make Palindrome from Substring
   1371. Find the Longest Substring Containing Vowels in Even Counts
   2489. Number of Substrings With Fixed Ratio
   2845. Count of Interesting Subarrays
   --------------------------------------------------------- */

/* =========================================================
   Problem 1480: Running Sum of 1d Array
   ========================================================= */

namespace p1480 {

    vector<int> runningSum(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 1413: Minimum Value to Get Positive Step by Step Sum
   ========================================================= */

namespace p1413 {

    int minStartValue(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 2574: Left and Right Sum Differences
   ========================================================= */

namespace p2574 {

    vector<int> leftRigthDifference(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 2559: Count Vowel Strings in Ranges
   ========================================================= */

namespace p2559 {

    vector<int> vowelStrings(vector<string>& words, vector<vector<int>>& queries) {
        // implementation
    }

}

/* =========================================================
   Problem 2438: Range Product Queries of Powers
   ========================================================= */

namespace p2438 {

    vector<int> productQueries(int n, vector<vector<int>>& queries) {
        // implementation
    }

}

/* =========================================================
   Problem 303: Range Sum Query - Immutable
   ========================================================= */

namespace p303 {

    class NumArray {
    public:
        NumArray(vector<int>& nums) {
            // implementation
        }

        int sumRange(int left, int right) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 304: Range Sum Query 2D - Immutable
   ========================================================= */

namespace p304 {

    class NumMatrix {
    public:
        NumMatrix(vector<vector<int>>& matrix) {
            // implementation
        }

        int sumRegion(int row1, int col1, int row2, int col2) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 560: Subarray Sum Equals K
   ========================================================= */

namespace p560 {

    int subarraySum(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 974: Subarray Sums Divisible by K
   ========================================================= */

namespace p974 {

    int subarraysDivByK(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 1248: Count Number of Nice Subarrays
   ========================================================= */

namespace p1248 {

    int numberOfSubarrays(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 523: Continuous Subarray Sum
   ========================================================= */

namespace p523 {

    bool checkSubarraySum(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 525: Contiguous Array
   ========================================================= */

namespace p525 {

    int findMaxLength(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 437: Path Sum III
   ========================================================= */

namespace p437 {

    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
        TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
    };

    int pathSum(TreeNode* root, long long targetSum) {
        // implementation
    }

}

/* =========================================================
   Problem 238: Product of Array Except Self
   ========================================================= */

namespace p238 {

    vector<int> productExceptSelf(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 2381: Shifting Letters II
   ========================================================= */

namespace p2381 {

    string shiftingLetters(string s, vector<vector<int>>& shifts) {
        // implementation
    }

}

/* =========================================================
   Problem 1177: Can Make Palindrome from Substring
   ========================================================= */

namespace p1177 {

    vector<bool> canMakePaliQueries(string s, vector<vector<int>>& queries) {
        // implementation
    }

}

/* =========================================================
   Problem 1371: Find the Longest Substring Containing Vowels in Even Counts
   ========================================================= */

namespace p1371 {

    int findTheLongestSubstring(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 2845: Count of Interesting Subarrays
   ========================================================= */

namespace p2845 {

    long long countInterestingSubarrays(vector<int>& nums, int modulo, int k) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 差分（Difference Array）
   ---------------------------------------------------------
   1094. Car Pooling
   1109. Corporate Flight Bookings
   2848. Points That Intersect With Cars
   2772. Apply Operations to Make All Array Elements Equal to Zero
   --------------------------------------------------------- */

/* =========================================================
   Problem 1094: Car Pooling
   ========================================================= */

namespace p1094 {

    bool carPooling(vector<vector<int>>& trips, int capacity) {
        // implementation
    }

}

/* =========================================================
   Problem 1109: Corporate Flight Bookings
   ========================================================= */

namespace p1109 {

    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        // implementation
    }

}

/* =========================================================
   Problem 2848: Points That Intersect With Cars
   ========================================================= */

namespace p2848 {

    int numberOfPoints(vector<vector<int>>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 2772: Apply Operations to Make All Array Elements Equal to Zero
   ========================================================= */

namespace p2772 {

    bool checkArray(vector<int>& nums, int k) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 栈（Stack）
   ---------------------------------------------------------
   20.   Valid Parentheses
   1047. Remove All Adjacent Duplicates In String
   2390. Removing Stars From a String
   1544. Make The String Great
   71.   Simplify Path
   394.  Decode String
   856.  Score of Parentheses
   636.  Exclusive Time of Functions
   150.  Evaluate Reverse Polish Notation
   --------------------------------------------------------- */

/* =========================================================
   Problem 20: Valid Parentheses
   ========================================================= */

namespace p20 {

    bool isValid(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 1047: Remove All Adjacent Duplicates In String
   ========================================================= */

namespace p1047 {

    string removeDuplicates(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 2390: Removing Stars From a String
   ========================================================= */

namespace p2390 {

    string removeStars(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 1544: Make The String Great
   ========================================================= */

namespace p1544 {

    string makeGood(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 71: Simplify Path
   ========================================================= */

namespace p71 {

    string simplifyPath(string path) {
        // implementation
    }

}

/* =========================================================
   Problem 394: Decode String
   ========================================================= */

namespace p394 {

    string decodeString(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 856: Score of Parentheses
   ========================================================= */

namespace p856 {

    int scoreOfParentheses(string s) {
        // implementation
    }

}

/* =========================================================
   Problem 636: Exclusive Time of Functions
   ========================================================= */

namespace p636 {

    vector<int> exclusiveTime(int n, vector<string>& logs) {
        // implementation
    }

}

/* =========================================================
   Problem 150: Evaluate Reverse Polish Notation
   ========================================================= */

namespace p150 {

    int evalRPN(vector<string>& tokens) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 单调栈（Monotonic Stack）
   ---------------------------------------------------------
   739.  Daily Temperatures
   496.  Next Greater Element I
   503.  Next Greater Element II
   901.  Online Stock Span
   1019. Next Greater Node In Linked List
   1944. Number of Visible People in a Queue
   2866. Beautiful Towers II
   84.   Largest Rectangle in Histogram
   85.   Maximal Rectangle
   1793. Maximum Score of a Good Subarray
   2334. Subarray With Elements Greater Than Varying Threshold
   2454. Next Greater Element IV
   --------------------------------------------------------- */

/* =========================================================
   Problem 739: Daily Temperatures
   ========================================================= */

namespace p739 {

    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // implementation
    }

}

/* =========================================================
   Problem 496: Next Greater Element I
   ========================================================= */

namespace p496 {

    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        // implementation
    }

}

/* =========================================================
   Problem 503: Next Greater Element II
   ========================================================= */

namespace p503 {

    vector<int> nextGreaterElements(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 901: Online Stock Span
   ========================================================= */

namespace p901 {

    class StockSpanner {
    public:
        StockSpanner() {
            // implementation
        }

        int next(int price) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 1019: Next Greater Node In Linked List
   ========================================================= */

namespace p1019 {

    struct ListNode {
        int val;
        ListNode *next;
        ListNode() : val(0), next(nullptr) {}
        ListNode(int x) : val(x), next(nullptr) {}
        ListNode(int x, ListNode *next) : val(x), next(next) {}
    };

    vector<int> nextLargerNodes(ListNode* head) {
        // implementation
    }

}

/* =========================================================
   Problem 1944: Number of Visible People in a Queue
   ========================================================= */

namespace p1944 {

    vector<int> canSeePersonsCount(vector<int>& heights) {
        // implementation
    }

}

/* =========================================================
   Problem 2866: Beautiful Towers II
   ========================================================= */

namespace p2866 {

    long long maximumSumOfHeights(vector<int>& maxHeights) {
        // implementation
    }

}

/* =========================================================
   Problem 84: Largest Rectangle in Histogram
   ========================================================= */

namespace p84 {

    int largestRectangleArea(vector<int>& heights) {
        // implementation
    }

}

/* =========================================================
   Problem 85: Maximal Rectangle
   ========================================================= */

namespace p85 {

    int maximalRectangle(vector<vector<char>>& matrix) {
        // implementation
    }

}

/* =========================================================
   Problem 1793: Maximum Score of a Good Subarray
   ========================================================= */

namespace p1793 {

    int maximumScore(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 2334: Subarray With Elements Greater Than Varying Threshold
   ========================================================= */

namespace p2334 {

    int validSubarraySize(vector<int>& nums, int threshold) {
        // implementation
    }

}

/* =========================================================
   Problem 2454: Next Greater Element IV
   ========================================================= */

namespace p2454 {

    vector<int> secondGreaterElement(vector<int>& nums) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 队列（Queue）
   ---------------------------------------------------------
   933.  Number of Recent Calls
   2073. Time Needed to Buy Tickets
   --------------------------------------------------------- */

/* =========================================================
   Problem 933: Number of Recent Calls
   ========================================================= */

namespace p933 {

    class RecentCounter {
    public:
        RecentCounter() {
            // implementation
        }

        int ping(int t) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 2073: Time Needed to Buy Tickets
   ========================================================= */

namespace p2073 {

    int timeRequiredToBuy(vector<int>& tickets, int k) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 单调队列（Monotonic Deque）
   ---------------------------------------------------------
   239.  Sliding Window Maximum
   2398. Maximum Number of Robots Within Budget
   1696. Jump Game VI
   1438. Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit
   862.  Shortest Subarray with Sum at Least K
   1499. Max Value of Equation
   2944. Minimum Number of Coins for Fruits
   --------------------------------------------------------- */

/* =========================================================
   Problem 239: Sliding Window Maximum
   ========================================================= */

namespace p239 {

    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 2398: Maximum Number of Robots Within Budget
   ========================================================= */

namespace p2398 {

    int maximumRobots(vector<int>& chargeTimes, vector<int>& runningCosts, long long budget) {
        // implementation
    }

}

/* =========================================================
   Problem 1696: Jump Game VI
   ========================================================= */

namespace p1696 {

    int maxResult(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 1438: Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit
   ========================================================= */

namespace p1438 {

    int longestSubarray(vector<int>& nums, int limit) {
        // implementation
    }

}

/* =========================================================
   Problem 862: Shortest Subarray with Sum at Least K
   ========================================================= */

namespace p862 {

    int shortestSubarray(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 1499: Max Value of Equation
   ========================================================= */

namespace p1499 {

    int findMaxValueOfEquation(vector<vector<int>>& points, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 2944: Minimum Number of Coins for Fruits
   ========================================================= */

namespace p2944 {

    int minimumCoins(vector<int>& prices) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 堆（Heap / Priority Queue）
   ---------------------------------------------------------
   703.  Kth Largest Element in a Stream
   215.  Kth Largest Element in an Array
   1046. Last Stone Weight
   2208. Minimum Operations to Halve Array Sum
   2530. Maximal Score After Applying K Operations
   264.  Ugly Number II
   373.  Find K Pairs with Smallest Sums
   295.  Find Median from Data Stream
   480.  Sliding Window Median
   23.   Merge k Sorted Lists
   1675. Minimize Deviation in Array
   2542. Maximum Subsequence Score
   2386. Find the K-Sum of an Array
   --------------------------------------------------------- */

/* =========================================================
   Problem 703: Kth Largest Element in a Stream
   ========================================================= */

namespace p703 {

    class KthLargest {
    public:
        KthLargest(int k, vector<int>& nums) {
            // implementation
        }

        int add(int val) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 215: Kth Largest Element in an Array
   ========================================================= */

namespace p215 {

    int findKthLargest(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 1046: Last Stone Weight
   ========================================================= */

namespace p1046 {

    int lastStoneWeight(vector<int>& stones) {
        // implementation
    }

}

/* =========================================================
   Problem 2208: Minimum Operations to Halve Array Sum
   ========================================================= */

namespace p2208 {

    int halveArray(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 2530: Maximal Score After Applying K Operations
   ========================================================= */

namespace p2530 {

    long long maxKelements(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 264: Ugly Number II
   ========================================================= */

namespace p264 {

    int nthUglyNumber(int n) {
        // implementation
    }

}

/* =========================================================
   Problem 373: Find K Pairs with Smallest Sums
   ========================================================= */

namespace p373 {

    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 295: Find Median from Data Stream
   ========================================================= */

namespace p295 {

    class MedianFinder {
    public:
        MedianFinder() {
            // implementation
        }

        void addNum(int num) {
            // implementation
        }

        double findMedian() {
            // implementation
        }
    };

}

/* =========================================================
   Problem 480: Sliding Window Median
   ========================================================= */

namespace p480 {

    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 23: Merge k Sorted Lists
   ========================================================= */

namespace p23 {

    struct ListNode {
        int val;
        ListNode *next;
        ListNode() : val(0), next(nullptr) {}
        ListNode(int x) : val(x), next(nullptr) {}
        ListNode(int x, ListNode *next) : val(x), next(next) {}
    };

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // implementation
    }

}

/* =========================================================
   Problem 1675: Minimize Deviation in Array
   ========================================================= */

namespace p1675 {

    int minimumDeviation(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 2542: Maximum Subsequence Score
   ========================================================= */

namespace p2542 {

    long long maxScore(vector<int>& nums1, vector<int>& nums2, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 2386: Find the K-Sum of an Array
   ========================================================= */

namespace p2386 {

    long long kSum(vector<int>& nums, int k) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 字典树（Trie）
   ---------------------------------------------------------
   208.  Implement Trie (Prefix Tree)
   1455. Check If a Word Occurs As a Prefix of Any Word in a Sentence
   648.  Replace Words
   211.  Design Add and Search Words Data Structure
   2longest. Longest Word With All Prefixes
   2416. Sum of Prefix Scores of Strings
   745.  Prefix and Suffix Search
   1268. Search Suggestions System
   676.  Implement Magic Dictionary
   472.  Concatenated Words
   421.  Maximum XOR of Two Numbers in an Array
   1803. Count Pairs With XOR in a Range
   --------------------------------------------------------- */

/* =========================================================
   Problem 208: Implement Trie (Prefix Tree)
   ========================================================= */

namespace p208 {

    class Trie {
    public:
        Trie() {
            // implementation
        }

        void insert(string word) {
            // implementation
        }

        bool search(string word) {
            // implementation
        }

        bool startsWith(string prefix) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 1455: Check If a Word Occurs As a Prefix of Any Word in a Sentence
   ========================================================= */

namespace p1455 {

    int isPrefixOfWord(string sentence, string searchWord) {
        // implementation
    }

}

/* =========================================================
   Problem 648: Replace Words
   ========================================================= */

namespace p648 {

    string replaceWords(vector<string>& dictionary, string sentence) {
        // implementation
    }

}

/* =========================================================
   Problem 211: Design Add and Search Words Data Structure
   ========================================================= */

namespace p211 {

    class WordDictionary {
    public:
        WordDictionary() {
            // implementation
        }

        void addWord(string word) {
            // implementation
        }

        bool search(string word) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 2416: Sum of Prefix Scores of Strings
   ========================================================= */

namespace p2416 {

    vector<int> sumPrefixScores(vector<string>& words) {
        // implementation
    }

}

/* =========================================================
   Problem 745: Prefix and Suffix Search
   ========================================================= */

namespace p745 {

    class WordFilter {
    public:
        WordFilter(vector<string>& words) {
            // implementation
        }

        int f(string pref, string suff) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 1268: Search Suggestions System
   ========================================================= */

namespace p1268 {

    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        // implementation
    }

}

/* =========================================================
   Problem 676: Implement Magic Dictionary
   ========================================================= */

namespace p676 {

    class MagicDictionary {
    public:
        MagicDictionary() {
            // implementation
        }

        void buildDict(vector<string> dictionary) {
            // implementation
        }

        bool search(string searchWord) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 472: Concatenated Words
   ========================================================= */

namespace p472 {

    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        // implementation
    }

}

/* =========================================================
   Problem 421: Maximum XOR of Two Numbers in an Array
   ========================================================= */

namespace p421 {

    int findMaximumXOR(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 1803: Count Pairs With XOR in a Range
   ========================================================= */

namespace p1803 {

    int countPairs(vector<int>& nums, int low, int high) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 并查集（Union-Find / Disjoint Set Union）
   ---------------------------------------------------------
   547.  Number of Provinces
   1971. Find if Path Exists in Graph
   684.  Redundant Connection
   685.  Redundant Connection II
   721.  Accounts Merge
   990.  Satisfiability of Equality Equations
   1061. Lexicographically Smallest Equivalent String
   2316. Count Unreachable Pairs of Nodes in an Undirected Graph
   2685. Count the Number of Complete Components
   2092. Find All People With Secret
   1579. Remove Max Number of Edges to Keep Graph Fully Traversable
   778.  Swim in Rising Water
   765.  Couples Holding Hands
   --------------------------------------------------------- */

/* =========================================================
   Problem 547: Number of Provinces
   ========================================================= */

namespace p547 {

    int findCircleNum(vector<vector<int>>& isConnected) {
        // implementation
    }

}

/* =========================================================
   Problem 1971: Find if Path Exists in Graph
   ========================================================= */

namespace p1971 {

    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        // implementation
    }

}

/* =========================================================
   Problem 684: Redundant Connection
   ========================================================= */

namespace p684 {

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        // implementation
    }

}

/* =========================================================
   Problem 685: Redundant Connection II
   ========================================================= */

namespace p685 {

    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
        // implementation
    }

}

/* =========================================================
   Problem 721: Accounts Merge
   ========================================================= */

namespace p721 {

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        // implementation
    }

}

/* =========================================================
   Problem 990: Satisfiability of Equality Equations
   ========================================================= */

namespace p990 {

    bool equationsPossible(vector<string>& equations) {
        // implementation
    }

}

/* =========================================================
   Problem 1061: Lexicographically Smallest Equivalent String
   ========================================================= */

namespace p1061 {

    string smallestEquivalentString(string s1, string s2, string baseStr) {
        // implementation
    }

}

/* =========================================================
   Problem 2316: Count Unreachable Pairs of Nodes in an Undirected Graph
   ========================================================= */

namespace p2316 {

    long long countPairs(int n, vector<vector<int>>& edges) {
        // implementation
    }

}

/* =========================================================
   Problem 2685: Count the Number of Complete Components
   ========================================================= */

namespace p2685 {

    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        // implementation
    }

}

/* =========================================================
   Problem 2092: Find All People With Secret
   ========================================================= */

namespace p2092 {

    vector<int> findAllPeople(int n, vector<vector<int>>& meetings, int firstPerson) {
        // implementation
    }

}

/* =========================================================
   Problem 1579: Remove Max Number of Edges to Keep Graph Fully Traversable
   ========================================================= */

namespace p1579 {

    int maxNumEdgesToRemove(int n, vector<vector<int>>& edges) {
        // implementation
    }

}

/* =========================================================
   Problem 778: Swim in Rising Water
   ========================================================= */

namespace p778 {

    int swimInWater(vector<vector<int>>& grid) {
        // implementation
    }

}

/* =========================================================
   Problem 765: Couples Holding Hands
   ========================================================= */

namespace p765 {

    int minSwapsCouples(vector<int>& row) {
        // implementation
    }

}

/* ---------------------------------------------------------
   § 树状数组（Binary Indexed Tree / Fenwick Tree）
   ---------------------------------------------------------
   307.  Range Sum Query - Mutable
   315.  Count of Smaller Numbers After Self
   493.  Reverse Pairs
   327.  Count of Range Sum
   1395. Count Number of Teams
   2179. Count Good Triplets in an Array
   308.  Range Sum Query 2D - Mutable
   --------------------------------------------------------- */

/* =========================================================
   Problem 307: Range Sum Query - Mutable
   ========================================================= */

namespace p307 {

    class NumArray {
    public:
        NumArray(vector<int>& nums) {
            // implementation
        }

        void update(int index, int val) {
            // implementation
        }

        int sumRange(int left, int right) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 315: Count of Smaller Numbers After Self
   ========================================================= */

namespace p315 {

    vector<int> countSmaller(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 493: Reverse Pairs
   ========================================================= */

namespace p493 {

    int reversePairs(vector<int>& nums) {
        // implementation
    }

}

/* =========================================================
   Problem 327: Count of Range Sum
   ========================================================= */

namespace p327 {

    int countRangeSum(vector<int>& nums, int lower, int upper) {
        // implementation
    }

}

/* =========================================================
   Problem 1395: Count Number of Teams
   ========================================================= */

namespace p1395 {

    int numTeams(vector<int>& rating) {
        // implementation
    }

}

/* =========================================================
   Problem 2179: Count Good Triplets in an Array
   ========================================================= */

namespace p2179 {

    long long goodTriplets(vector<int>& nums1, vector<int>& nums2) {
        // implementation
    }

}

/* =========================================================
   Problem 308: Range Sum Query 2D - Mutable
   ========================================================= */

namespace p308 {

    class NumMatrix {
    public:
        NumMatrix(vector<vector<int>>& matrix) {
            // implementation
        }

        void update(int row, int col, int val) {
            // implementation
        }

        int sumRegion(int row1, int col1, int row2, int col2) {
            // implementation
        }
    };

}

/* ---------------------------------------------------------
   § 线段树（Segment Tree）
   ---------------------------------------------------------
   307.  Range Sum Query - Mutable  (see BIT section)
   699.  Falling Squares
   729.  My Calendar I
   731.  My Calendar II
   732.  My Calendar III
   715.  Range Module
   2276. Count Integers in Intervals
   1622. Fancy Sequence
   218.  The Skyline Problem
   2407. Longest Increasing Subsequence II
   1157. Online Majority Element In Subarray
   2213. Longest Substring of One Repeating Character
   2569. Handling Sum Queries After Update
   2736. Maximum Sum Queries
   --------------------------------------------------------- */

/* =========================================================
   Problem 699: Falling Squares
   ========================================================= */

namespace p699 {

    vector<int> fallingSquares(vector<vector<int>>& positions) {
        // implementation
    }

}

/* =========================================================
   Problem 729: My Calendar I
   ========================================================= */

namespace p729 {

    class MyCalendar {
    public:
        MyCalendar() {
            // implementation
        }

        bool book(int start, int end) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 731: My Calendar II
   ========================================================= */

namespace p731 {

    class MyCalendarTwo {
    public:
        MyCalendarTwo() {
            // implementation
        }

        bool book(int start, int end) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 732: My Calendar III
   ========================================================= */

namespace p732 {

    class MyCalendarThree {
    public:
        MyCalendarThree() {
            // implementation
        }

        int book(int startTime, int endTime) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 715: Range Module
   ========================================================= */

namespace p715 {

    class RangeModule {
    public:
        RangeModule() {
            // implementation
        }

        void addRange(int left, int right) {
            // implementation
        }

        bool queryRange(int left, int right) {
            // implementation
        }

        void removeRange(int left, int right) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 2276: Count Integers in Intervals
   ========================================================= */

namespace p2276 {

    class CountIntervals {
    public:
        CountIntervals() {
            // implementation
        }

        void add(int left, int right) {
            // implementation
        }

        int count() {
            // implementation
        }
    };

}

/* =========================================================
   Problem 1622: Fancy Sequence
   ========================================================= */

namespace p1622 {

    class Fancy {
    public:
        Fancy() {
            // implementation
        }

        void append(int val) {
            // implementation
        }

        void addAll(int inc) {
            // implementation
        }

        void multAll(int m) {
            // implementation
        }

        int getIndex(int idx) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 218: The Skyline Problem
   ========================================================= */

namespace p218 {

    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        // implementation
    }

}

/* =========================================================
   Problem 2407: Longest Increasing Subsequence II
   ========================================================= */

namespace p2407 {

    int lengthOfLIS(vector<int>& nums, int k) {
        // implementation
    }

}

/* =========================================================
   Problem 1157: Online Majority Element In Subarray
   ========================================================= */

namespace p1157 {

    class MajorityChecker {
    public:
        MajorityChecker(vector<int>& arr) {
            // implementation
        }

        int query(int left, int right, int threshold) {
            // implementation
        }
    };

}

/* =========================================================
   Problem 2213: Longest Substring of One Repeating Character
   ========================================================= */

namespace p2213 {

    vector<int> longestRepeating(string s, string queryCharacters, vector<int>& queryIndices) {
        // implementation
    }

}

/* =========================================================
   Problem 2569: Handling Sum Queries After Update
   ========================================================= */

namespace p2569 {

    vector<long long> handleQuery(vector<int>& nums1, vector<int>& nums2, vector<vector<int>>& queries) {
        // implementation
    }

}

/* =========================================================
   Problem 2736: Maximum Sum Queries
   ========================================================= */

namespace p2736 {

    vector<int> maximumSumQueries(vector<int>& nums1, vector<int>& nums2, vector<vector<int>>& queries) {
        // implementation
    }

}
