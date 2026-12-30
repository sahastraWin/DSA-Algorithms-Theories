# 📘 Dynamic Programming — Algorithms and Programs

> 🎯 After these notes you can write a complete, tested program for every classic DP problem, explain its state and transition, and name the variants an interviewer may ask next.

> 💡 For each problem you find the short theory and snippet, then complete runnable programs. Each program names its file in `DSA Patterns/DP/`, and the code there is identical. The general theory, recognition tables and design rules are in the **DP** notes.

> ⚠️ Corrections made while merging: several source programs were wrong and are fixed here (domino profile DP, broken profile, dominoes + trominoes, subsets with AND = 0, lucky numbers, Zuma, two robots, pairs with XOR ≤ K, maximum subarray with updates). Wrong sample outputs were corrected too. All programs compile with C++17, and 67 of them were also compared with brute-force solutions on random inputs.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["DP algorithms"] --> B["Sequences"]
  A --> C["Choices"]
  A --> D["Structures"]
  A --> E["Speed-ups"]
  B --> B1["Linear, strings, interval"]
  C --> C1["Knapsack, bitmask, digit, greedy"]
  D --> D1["Grid, tree, graph, tiling, multi-dim"]
  E --> E1["Prefix sums, deque, trees, CHT, Knuth, D&C, matrices"]
```

## 🟡 Linear DP

### 1. Fibonacci / Climbing Stairs

**Theory:** The simplest DP pattern — 1D recurrence. Current state depends on a fixed number of previous states. Climbing stairs: reach step i either from step i-1 (1 step) or i-2 (2 steps). The key insight: overlapping subproblems make recursion exponential but DP makes it O(n).

3 representations of the same idea:

```cpp
// Top-down (memo)
int memo[MAXN] = {};
int climb(int n){ return n<=1 ? n : memo[n] ? memo[n] : memo[n]=climb(n-1)+climb(n-2); }

// Bottom-up tabulation
int dp[MAXN]; dp[0]=1; dp[1]=1;
for(int i=2;i<=n;i++) dp[i]=dp[i-1]+dp[i-2];

// Space optimized O(1)
int a=1, b=1;
for(int i=2;i<=n;i++){ int c=a+b; a=b; b=c; }
```

📌 Problem: cost[i] is the cost to step on stair i. You can climb 1 or 2 steps at a time. Find the minimum cost to reach the top.

🔎 Walkthrough (cost = [10, 15, 20, 0]):

```text
dp[0] = 10                          → cost to stand on stair 0
dp[1] = 15                          → cost to stand on stair 1
dp[2] = min(10, 15) + 20 = 30
dp[3] = min(15, 30) + 0  = 15
Answer = min(dp[2], dp[3]) = 15
```

🧮 Recurrence:

```text
dp[i] = cost[i] + min(dp[i-1], dp[i-2])
Base:   dp[0] = cost[0], dp[1] = cost[1]
Answer: min(dp[n-1], dp[n-2])
```

#### 💻 Min Cost Climbing Stairs

> 📁 `DSA Patterns/DP/Patterns/01_Min_Cost_Climbing_Stairs.cpp`

```cpp file="DP/Patterns/01_Min_Cost_Climbing_Stairs.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/01_Fibonacci_ClimbingStairs.cpp`

```cpp file="DP/Exercises/01_Fibonacci_ClimbingStairs.cpp"
```

### 2. House Robber / Maximum-Weight Independent Set

**Theory:** Cannot pick adjacent elements. At each index i, choose: skip i (take dp[i-1]) or rob i (take val[i] + dp[i-2]). The recurrence captures that robbing i means i-1 must be skipped. Classic "include/exclude" DP pattern.

```cpp
// dp[i] = max loot using first i houses
vector<int> dp(n+1, 0);
dp[1] = a[0];
for(int i=2;i<=n;i++)
    dp[i] = max(dp[i-1], a[i-1] + dp[i-2]);

// Space O(1):
int prev2=0, prev1=0;
for(int x : a){ int cur=max(prev1, x+prev2); prev2=prev1;
prev1=cur; }
```

> 💡 Variation: Circular array (first and last are adjacent) → solve twice: once excluding first element, once excluding last, take max.

📌 Problem: Given nums[], you can’t rob two adjacent houses. Maximize the total stolen.

💡 Intuition: At each house you either rob it (and add the best up to i-2) or skip it (and keep the best up to i-1).

```text
dp[i] = max(dp[i-1], dp[i-2] + nums[i])
Base: dp[0] = nums[0], dp[1] = max(nums[0], nums[1])
```

#### 💻 House Robber

> 📁 `DSA Patterns/DP/Patterns/02_House_Robber.cpp`

```cpp file="DP/Patterns/02_House_Robber.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/02_HouseRobber_MaxWeightIS.cpp`

```cpp file="DP/Exercises/02_HouseRobber_MaxWeightIS.cpp"
```

### 3. Longest Increasing Subsequence (LIS) 🔥

**Theory:** Find the longest strictly increasing subsequence. Two approaches:

**O(n²) DP:** dp[i] = LIS ending at index i. For each i, look back at all j < i where a[j] < a[i].

**O(n log n) Patience Sorting:** Maintain a tails[] array where tails[k] = smallest tail element of all increasing subsequences of length k+1. Binary search to place each element.

```cpp
// O(n²) DP
vector<int> dp(n, 1);
for(int i=1;i<n;i++)
    for(int j=0;j<i;j++)
        if(a[j]<a[i]) dp[i]=max(dp[i], dp[j]+1);
int ans = *max_element(dp.begin(), dp.end());

// O(n log n) — patience sorting
vector<int> tails;
for(int x : a){
    auto it = lower_bound(tails.begin(), tails.end(), x);
    if(it==tails.end()) tails.push_back(x);
    else *it = x;
}
int lis = tails.size();
```

| Approach | Time | Space |
|---|---|---|
| DP | O(n²) | O(n) |
| Patience Sort | O(n log n) | O(n) |

📌 Problem: Find the length of the longest strictly increasing subsequence of nums[].

💡 Intuition: For each i, look at every j < i. If nums[j] < nums[i], element i can extend the subsequence ending at j.

```text
dp[i] = max(dp[j] + 1) for all j < i where nums[j] < nums[i]
Base: dp[i] = 1
```

⚡ O(n log n) key insight (Patience Sorting): Keep a tails[] array where tails[k] is the smallest tail of all increasing subsequences of length k+1. This array is always sorted, so you can binary search it.

#### 💻 LIS both versions

> 📁 `DSA Patterns/DP/Patterns/03_LIS_both_versions.cpp`

```cpp file="DP/Patterns/03_LIS_both_versions.cpp"
```

🔎 Dry run nums = [10, 9, 2, 5, 3, 7, 101, 18]:

```text
i=0: push 10        → tails = [10]
i=1: replace 10→9   → tails = [9]
i=2: replace 9→2    → tails = [2]
i=3: push 5         → tails = [2, 5]
i=4: replace 5→3    → tails = [2, 3]
i=5: push 7         → tails = [2, 3, 7]
i=6: push 101       → tails = [2, 3, 7, 101]
i=7: replace 101→18 → tails = [2, 3, 7, 18]
Answer = tails.size() = 4 ✅
```

#### 💻 LIS Quadratic

> 📁 `DSA Patterns/DP/Greedy/01_LIS_Quadratic.cpp`

```cpp file="DP/Greedy/01_LIS_Quadratic.cpp"
```

#### 💻 LIS Patience Sorting

> 📁 `DSA Patterns/DP/Greedy/02_LIS_Patience_Sorting.cpp`

```cpp file="DP/Greedy/02_LIS_Patience_Sorting.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/03_LongestIncreasingSubsequence.cpp`

```cpp file="DP/Exercises/03_LongestIncreasingSubsequence.cpp"
```

### 4. Russian Doll Envelopes

**Theory:** 2D LIS. Envelope j fits inside i if both width AND height are strictly larger. Sort by width ascending, but when widths are equal sort by height descending — this prevents using two envelopes of the same width. Then run O(n log n) LIS on heights only.

```cpp
sort(env.begin(), env.end(), [](auto& a, auto& b){
    return a[0]!=b[0] ? a[0]<b[0] : a[1]>b[1]; // width asc, height desc for ties
});
vector<int> tails;
for(auto& e : env){
    auto it=lower_bound(tails.begin(),tails.end(),e[1]);
    if(it==tails.end()) tails.push_back(e[1]);
    else *it=e[1];
}
return tails.size();
```

> 🧠 The descending height sort for equal widths is the crucial trick — prevents picking multiple envelopes of same width.

#### 💻 Russian Doll Envelopes

> 📁 `DSA Patterns/DP/Greedy/04_Russian_Doll_Envelopes.cpp`

```cpp file="DP/Greedy/04_Russian_Doll_Envelopes.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/04_RussianDollEnvelopes.cpp`

```cpp file="DP/Exercises/04_RussianDollEnvelopes.cpp"
```

### 🎤 Interview Q&A

**Q1. Climbing Stairs, House Robber and LIS are all linear DP. What is different about their states?**
In Climbing Stairs and House Robber the state describes a whole prefix: dp[i] is the best answer using the first i elements, and only one or two earlier states are needed. In LIS the state must end exactly at element i, because to extend a subsequence I need to know its last value. So the transition looks at all earlier j, and the answer is the maximum over all states, not dp[n−1]. Choosing between "best in the prefix" and "best ending here" is the first decision in any linear DP.

**Q2. How do you recover the chosen elements and not only the best value?**
Either store the decision for each state, such as parent[i] = j in LIS, or compare values afterwards: in House Robber, if dp[i] equals dp[i−1], house i was skipped, otherwise it was taken and I jump to i−2. Then walk back from the state that gave the answer and reverse the list. This needs the full table, so it cannot be combined with the rolling-variable version.

## 🟠 Strings and Sequences

### 5. Longest Common Subsequence (LCS)

**Theory:** Find the longest subsequence (not necessarily contiguous) present in both strings. dp[i][j] = LCS of s1[0..i-1] and s2[0..j-1]. If characters match, extend; else take max of skipping either character.

```cpp
vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
for(int i=1;i<=n;i++)
    for(int j=1;j<=m;j++)
        dp[i][j] = s1[i-1]==s2[j-1] ? dp[i-1][j-1]+1
                                     : max(dp[i-1][j], dp[i][j-1]);
// ans = dp[n][m]
```

> 💡 LCS ↔ LIS connection: LCS of two sequences = LIS on mapped indices. Also: min edits = n + m - 2×LCS.

#### 💻 Longest Common Subsequence

> 📁 `DSA Patterns/DP/Strings/01_Longest_Common_Subsequence.cpp`

```cpp file="DP/Strings/01_Longest_Common_Subsequence.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/05_LongestCommonSubsequence.cpp`

```cpp file="DP/Exercises/05_LongestCommonSubsequence.cpp"
```

### 6. Edit Distance (Levenshtein)

**Theory:** Minimum insert/delete/replace to transform string A → B. dp[i][j] = edit distance between a[0..i-1] and b[0..j-1]. Three transitions: insert (dp[i][j-1]+1), delete (dp[i-1][j]+1), replace (dp[i-1][j-1] + (a[i]≠b[j])).

```cpp
vector<vector<int>> dp(n+1, vector<int>(m+1));
for(int i=0;i<=n;i++) dp[i][0]=i;
for(int j=0;j<=m;j++) dp[0][j]=j;
for(int i=1;i<=n;i++)
    for(int j=1;j<=m;j++)
        dp[i][j] = a[i-1]==b[j-1] ? dp[i-1][j-1]
                 : 1+min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
```

#### 💻 Edit Distance

> 📁 `DSA Patterns/DP/Strings/02_Edit_Distance.cpp`

```cpp file="DP/Strings/02_Edit_Distance.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/06_EditDistance.cpp`

```cpp file="DP/Exercises/06_EditDistance.cpp"
```

### 7. Longest Palindromic Subsequence

**Theory:** LPS of string s = LCS(s, reverse(s)). Or use interval DP: dp[i][j] = LPS of s[i..j]. If s[i]==s[j], LPS = dp[i+1][j-1]+2. Else max(dp[i+1][j], dp[i][j-1]).

```cpp
vector<vector<int>> dp(n, vector<int>(n, 0));
for(int i=0;i<n;i++) dp[i][i]=1; // single char is palindrome
for(int len=2;len<=n;len++)
    for(int i=0;i+len-1<n;i++){
        int j=i+len-1;
        dp[i][j] = s[i]==s[j] ? dp[i+1][j-1]+2
                               : max(dp[i+1][j], dp[i][j-1]);
    }
// ans = dp[0][n-1]
```

#### 💻 Longest Palindromic Subsequence

> 📁 `DSA Patterns/DP/Strings/03_Longest_Palindromic_Subsequence.cpp`

```cpp file="DP/Strings/03_Longest_Palindromic_Subsequence.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/07_LongestPalindromicSubsequence.cpp`

```cpp file="DP/Exercises/07_LongestPalindromicSubsequence.cpp"
```

### 8. Minimum Insertions to Make a Palindrome

#### 💻 Minimum Insertions for Palindrome

> 📁 `DSA Patterns/DP/Strings/04_Minimum_Insertions_for_Palindrome.cpp`

```cpp file="DP/Strings/04_Minimum_Insertions_for_Palindrome.cpp"
```

### 9. Longest Palindromic Substring

#### 💻 Longest Palindromic Substring

> 📁 `DSA Patterns/DP/Strings/05_Longest_Palindromic_Substring.cpp`

```cpp file="DP/Strings/05_Longest_Palindromic_Substring.cpp"
```

### 10. Wildcard / Regex Matching

**Theory:** Match string s against pattern p with wildcards.

- Wildcard: ? = any single char, \* = any sequence (including empty)
- Regex: . = any single char, \* = zero or more of preceding char

```cpp
// Wildcard matching
vector<vector<bool>> dp(n+1, vector<bool>(m+1, false));
dp[0][0]=true;
for(int j=1;j<=m;j++) dp[0][j]=dp[0][j-1]&&p[j-1]=='*';
for(int i=1;i<=n;i++) for(int j=1;j<=m;j++){
    if(p[j-1]=='*') dp[i][j]=dp[i-1][j]||dp[i][j-1]; // use* or skip*
    else dp[i][j]=dp[i-1][j-1]&&(p[j-1]=='?'||s[i-1]==p[j-1]);
}

// Regex matching (p[j-1]=='*' means zero or more of p[j-2])
// dp[i][j] = s[0..i-1] matches p[0..j-1]
// if p[j-1]=='*': dp[i][j]=dp[i][j-2](zero occurrences) || (match(s[i-1],p[j-2])&&dp[i-1][j])
```

#### 💻 Wildcard Matching

> 📁 `DSA Patterns/DP/Strings/10_Wildcard_Matching.cpp`

```cpp file="DP/Strings/10_Wildcard_Matching.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/08_WildcardRegexMatching.cpp`

```cpp file="DP/Exercises/08_WildcardRegexMatching.cpp"
```

### 11. Distinct Subsequences

**Theory:** Count the number of times string T appears as a subsequence in string S. dp[i][j] = number of ways T[0..j-1] appears in S[0..i-1]. If characters match: can either use S[i] to match T[j], or skip S[i]. Else: must skip S[i].

```cpp
vector<vector<long long>> dp(n+1, vector<long long>(m+1, 0));
for(int i=0;i<=n;i++) dp[i][0]=1; // empty T is subsequence of any prefix
for(int i=1;i<=n;i++)
    for(int j=1;j<=m;j++)
        dp[i][j] = dp[i-1][j] + (s[i-1]==t[j-1] ? dp[i-1][j-1] : 0);
// ans = dp[n][m]
```

#### 💻 Distinct Subsequences

> 📁 `DSA Patterns/DP/Strings/07_Distinct_Subsequences.cpp`

```cpp file="DP/Strings/07_Distinct_Subsequences.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/09_DistinctSubsequences.cpp`

```cpp file="DP/Exercises/09_DistinctSubsequences.cpp"
```

### 12. Word Break

#### 💻 Word Break

> 📁 `DSA Patterns/DP/Strings/06_Word_Break.cpp`

```cpp file="DP/Strings/06_Word_Break.cpp"
```

### 13. Shortest Common Supersequence

#### 💻 Shortest Common Supersequence

> 📁 `DSA Patterns/DP/Strings/08_Shortest_Common_Supersequence.cpp`

```cpp file="DP/Strings/08_Shortest_Common_Supersequence.cpp"
```

### 🎤 Interview Q&A

**Q1. Subsequence or substring: how does the recurrence change?**
A subsequence may skip characters, so when the characters differ I carry the best value forward: max(dp[i−1][j], dp[i][j−1]). A substring must be contiguous, so a mismatch resets the state to 0, and dp[i][j] means "the common part that ends exactly here". Because of that, the subsequence answer is in the last cell, while the substring answer is the maximum over the whole table.

**Q2. Word Break: what is the complexity, and how can it be improved?**
dp[i] is true if some j < i has dp[j] true and s[j..i−1] is in the dictionary. That is O(N²) pairs, and each substring check costs O(L) for hashing or copying, so O(N²·L). If the longest word has length L, j only needs to go back L steps, which gives O(N·L²). A trie walked from each reachable position avoids building substrings and gives O(N·L). To list all sentences, use memoised backtracking, since the number of sentences can be exponential.

## 🔵 Knapsack Variants

### 14. 0/1 Knapsack

**Theory:** Each item can be taken at most once. dp[i][w] = max value using first i items with capacity w. For each item, either skip it or take it (if weight fits). Traverse weights right to left in 1D optimization to prevent using same item twice.

```cpp
// 2D — O(n×W) space
for(int i=1;i<=n;i++)
    for(int w=0;w<=W;w++)
        dp[i][w]=w>=wt[i] ? max(dp[i-1][w], val[i]+dp[i-1][w-wt[i]]) : dp[i-1][w];

// 1D space optimized — MUST go right to left
vector<int> dp(W+1, 0);
for(int i=0;i<n;i++)
    for(int w=W;w>=wt[i];w--) // right to left!
        dp[w]=max(dp[w], val[i]+dp[w-wt[i]]);
```

> ⚠️ Right-to-left traversal ensures each item used at most once. Left-to-right → unbounded knapsack.

```text
dp[i][w] = max( dp[i-1][w],                              // skip item
                dp[i-1][w - weight[i]] + value[i] )      // take item (if it fits)
Base: dp[0][w] = 0
```

#### 💻 Knapsack 0-1

> 📁 `DSA Patterns/DP/Patterns/07_Knapsack_0_1.cpp`

```cpp file="DP/Patterns/07_Knapsack_0_1.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/10_Knapsack01.cpp`

```cpp file="DP/Exercises/10_Knapsack01.cpp"
```

### 15. Unbounded Knapsack

**Theory:** Each item can be taken unlimited times. Same as 0/1 but traverse weights left to right — when computing dp[w], dp[w-wt] already includes the current item, allowing repetition.

```cpp
vector<int> dp(W+1, 0);
for(int i=0;i<n;i++)
    for(int w=wt[i];w<=W;w++) // left to right!
        dp[w]=max(dp[w], val[i]+dp[w-wt[i]]);
```

```text
dp[w] = max over items i with weight[i] <= w: dp[w - weight[i]] + value[i]
```

#### 💻 Unbounded Knapsack

> 📁 `DSA Patterns/DP/Patterns/08_Unbounded_Knapsack.cpp`

```cpp file="DP/Patterns/08_Unbounded_Knapsack.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/11_UnboundedKnapsack.cpp`

```cpp file="DP/Exercises/11_UnboundedKnapsack.cpp"
```

### 16. Bounded Knapsack (Binary Splitting)

Each item i can be used at most cnt[i] times. The naive approach costs O(n·W·max\_cnt), which is too slow.

🔧 Binary split trick: split cnt[i] into bundles of sizes 1, 2, 4, …, remainder. These bundles can form any count from 0 to cnt[i], and each bundle is treated as a 0/1 item.

#### 💻 Bounded Knapsack Binary Split

> 📁 `DSA Patterns/DP/Patterns/09_Bounded_Knapsack_Binary_Split.cpp`

```cpp file="DP/Patterns/09_Bounded_Knapsack_Binary_Split.cpp"
```

### 17. Grouped Knapsack

From each group, choose at most one item.

#### 💻 Grouped Knapsack

> 📁 `DSA Patterns/DP/Patterns/10_Grouped_Knapsack.cpp`

```cpp file="DP/Patterns/10_Grouped_Knapsack.cpp"
```

### 18. Coin Change (Minimum Coins)

**Theory:** Unbounded knapsack variant. dp[amt] = min coins to make amount amt. Initialize to ∞, dp[0]=0. For each coin, if using it reduces coins needed, update.

```cpp
vector<int> dp(amount+1, INT_MAX);
dp[0]=0;
for(int amt=1;amt<=amount;amt++)
    for(int c : coins)
        if(c<=amt && dp[amt-c]!=INT_MAX)
            dp[amt]=min(dp[amt], 1+dp[amt-c]);
// ans = dp[amount] (INT_MAX if impossible)
```

> 💡 Count ways (not min coins): dp[0]=1, dp[amt]+=dp[amt-c] — this counts combinations.

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/12_CoinChange_MinCoins.cpp`

```cpp file="DP/Exercises/12_CoinChange_MinCoins.cpp"
```

### 19. Subset Sum / Equal Partition

**Theory:** Can we pick a subset summing to exactly target? Boolean DP. dp[s] = true if sum s is achievable. For each number, check all sums from right to left (like 0/1 knapsack). Equal partition: check if total sum is even, then find subset summing to total/2.

```cpp
vector<bool> dp(target+1, false);
dp[0]=true;
for(int x : nums)
    for(int s=target;s>=x;s--) // right to left
        dp[s]=dp[s]||dp[s-x];
// ans = dp[target]

// Equal partition:
int sum=accumulate(nums.begin(),nums.end(),0);
if(sum%2) return false;
// run subset sum with target=sum/2
```

📌 Problem: Can the array be split into two subsets with equal sums?

💡 Insight: This asks whether a subset with sum total/2 exists, which is a boolean 0/1 Knapsack.

#### 💻 Partition Equal Subset Sum

> 📁 `DSA Patterns/DP/Patterns/11_Partition_Equal_Subset_Sum.cpp`

```cpp file="DP/Patterns/11_Partition_Equal_Subset_Sum.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/13_SubsetSum_Partition.cpp`

```cpp file="DP/Exercises/13_SubsetSum_Partition.cpp"
```

### 20. 0/1 Knapsack with Two Constraints

#### 💻 Knapsack with Two Constraints

> 📁 `DSA Patterns/DP/Multidimensional/01_Knapsack_with_Two_Constraints.cpp`

```cpp file="DP/Multidimensional/01_Knapsack_with_Two_Constraints.cpp"
```

### 21. Knapsack with Exactly K Items

#### 💻 Knapsack with Exactly K Items

> 📁 `DSA Patterns/DP/Multidimensional/05_Knapsack_with_Exactly_K_Items.cpp`

```cpp file="DP/Multidimensional/05_Knapsack_with_Exactly_K_Items.cpp"
```

### 🎤 Interview Q&A

**Q1. How does binary splitting make bounded knapsack faster, and why is it correct?**
If an item can be used up to c times, replace it with bundles of 1, 2, 4, … copies and one last bundle with the remainder. Any count from 0 to c can be written as a sum of some of these bundles, and no selection can exceed c, because the bundle sizes add up to exactly c. Each bundle is then a normal 0/1 item. The number of items per type drops from c to about log c, so the total is O(W · Σ log c). A monotonic deque for each remainder class improves it to O(N·W).

**Q2. In grouped knapsack, why is the item loop inside the capacity loop?**
At most one item per group is allowed. For each group I go through capacities from high to low, and for each capacity I try all items of the group, always reading dp[w − weight] from before this group. If the item loop were outside the capacity loop, a second item of the same group could be added on top of the first one. The order "group, capacity backward, item" prevents that.

## 🟢 Grid and Matrix

### 22. Minimum Path Sum

**Theory:** Find cheapest path from top-left to bottom-right (only right/down moves). dp[i][j] = min cost to reach cell (i,j). Comes from either top or left — take the min.

```cpp
for(int i=0;i<n;i++) for(int j=0;j<m;j++){
    if(!i && !j) continue;
    else if(!i) dp[i][j]+=dp[i][j-1];
    else if(!j) dp[i][j]+=dp[i-1][j];
    else dp[i][j]+=min(dp[i-1][j], dp[i][j-1]);
}
// ans = dp[n-1][m-1]
```

#### 💻 Minimum Path Sum

> 📁 `DSA Patterns/DP/Patterns/12_Minimum_Path_Sum.cpp`

```cpp file="DP/Patterns/12_Minimum_Path_Sum.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/14_MinimumPathSum.cpp`

```cpp file="DP/Exercises/14_MinimumPathSum.cpp"
```

### 23. Unique Paths (with Obstacles)

**Theory:** Count paths top-left to bottom-right (right/down only). If cell is obstacle, dp=0. Else sum from top and left. Without obstacles: dp[i][j] = C(i+j, i) — combinatorial formula.

```cpp
vector<vector<int>> dp(n, vector<int>(m, 0));
dp[0][0]=(grid[0][0]==0);
for(int i=0;i<n;i++) for(int j=0;j<m;j++){
    if(grid[i][j]==1){ dp[i][j]=0; continue; }
    if(i) dp[i][j]+=dp[i-1][j];
    if(j) dp[i][j]+=dp[i][j-1];
}
```

📌 Problem: 1 marks a blocked cell. Count the paths from (0,0) to (m-1,n-1).

#### 💻 Unique Paths with Obstacles

> 📁 `DSA Patterns/DP/Patterns/13_Unique_Paths_with_Obstacles.cpp`

```cpp file="DP/Patterns/13_Unique_Paths_with_Obstacles.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/15_UniquePaths_Obstacles.cpp`

```cpp file="DP/Exercises/15_UniquePaths_Obstacles.cpp"
```

### 24. Maximal Square

**Theory:** Find largest square sub-matrix of all 1s. dp[i][j] = side length of largest square with bottom-right corner at (i,j). If cell is 1: dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]). The min of three neighbors limits expansion in all three directions.

```cpp
int ans=0;
for(int i=0;i<n;i++) for(int j=0;j<m;j++){
    if(mat[i][j]=='1'){
        dp[i][j]= (!i||!j) ? 1 : 1+min({dp[i-1][j],dp[i][j-1],dp[i-1][j-1]});
        ans=max(ans,dp[i][j]);
    }
}
// area = ans*ans
```

📌 Problem: In a binary matrix, find the area of the largest square of 1s.

🌟 Insight:

```text
dp[r][c] = side of the largest square whose BOTTOM-RIGHT corner is (r, c)
dp[r][c] = min(dp[r-1][c], dp[r][c-1], dp[r-1][c-1]) + 1   if matrix[r][c] == '1'
         = 0                                                if matrix[r][c] == '0'
```

❓ Why min? A square of side s ending at (r,c) needs squares of side at least s-1 ending at all three neighbours.

#### 💻 Maximal Square

> 📁 `DSA Patterns/DP/Patterns/14_Maximal_Square.cpp`

```cpp file="DP/Patterns/14_Maximal_Square.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/16_MaximalSquare.cpp`

```cpp file="DP/Exercises/16_MaximalSquare.cpp"
```

### 25. Dungeon Game

**Theory:** Knight starts top-left, must reach bottom-right with HP > 0 at every step. Cells add or drain HP. DP bottom-up from bottom-right — at each cell compute minimum HP needed to continue. dp[i][j] = min HP needed when entering cell (i,j).

```cpp
int n=dungeon.size(), m=dungeon[0].size();
vector<vector<int>> dp(n+1, vector<int>(m+1, INT_MAX));
dp[n][m-1]=dp[n-1][m]=1; // boundary: need 1 HP to exit
for(int i=n-1;i>=0;i--) for(int j=m-1;j>=0;j--){
    int need=min(dp[i+1][j], dp[i][j+1])-dungeon[i][j];
    dp[i][j]=max(need, 1); // can't start with 0 or negative HP
}
// ans = dp[0][0]
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/17_DungeonGame.cpp`

```cpp file="DP/Exercises/17_DungeonGame.cpp"
```

### 26. Maximum Path Sum in a 3D Grid

#### 💻 Maximum Path Sum in 3D Grid

> 📁 `DSA Patterns/DP/Multidimensional/04_Maximum_Path_Sum_in_3D_Grid.cpp`

```cpp file="DP/Multidimensional/04_Maximum_Path_Sum_in_3D_Grid.cpp"
```

### 27. Cherry Pickup (Two Trips)

#### 💻 Cherry Pickup

> 📁 `DSA Patterns/DP/Multidimensional/03_Cherry_Pickup.cpp`

```cpp file="DP/Multidimensional/03_Cherry_Pickup.cpp"
```

### 28. Two Robots Collecting Coins

#### 💻 Two Robots Collecting Coins

> 📁 `DSA Patterns/DP/Multidimensional/09_Two_Robots_Collecting_Coins.cpp`

```cpp file="DP/Multidimensional/09_Two_Robots_Collecting_Coins.cpp"
```

### 29. Grid Paths with Exactly K Steps

#### 💻 Grid Paths with Exactly K Steps

> 📁 `DSA Patterns/DP/Multidimensional/07_Grid_Paths_with_Exactly_K_Steps.cpp`

```cpp file="DP/Multidimensional/07_Grid_Paths_with_Exactly_K_Steps.cpp"
```

### 🎤 Interview Q&A

**Q1. Why does Maximal Square take the minimum of three neighbours?**
dp[r][c] is the side of the largest square of ones whose bottom-right corner is (r, c). A square of side s here contains squares of side s−1 that end at the top, left and top-left neighbours. So s−1 cannot be larger than the smallest of the three. In the other direction, if all three are at least s−1 and the cell is 1, the union covers the full s×s square. So the side is 1 + min of the three, in O(RC) time and O(C) memory with one saved diagonal value. Summing all dp values also counts all squares of ones.

**Q2. Two agents move at the same time. How do you keep the state small?**
Write down all coordinates first, then remove what is implied. If both agents move one row per step, one row number is enough and the state is (row, c1, c2). If each step is right or down, both have made t steps, so row plus column equals t for both, and (t, r1, r2) is enough. Then only the previous step is needed, so memory falls to O(N²). The value of a cell shared by both agents must be added once.

## 🔴 Interval and Partition DP

### 30. Matrix Chain Multiplication

**Theory:** Find optimal parenthesization to minimize scalar multiplications. dp[i][j] = min cost to multiply matrices i through j. Try every split point k: cost = dp[i][k] + dp[k+1][j] + dims[i-1]×dims[k]×dims[j]. Fill by increasing interval length.

```cpp
// dims[]: matrix i has size dims[i-1] × dims[i]
for(int len=2;len<=n;len++)
    for(int i=1;i+len-1<=n;i++){
        int j=i+len-1;
        dp[i][j]=INT_MAX;
        for(int k=i;k<j;k++)
            dp[i][j]=min(dp[i][j], dp[i][k]+dp[k+1][j]+(long long)dims[i-1]*dims[k]*dims[j]);
    }
// ans = dp[1][n]
```

📌 Problem: Matrix i has size dims[i] × dims[i+1]. Find the minimum scalar multiplications needed to multiply all n matrices.

```text
dp[i][j] = min over k in [i, j-1]: dp[i][k] + dp[k+1][j] + dims[i] * dims[k+1] * dims[j+1]
Base: dp[i][i] = 0
```

#### 💻 Matrix Chain Multiplication

> 📁 `DSA Patterns/DP/Patterns/04_Matrix_Chain_Multiplication.cpp`

```cpp file="DP/Patterns/04_Matrix_Chain_Multiplication.cpp"
```

#### 💻 Matrix Chain with Split Reconstruction

> 📁 `DSA Patterns/DP/Partition/01_Matrix_Chain_with_Split_Reconstruction.cpp`

```cpp file="DP/Partition/01_Matrix_Chain_with_Split_Reconstruction.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/18_MatrixChainMultiplication.cpp`

```cpp file="DP/Exercises/18_MatrixChainMultiplication.cpp"
```

### 31. Burst Balloons 🔥

**Theory:** Popping balloon i gives nums[i-1]×nums[i]×nums[i+1] coins. After popping, neighbors change — making it hard to think forward. Reverse thinking: instead of "which to pop first", think "which to pop last" in range [i,j]. If k is popped last in range, left and right boundaries are still nums[i-1] and nums[j+1] when k is popped. Add sentinel 1s at boundaries.

```cpp
// Add 1 at both ends: nums = [1, ...original..., 1]
int n=nums.size();
// dp[i][j] = max coins bursting all balloons strictly between i and j
for(int len=1;len<=n-2;len++)
    for(int i=0;i+len+1<n;i++){
        int j=i+len+1;
        for(int k=i+1;k<j;k++) // k = last balloon to burst in (i,j)
            dp[i][j]=max(dp[i][j], dp[i][k]+dp[k][j]+(long long)nums[i]*nums[k]*nums[j]);
    }
// ans = dp[0][n-1]
```

📌 Problem: Bursting balloon i gives nums[i-1] \* nums[i] \* nums[i+1] coins. Burst all balloons and maximize the coins.

🌟 Brilliant insight (reverse thinking): Don’t ask which balloon to burst first. Ask which balloon is burst last in (i, j). Pad both ends with 1.

```text
dp[i][j] = max over k in (i+1 .. j-1):
               dp[i][k] + dp[k][j] + nums[i] * nums[k] * nums[j]
(i and j are boundaries that are NOT burst; k is the LAST one burst)
```

#### 💻 Burst Balloons

> 📁 `DSA Patterns/DP/Patterns/06_Burst_Balloons.cpp`

```cpp file="DP/Patterns/06_Burst_Balloons.cpp"
```

#### 💻 Burst Balloons

> 📁 `DSA Patterns/DP/Partition/02_Burst_Balloons.cpp`

```cpp file="DP/Partition/02_Burst_Balloons.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/19_BurstBalloons.cpp`

```cpp file="DP/Exercises/19_BurstBalloons.cpp"
```

### 32. Palindrome Partitioning II

**Theory:** Min cuts to split string so every part is a palindrome. Precompute isPalin[i][j]. Then dp[i] = min cuts for s[0..i]. For each i, try all j ≤ i — if s[j..i] is palindrome, dp[i] = min(dp[i], dp[j-1]+1).

```cpp
// Precompute palindromes
vector<vector<bool>> isPalin(n, vector<bool>(n,false));
for(int i=n-1;i>=0;i--) for(int j=i;j<n;j++)
    isPalin[i][j]=(s[i]==s[j])&&(j-i<=2||isPalin[i+1][j-1]);

vector<int> dp(n, INT_MAX);
for(int i=0;i<n;i++){
    if(isPalin[0][i]){ dp[i]=0; continue; } // whole prefix is palindrome
    for(int j=1;j<=i;j++)
        if(isPalin[j][i]) dp[i]=min(dp[i], dp[j-1]+1);
}
// ans = dp[n-1]
```

#### 💻 Palindrome Partitioning Min Cuts

> 📁 `DSA Patterns/DP/Partition/05_Palindrome_Partitioning_Min_Cuts.cpp`

```cpp file="DP/Partition/05_Palindrome_Partitioning_Min_Cuts.cpp"
```

#### 💻 Palindrome Partitioning Min Cuts

> 📁 `DSA Patterns/DP/Strings/09_Palindrome_Partitioning_Min_Cuts.cpp`

```cpp file="DP/Strings/09_Palindrome_Partitioning_Min_Cuts.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/20_PalindromePartitioningII.cpp`

```cpp file="DP/Exercises/20_PalindromePartitioningII.cpp"
```

### 33. Stone Merging (Two Piles at a Time)

#### 💻 Stone Merging

> 📁 `DSA Patterns/DP/Partition/03_Stone_Merging.cpp`

```cpp file="DP/Partition/03_Stone_Merging.cpp"
```

### 34. Minimum Cost to Merge Stones (K Piles at a Time)

📌 Problem: Each merge combines exactly K consecutive piles into one pile and costs their total. Minimize the total cost.

🔑 Observation: Merging down to one pile is possible only if (n - 1) % (K - 1) == 0.

#### 💻 Minimum Cost to Merge Stones

> 📁 `DSA Patterns/DP/Patterns/05_Minimum_Cost_to_Merge_Stones.cpp`

```cpp file="DP/Patterns/05_Minimum_Cost_to_Merge_Stones.cpp"
```

### 35. Partition an Array into K Subarrays

#### 💻 Partition Array into K Subarrays

> 📁 `DSA Patterns/DP/Partition/04_Partition_Array_into_K_Subarrays.cpp`

```cpp file="DP/Partition/04_Partition_Array_into_K_Subarrays.cpp"
```

### 36. Painter's Partition / Book Allocation

#### 💻 Painters Partition

> 📁 `DSA Patterns/DP/Multidimensional/06_Painters_Partition.cpp`

```cpp file="DP/Multidimensional/06_Painters_Partition.cpp"
```

### 37. Egg Drop

#### 💻 Egg Drop

> 📁 `DSA Patterns/DP/Partition/06_Egg_Drop.cpp`

```cpp file="DP/Partition/06_Egg_Drop.cpp"
```

### 38. Optimal Binary Search Tree

#### 💻 Optimal Binary Search Tree

> 📁 `DSA Patterns/DP/Partition/07_Optimal_Binary_Search_Tree.cpp`

```cpp file="DP/Partition/07_Optimal_Binary_Search_Tree.cpp"
```

### 39. Divide Chocolate (Maximise the Minimum)

#### 💻 Divide Chocolate

> 📁 `DSA Patterns/DP/Partition/08_Divide_Chocolate.cpp`

```cpp file="DP/Partition/08_Divide_Chocolate.cpp"
```

### 40. Zuma Game

#### 💻 Zuma Game

> 📁 `DSA Patterns/DP/Partition/09_Zuma_Game.cpp`

```cpp file="DP/Partition/09_Zuma_Game.cpp"
```

### 🎤 Interview Q&A

**Q1. Egg drop: why define the state by trials and not by floors?**
The direct state is "minimum trials for e eggs and f floors", which needs a search for the best floor and costs O(E·F²), or O(E·F·log F) with binary search. Turning the question around helps: let dp[e][t] be the largest number of floors that can be decided with e eggs and t trials. After one drop, either the egg breaks and dp[e−1][t−1] floors below can be handled, or it survives and dp[e][t−1] floors above can be handled, plus the current floor. So dp[e][t] = dp[e−1][t−1] + dp[e][t−1] + 1. The answer is the first t with dp[E][t] ≥ F, which takes O(E·t) steps.

**Q2. Why does the simple interval DP fail for the Zuma game?**
Clearing the middle of the row can bring together two or more equal balls from both sides, and the number of balls needed depends on how many equal ones are already waiting. dp[i][j] alone cannot store that. Adding a third dimension k, the number of balls equal to s[i] attached on the left, fixes it: either insert a ball, or remove the group once it has three, or clear the part up to a later equal ball and join them. This gives O(N³) time. Remove Boxes uses the same idea.

**Q3. How do you print the best parenthesisation in matrix chain multiplication?**
Store split[i][j], the k that gave the minimum. A recursive function prints one matrix when i equals j; otherwise it prints an opening bracket, calls itself for (i, k) and (k+1, j), and closes the bracket. The extra memory is O(N²), and printing takes O(N).

## 🟣 Tree DP

### 41. DFS Skeleton and Universal Tree DP Template

#### 💻 DFS Skeleton

> 📁 `DSA Patterns/DP/Trees/01_DFS_Skeleton.cpp`

```cpp file="DP/Trees/01_DFS_Skeleton.cpp"
```

#### 💻 Tree DP Template

> 📁 `DSA Patterns/DP/Trees/07_Tree_DP_Template.cpp`

```cpp file="DP/Trees/07_Tree_DP_Template.cpp"
```

### 42. Subtree Size

#### 💻 Subtree Size

> 📁 `DSA Patterns/DP/Trees/02_Subtree_Size.cpp`

```cpp file="DP/Trees/02_Subtree_Size.cpp"
```

### 43. Tree Diameter

**Theory:** Longest path between any two nodes in a tree. For each node u, the longest path through u = max depth via left child + max depth via right child. Track global max during DFS. dp[u] = max depth from u downward.

```cpp
int ans=0;
int dfs(int u, int par){
    int first=0, second=0; // two longest branches
    for(int v:adj[u]) if(v!=par){
        int d=dfs(v,u)+1;
        if(d>=first){ second=first; first=d; }
        else if(d>second) second=d;
    }
    ans=max(ans, first+second); // path through u
    return first; // longest single branch
}
```

#### 💻 Tree Diameter

> 📁 `DSA Patterns/DP/Trees/03_Tree_Diameter.cpp`

```cpp file="DP/Trees/03_Tree_Diameter.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/21_TreeDiameter.cpp`

```cpp file="DP/Exercises/21_TreeDiameter.cpp"
```

### 44. Maximum Path Sum

**Theory:** Max sum path between any two nodes (path must be connected, no revisits). For each node, compute max "gain" from each child (take max(0, childGain) — ignore negative subtrees). Path through node = node.val + leftGain + rightGain. Return only one branch up to parent.

```cpp
int ans=INT_MIN;
int dfs(TreeNode* u){
    if(!u) return 0;
    int L=max(0,dfs(u->left)), R=max(0,dfs(u->right));
    ans=max(ans, u->val+L+R); // path through u
    return u->val+max(L,R);   // return best single branch
}
```

#### 💻 Maximum Path Sum

> 📁 `DSA Patterns/DP/Trees/04_Maximum_Path_Sum.cpp`

```cpp file="DP/Trees/04_Maximum_Path_Sum.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/22_MaximumPathSum_Tree.cpp`

```cpp file="DP/Exercises/22_MaximumPathSum_Tree.cpp"
```

### 45. Independent Set / Vertex Cover

**Theory:** Vertex Cover = min set of nodes such that every edge has at least one endpoint in the set. Independent Set = max set of nodes with no two adjacent. On trees, both solvable in O(n) with DP: dp[u][0] = answer for subtree of u when u is NOT selected, dp[u][1] = when u IS selected.

```cpp
// dp[u][0] = min vertex cover, u not included → all children must be included
// dp[u][1] = min vertex cover, u included → children can be included or not
void dfs(int u, int par){
    dp[u][0]=0; dp[u][1]=1;
    for(int v:adj[u]) if(v!=par){
        dfs(v,u);
        dp[u][0]+=dp[v][1];              // u not covered → v must be
        dp[u][1]+=min(dp[v][0],dp[v][1]); // u covered → v either way
    }
}
// ans = min(dp[root][0], dp[root][1])
// Independent set: n - vertex_cover (by König's theorem on trees)
```

📌 Problem: Select nodes with maximum total value so that no two selected nodes are adjacent.

```text
dp[v][0] = sum over children c of max(dp[c][0], dp[c][1])   // v NOT selected
dp[v][1] = val[v] + sum over children c of dp[c][0]          // v selected
Base (leaf): dp[v][0] = 0, dp[v][1] = val[v]
```

#### 💻 Tree Maximum Independent Set

> 📁 `DSA Patterns/DP/Patterns/15_Tree_Maximum_Independent_Set.cpp`

```cpp file="DP/Patterns/15_Tree_Maximum_Independent_Set.cpp"
```

#### 💻 Maximum Independent Set

> 📁 `DSA Patterns/DP/Trees/05_Maximum_Independent_Set.cpp`

```cpp file="DP/Trees/05_Maximum_Independent_Set.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/23_VertexCover_IndependentSet.cpp`

```cpp file="DP/Exercises/23_VertexCover_IndependentSet.cpp"
```

### 46. Rerooting — Sum of Distances in a Tree

📌 Problem: For every node, compute the sum of distances to all other nodes.

🔑 Key insight: Recomputing from scratch for each root costs O(n²). Instead:

- 🔽 Pass 1 (DFS down): compute subtreeSize[v] and downDist[v].
- 🔼 Pass 2 (DFS up): derive each child’s answer from its parent’s answer.

#### 💻 Sum of Distances in Tree Rerooting

> 📁 `DSA Patterns/DP/Patterns/16_Sum_of_Distances_in_Tree_Rerooting.cpp`

```cpp file="DP/Patterns/16_Sum_of_Distances_in_Tree_Rerooting.cpp"
```

### 47. Tree Knapsack (K Connected Nodes)

#### 💻 Tree Knapsack Connected K Nodes

> 📁 `DSA Patterns/DP/Trees/06_Tree_Knapsack_Connected_K_Nodes.cpp`

```cpp file="DP/Trees/06_Tree_Knapsack_Connected_K_Nodes.cpp"
```

### 48. Dependency Knapsack on a Tree

📌 Problem: Each node has a weight and a value. If you select a node, you must also select its parent. Maximize the value with total weight ≤ W.

⚠️ The PDF version of this code had a merge bug. This one is corrected.

```text
f[v][w] = max value from v's subtree with v SELECTED and total weight exactly w
Merging child c: either skip it entirely (c not chosen),
                 or pick weight w2 inside it (f[c][w2], which includes c).
```

#### 💻 Tree Dependency Knapsack

> 📁 `DSA Patterns/DP/Patterns/17_Tree_Dependency_Knapsack.cpp`

```cpp file="DP/Patterns/17_Tree_Dependency_Knapsack.cpp"
```

### 🎤 Interview Q&A

**Q1. What is the relation between maximum independent set and minimum vertex cover?**
A set of nodes is independent exactly when the remaining nodes cover every edge, because an uncovered edge would have both ends in the independent set. So the minimum vertex cover has size N minus the maximum independent set, in any graph. On a tree both are computed in O(N) with two states per node. On general graphs both are NP-hard, while on bipartite graphs König's theorem connects the vertex cover with maximum matching.

**Q2. In maximum path sum, why is the value returned different from the value recorded?**
A parent can extend only a path that ends at the current node, so the function returns val + max(0, best child). The best path that has its highest point here may use two children, so I record val + the best two non-negative child values in a global answer. If I returned the two-branch value, the parent would build a path with a fork, which is not a path. The global answer starts at the smallest possible number so that an all-negative tree works.

## 🕸️ DP on Graphs and DAGs

### 49. Topological Sort — the Base of DAG DP

#### 💻 Topological Sort

> 📁 `DSA Patterns/DP/Graphs/01_Topological_Sort.cpp`

```cpp file="DP/Graphs/01_Topological_Sort.cpp"
```

### 50. Longest Path in a DAG

#### 💻 Longest Path in DAG

> 📁 `DSA Patterns/DP/Patterns/23_Longest_Path_in_DAG.cpp`

```cpp file="DP/Patterns/23_Longest_Path_in_DAG.cpp"
```

#### 💻 Longest Path in DAG

> 📁 `DSA Patterns/DP/Graphs/02_Longest_Path_in_DAG.cpp`

```cpp file="DP/Graphs/02_Longest_Path_in_DAG.cpp"
```

#### 💻 Longest Weighted Path in DAG

> 📁 `DSA Patterns/DP/Graphs/04_Longest_Weighted_Path_in_DAG.cpp`

```cpp file="DP/Graphs/04_Longest_Weighted_Path_in_DAG.cpp"
```

### 51. Count Paths in a DAG

#### 💻 Count Paths in DAG

> 📁 `DSA Patterns/DP/Patterns/24_Count_Paths_in_DAG.cpp`

```cpp file="DP/Patterns/24_Count_Paths_in_DAG.cpp"
```

#### 💻 Count Paths in DAG

> 📁 `DSA Patterns/DP/Graphs/03_Count_Paths_in_DAG.cpp`

```cpp file="DP/Graphs/03_Count_Paths_in_DAG.cpp"
```

#### 💻 Count Paths with Memoization

> 📁 `DSA Patterns/DP/Graphs/09_Count_Paths_with_Memoization.cpp`

```cpp file="DP/Graphs/09_Count_Paths_with_Memoization.cpp"
```

### 52. Floyd-Warshall

#### 💻 Floyd Warshall

> 📁 `DSA Patterns/DP/Graphs/05_Floyd_Warshall.cpp`

```cpp file="DP/Graphs/05_Floyd_Warshall.cpp"
```

### 53. Bellman-Ford

#### 💻 Bellman Ford

> 📁 `DSA Patterns/DP/Graphs/06_Bellman_Ford.cpp`

```cpp file="DP/Graphs/06_Bellman_Ford.cpp"
```

### 54. Longest Path on the SCC Condensation

#### 💻 Longest Path on SCC Condensation

> 📁 `DSA Patterns/DP/Graphs/08_Longest_Path_on_SCC_Condensation.cpp`

```cpp file="DP/Graphs/08_Longest_Path_on_SCC_Condensation.cpp"
```

### 🎤 Interview Q&A

**Q1. Kahn's algorithm or DFS for the topological order in DP?**
Both cost O(V+E). Kahn's algorithm removes nodes with in-degree 0, so DP values can be pushed along edges at the moment a node is removed, and if fewer than V nodes are removed the graph has a cycle. DFS with memoisation is shorter when we need dp for one start node, because it visits only reachable nodes, but it may recurse V levels deep. For large inputs I prefer Kahn.

**Q2. What does the longest path mean after condensing SCCs?**
Inside one strongly connected component every node can reach every other node, so a walk can visit all of them. After condensation each component becomes one node whose weight is its number of nodes (or the sum of its values), and the result is a DAG. The heaviest path in this DAG is the largest number of nodes one walk can visit when each is counted once. It is not the longest simple path, which remains NP-hard.

## 🎭 Bitmask DP

### 55. Travelling Salesman (Held-Karp) 🔥

**Theory:** dp[mask][i] = min cost to visit exactly the set of cities in mask, ending at city i. Transition: try extending to any unvisited city j. O(2ⁿ × n²). Only feasible for n ≤ 20-22.

```cpp
int dp[1<<20][20];
memset(dp,0x3f,sizeof(dp));
dp[1][0]=0; // start at city 0, only city 0 visited
for(int mask=1;mask<(1<<n);mask++)
    for(int u=0;u<n;u++) if(mask>>u&1 && dp[mask][u]<INF)
        for(int v=0;v<n;v++) if(!(mask>>v&1))
            dp[mask|(1<<v)][v]=min(dp[mask|(1<<v)][v], dp[mask][u]+dist[u][v]);
int ans=INT_MAX;
for(int u=1;u<n;u++) ans=min(ans, dp[(1<<n)- 1][u]+dist[u][0]); // return to start
```

```text
State:  dp[mask][v] = min cost having visited exactly the cities in mask, ending at v
Trans:  dp[mask | (1<<u)][u] = min(dp[mask][v] + dist[v][u])
Base:   dp[1<<0][0] = 0
Answer: min over v of dp[FULL][v] + dist[v][0]
```

#### 💻 Travelling Salesman

> 📁 `DSA Patterns/DP/Patterns/18_Travelling_Salesman.cpp`

```cpp file="DP/Patterns/18_Travelling_Salesman.cpp"
```

#### 💻 Travelling Salesman

> 📁 `DSA Patterns/DP/Bitmask/02_Travelling_Salesman.cpp`

```cpp file="DP/Bitmask/02_Travelling_Salesman.cpp"
```

#### 💻 Travelling Salesman

> 📁 `DSA Patterns/DP/Graphs/07_Travelling_Salesman.cpp`

```cpp file="DP/Graphs/07_Travelling_Salesman.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/24_BitmaskDP_HeldKarp_TSP.cpp`

```cpp file="DP/Exercises/24_BitmaskDP_HeldKarp_TSP.cpp"
```

### 56. Assignment Problem

📌 Problem: n workers and n jobs. cost[i][j] is the cost for worker i to do job j. Assign every job (one per worker) at minimum total cost.

#### 💻 Assign Work to Workers

> 📁 `DSA Patterns/DP/Patterns/19_Assign_Work_to_Workers.cpp`

```cpp file="DP/Patterns/19_Assign_Work_to_Workers.cpp"
```

#### 💻 Assignment Problem

> 📁 `DSA Patterns/DP/Bitmask/01_Assignment_Problem.cpp`

```cpp file="DP/Bitmask/01_Assignment_Problem.cpp"
```

### 57. Count Hamiltonian Paths

#### 💻 Count Hamiltonian Paths

> 📁 `DSA Patterns/DP/Bitmask/03_Count_Hamiltonian_Paths.cpp`

```cpp file="DP/Bitmask/03_Count_Hamiltonian_Paths.cpp"
```

### 58. Minimum Set Cover

#### 💻 Minimum Set Cover

> 📁 `DSA Patterns/DP/Bitmask/05_Minimum_Set_Cover.cpp`

```cpp file="DP/Bitmask/05_Minimum_Set_Cover.cpp"
```

### 59. Maximum XOR Subset (Linear Basis)

#### 💻 Maximum XOR Subset

> 📁 `DSA Patterns/DP/Bitmask/06_Maximum_XOR_Subset.cpp`

```cpp file="DP/Bitmask/06_Maximum_XOR_Subset.cpp"
```

### 60. SOS DP (Sum Over Subsets)

**Theory:** Compute f[mask] = sum of g[sub] for all submasks sub ⊆ mask. Naively O(3ⁿ). SOS DP processes one bit at a time: f[mask] += f[mask ^ (1<<i)] for each set bit i. O(n × 2ⁿ). Essential for AND/OR/XOR convolutions and subset enumeration.

```cpp
// f[mask] = sum of g[sub] for all sub ⊆ mask
vector<int> f = g; // copy g into f
for(int i=0;i<n;i++)             // for each bit dimension
    for(int mask=0;mask<(1<<n);mask++) // for each mask
        if(mask>>i&1)             // if bit i is set in mask
            f[mask]+=f[mask^(1<<i)]; // add contribution from submask without bit i

// Superset sum (dual): f[mask] = sum of g[sup] for all sup ⊇ mask
for(int i=0;i<n;i++)
    for(int mask=(1<<n)-1;mask>=0;mask--)
        if(!(mask>>i&1)) f[mask]+=f[mask|(1<<i)];
```

When you need: for every mask, the sum/min/max over ALL of its submasks.

#### 💻 SOS Sum over Subsets

> 📁 `DSA Patterns/DP/Patterns/20_SOS_Sum_over_Subsets.cpp`

```cpp file="DP/Patterns/20_SOS_Sum_over_Subsets.cpp"
```

#### 💻 SOS DP

> 📁 `DSA Patterns/DP/Bitmask/04_SOS_DP.cpp`

```cpp file="DP/Bitmask/04_SOS_DP.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/27_SOS_DP_SumOverSubsets.cpp`

```cpp file="DP/Exercises/27_SOS_DP_SumOverSubsets.cpp"
```

### 61. Subsets with AND = 0

#### 💻 Subsets with AND Zero

> 📁 `DSA Patterns/DP/Bitmask/07_Subsets_with_AND_Zero.cpp`

```cpp file="DP/Bitmask/07_Subsets_with_AND_Zero.cpp"
```

### 🎤 Interview Q&A

**Q1. How do you find the actual TSP tour?**
Store parent[mask][v], the city visited before v in the best path for that state. Start from the last city that gives the minimum including the return edge, then repeat: record v, take u = parent[mask][v], remove v from the mask and continue with u. At the end reverse the list. The memory doubles; if that is too much, the parent can be found again by checking which u satisfies dp[mask without v][u] + dist[u][v] = dp[mask][v].

**Q2. How do you count the subsets whose AND is zero?**
Counting directly is hard, because every bit must be missing from at least one element. For a set of bits m, let c(m) be the number of elements that contain all bits of m. The subsets whose AND keeps all those bits are the 2^c(m) − 1 non-empty subsets of these elements. By inclusion-exclusion the answer is the sum over m of (−1)^|m|·(2^c(m) − 1). All c(m) are computed with SOS over supersets in O(B·2^B).

**Q3. When is a linear basis better than bitmask DP for XOR questions?**
A bitmask over elements costs O(2^N), so it works only for about 20 elements. The set of all XOR values is a vector space over two elements, and at most 32 or 64 basis vectors describe it completely. Inserting N numbers costs O(N·B). The maximum XOR is found greedily from the highest bit. The basis also answers how many different XOR values exist, 2^rank, and whether a given value can be formed.

## 🧱 Tiling DP

### 62. 1×N Strip with Any Tile Sizes

#### 💻 Tiling 1xN with any Tile Sizes

> 📁 `DSA Patterns/DP/Tiling/01_Tiling_1xN_with_any_Tile_Sizes.cpp`

```cpp file="DP/Tiling/01_Tiling_1xN_with_any_Tile_Sizes.cpp"
```

### 63. 2×N Board with Dominoes

#### 💻 Domino Tiling 2xN

> 📁 `DSA Patterns/DP/Tiling/02_Domino_Tiling_2xN.cpp`

```cpp file="DP/Tiling/02_Domino_Tiling_2xN.cpp"
```

### 64. 2×N Board with Vertical Dominoes and 2×2 Squares

#### 💻 Tiling 2xN with Verticals and Squares

> 📁 `DSA Patterns/DP/Tiling/06_Tiling_2xN_with_Verticals_and_Squares.cpp`

```cpp file="DP/Tiling/06_Tiling_2xN_with_Verticals_and_Squares.cpp"
```

### 65. 3×N Board with Dominoes

#### 💻 Domino Tiling 3xN

> 📁 `DSA Patterns/DP/Tiling/03_Domino_Tiling_3xN.cpp`

```cpp file="DP/Tiling/03_Domino_Tiling_3xN.cpp"
```

### 66. N×M Board — Column Profile

#### 💻 Domino Tiling NxM Profile

> 📁 `DSA Patterns/DP/Tiling/04_Domino_Tiling_NxM_Profile.cpp`

```cpp file="DP/Tiling/04_Domino_Tiling_NxM_Profile.cpp"
```

#### 💻 Domino Tiling Profile DP

> 📁 `DSA Patterns/DP/Bitmask/08_Domino_Tiling_Profile_DP.cpp`

```cpp file="DP/Bitmask/08_Domino_Tiling_Profile_DP.cpp"
```

### 67. N×M Board — Broken Profile, Cell by Cell

#### 💻 Domino Tiling NxM Broken Profile

> 📁 `DSA Patterns/DP/Tiling/09_Domino_Tiling_NxM_Broken_Profile.cpp`

```cpp file="DP/Tiling/09_Domino_Tiling_NxM_Broken_Profile.cpp"
```

### 68. Domino and Tromino Tiling

#### 💻 Domino and Tromino Tiling

> 📁 `DSA Patterns/DP/Tiling/08_Domino_and_Tromino_Tiling.cpp`

```cpp file="DP/Tiling/08_Domino_and_Tromino_Tiling.cpp"
```

### 69. Staircase with up to K Steps

#### 💻 Staircase K Steps

> 📁 `DSA Patterns/DP/Tiling/07_Staircase_K_Steps.cpp`

```cpp file="DP/Tiling/07_Staircase_K_Steps.cpp"
```

### 70. L-Tromino Board (Divide and Conquer)

#### 💻 L Tromino Board Divide and Conquer

> 📁 `DSA Patterns/DP/Tiling/05_L_Tromino_Board_Divide_and_Conquer.cpp`

```cpp file="DP/Tiling/05_L_Tromino_Board_Divide_and_Conquer.cpp"
```

### 🎤 Interview Q&A

**Q1. Why can a 2^k × 2^k board with one missing cell always be tiled with L-trominoes?**
Use induction. For k = 1 the three remaining cells form one tromino. For a larger board, split it into four quadrants. One quadrant contains the missing cell. Place one tromino in the centre so that it covers one corner cell of each of the other three quadrants. Now every quadrant is a 2^(k−1) board with exactly one missing or covered cell, so each can be tiled by induction. The recursion places every tromino once, so the time is proportional to the number of cells.

**Q2. How would you tile a 3 × 10^18 board?**
The number of profile states is constant, 2³ = 8, and moving by one column is a fixed linear map. Write that map as an 8×8 matrix and raise it to the N-th power with fast exponentiation, which costs O(8³·log N). For 3×N dominoes there is also a direct recurrence for even N, f(N) = 4·f(N−2) − f(N−4), which works with a 2×2 matrix.

## 🔟 Digit DP

### 71. General Digit DP 🔥

**Theory:** Count numbers in [L, R] satisfying a property (digit sum, divisibility, no consecutive same digits, etc.). Express as f(R) - f(L-1) where f(x) = count in [0, x]. State: dp[pos][tight][...property\_state]. tight = are we still bounded by the original number's digits?

```cpp
// Count numbers in [0, N] with digit sum = S
string num; int n;
int memo[10][2][100]; // [pos][tight][sum_so_far]
memset(memo,-1,sizeof(memo));

int solve(int pos, bool tight, int sum){
    if(sum<0) return 0;
    if(pos==n) return sum==0 ? 1 : 0;
    if(memo[pos][tight][sum]!=-1) return memo[pos][tight][sum];
    int limit=tight ? (num[pos]-'0') : 9;
    int res=0;
    for(int d=0;d<=limit;d++)
        res+=solve(pos+1, tight&&(d==limit), sum-d);
    return memo[pos][tight][sum]=res;
}
// call: solve(0, true, S)
```

> 🧠 Standard digit DP states: pos (current digit), tight (bounded by N), started (leading zeros handled), + problem-specific state (sum, remainder, last digit, etc.).

#### 💻 Digit Sum at most K

> 📁 `DSA Patterns/DP/Patterns/21_Digit_Sum_at_most_K.cpp`

```cpp file="DP/Patterns/21_Digit_Sum_at_most_K.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/25_DigitDP.cpp`

```cpp file="DP/Exercises/25_DigitDP.cpp"
```

### 72. Numbers without the Digit 4

#### 💻 Numbers without Digit 4

> 📁 `DSA Patterns/DP/Digit/01_Numbers_without_Digit_4.cpp`

```cpp file="DP/Digit/01_Numbers_without_Digit_4.cpp"
```

### 73. Digit Sum Divisible by K

#### 💻 Digit Sum Divisible by K

> 📁 `DSA Patterns/DP/Digit/02_Digit_Sum_Divisible_by_K.cpp`

```cpp file="DP/Digit/02_Digit_Sum_Divisible_by_K.cpp"
```

### 74. No Two Adjacent Equal Digits

#### 💻 No Two Adjacent Equal Digits

> 📁 `DSA Patterns/DP/Digit/03_No_Two_Adjacent_Equal_Digits.cpp`

```cpp file="DP/Digit/03_No_Two_Adjacent_Equal_Digits.cpp"
```

### 75. Lucky Numbers (Digit d Appears d Times)

#### 💻 Lucky Numbers Digit d Appears d Times

> 📁 `DSA Patterns/DP/Digit/04_Lucky_Numbers_Digit_d_Appears_d_Times.cpp`

```cpp file="DP/Digit/04_Lucky_Numbers_Digit_d_Appears_d_Times.cpp"
```

### 76. Numbers with Unique Digits

📌 Problem: Count numbers in [0, 10^n) with no repeated digit.

State: dp[pos][usedMask][tight], plus a leading-zero flag.

#### 💻 Numbers with Unique Digits

> 📁 `DSA Patterns/DP/Patterns/22_Numbers_with_Unique_Digits.cpp`

```cpp file="DP/Patterns/22_Numbers_with_Unique_Digits.cpp"
```

#### 💻 All Digits Distinct

> 📁 `DSA Patterns/DP/Digit/05_All_Digits_Distinct.cpp`

```cpp file="DP/Digit/05_All_Digits_Distinct.cpp"
```

### 77. Numbers Divisible by K

#### 💻 Divisible by K

> 📁 `DSA Patterns/DP/Digit/06_Divisible_by_K.cpp`

```cpp file="DP/Digit/06_Divisible_by_K.cpp"
```

### 78. Stepping Numbers

#### 💻 Stepping Numbers

> 📁 `DSA Patterns/DP/Digit/07_Stepping_Numbers.cpp`

```cpp file="DP/Digit/07_Stepping_Numbers.cpp"
```

### 79. Sum of All Numbers in a Range

#### 💻 Sum of All Numbers in Range

> 📁 `DSA Patterns/DP/Digit/08_Sum_of_All_Numbers_in_Range.cpp`

```cpp file="DP/Digit/08_Sum_of_All_Numbers_in_Range.cpp"
```

### 80. Exactly K Non-Zero Digits

#### 💻 Exactly K Nonzero Digits

> 📁 `DSA Patterns/DP/Digit/09_Exactly_K_Nonzero_Digits.cpp`

```cpp file="DP/Digit/09_Exactly_K_Nonzero_Digits.cpp"
```

### 81. Pairs with XOR at Most K

#### 💻 Pairs with XOR at most K

> 📁 `DSA Patterns/DP/Digit/10_Pairs_with_XOR_at_most_K.cpp`

```cpp file="DP/Digit/10_Pairs_with_XOR_at_most_K.cpp"
```

### 🎤 Interview Q&A

**Q1. L can be 0 or 1. What goes wrong with count(L − 1)?**
For L = 0 the call becomes count(−1), so the function must return 0 for negative input before converting it to a string. I also have to decide whether 0 itself is counted. If started stays 0 until the end, the number is 0, and the base case decides if it is valid. The safest way is to define count(N) clearly, for example "valid integers from 1 to N", and to add the case 0 separately if the problem needs it.

**Q2. In the lucky-number problem, why is counting better than generating?**
A lucky number is determined by its set of digits, because digit d must appear exactly d times. There are only 512 sets, but one set can have hundreds of millions of arrangements. The number of arrangements is a multinomial coefficient, so it can be computed without listing them. For the bound N, I walk along its digits: at each position I count all arrangements that put a smaller digit there, and then continue with N's own digit. This is digit DP in combinatorial form, and it answers a query up to 10^18 at once.

## 💰 DP + Greedy

### 82. Weighted Job Scheduling

#### 💻 Weighted Job Scheduling

> 📁 `DSA Patterns/DP/Greedy/03_Weighted_Job_Scheduling.cpp`

```cpp file="DP/Greedy/03_Weighted_Job_Scheduling.cpp"
```

### 83. Job Sequencing with Deadlines

#### 💻 Job Sequencing with Deadlines

> 📁 `DSA Patterns/DP/Greedy/05_Job_Sequencing_with_Deadlines.cpp`

```cpp file="DP/Greedy/05_Job_Sequencing_with_Deadlines.cpp"
```

### 84. Minimum Platforms

#### 💻 Minimum Platforms

> 📁 `DSA Patterns/DP/Greedy/06_Minimum_Platforms.cpp`

```cpp file="DP/Greedy/06_Minimum_Platforms.cpp"
```

### 85. Connect Ropes (Huffman Style)

#### 💻 Connect Ropes

> 📁 `DSA Patterns/DP/Greedy/07_Connect_Ropes.cpp`

```cpp file="DP/Greedy/07_Connect_Ropes.cpp"
```

### 86. Jump Game II

#### 💻 Jump Game II

> 📁 `DSA Patterns/DP/Greedy/08_Jump_Game_II.cpp`

```cpp file="DP/Greedy/08_Jump_Game_II.cpp"
```

### 87. Partition Labels

#### 💻 Partition Labels

> 📁 `DSA Patterns/DP/Greedy/09_Partition_Labels.cpp`

```cpp file="DP/Greedy/09_Partition_Labels.cpp"
```

### 88. Gas Station

#### 💻 Gas Station

> 📁 `DSA Patterns/DP/Greedy/10_Gas_Station.cpp`

```cpp file="DP/Greedy/10_Gas_Station.cpp"
```

### 89. Largest Number

#### 💻 Largest Number

> 📁 `DSA Patterns/DP/Greedy/11_Largest_Number.cpp`

```cpp file="DP/Greedy/11_Largest_Number.cpp"
```

### 🎤 Interview Q&A

**Q1. Why is Jump Game II solvable greedily when it looks like a DP?**
The DP is dp[i] = 1 + min(dp[j]) over all j that can reach i, which costs O(N²). But dp is non-decreasing in i, so positions form levels: all positions reachable with k jumps are one contiguous block. The greedy scan keeps the end of the current block and the farthest reach of the next one. When the index passes the end, one more jump is taken. It is BFS over blocks in O(N) time and O(1) memory.

**Q2. Prove that merging the two shortest ropes first is optimal.**
View the merges as a binary tree in which each rope is a leaf, and the total cost is the sum of length × depth. In an optimal tree the two deepest leaves can be chosen as siblings. If the two shortest ropes are not there, swap them with the ropes that are. Moving a shorter rope deeper and a longer one up never increases the cost. So some optimal solution merges the two shortest first, and the remaining problem has the same form with one rope fewer.

## ➕ DP with Prefix Sums and Data Structures

### 90. Jumps of 1..K with Prefix Sums

Naïve: dp[i] = dp[i-1] + ... + dp[i-k] costs O(nk). With prefix sums: O(n).

#### 💻 Jumps with Prefix Sums

> 📁 `DSA Patterns/DP/Patterns/25_Jumps_with_Prefix_Sums.cpp`

```cpp file="DP/Patterns/25_Jumps_with_Prefix_Sums.cpp"
```

### 91. Maximum Sum of M Non-Overlapping Subarrays of Length K

⚠️ The PDF’s version of this code was tangled. This is a clean rewrite.

```text
dp[i][j] = max sum using exactly j subarrays from the first i elements
dp[i][j] = max( dp[i-1][j],                                  // don't end a subarray at i
                dp[i-k][j-1] + sum(nums[i-k .. i-1]) )       // end a length-k subarray at i
```

#### 💻 Max Sum of M Subarrays of Length K

> 📁 `DSA Patterns/DP/Patterns/26_Max_Sum_of_M_Subarrays_of_Length_K.cpp`

```cpp file="DP/Patterns/26_Max_Sum_of_M_Subarrays_of_Length_K.cpp"
```

### 92. Deque: Maximum Subarray of Length at Most K

When: dp[i] = min/max(dp[j]) + cost(i) for j in a sliding window [i-k, i-1].

Example: dp[i] = max sum of a subarray ending at i with length 1..k.

dp[i] = prefix[i+1] − min(prefix[j]) for j ∈ [i−k+1, i].

#### 💻 Deque Max Subarray Length at most K

> 📁 `DSA Patterns/DP/Patterns/27_Deque_Max_Subarray_Length_at_most_K.cpp`

```cpp file="DP/Patterns/27_Deque_Max_Subarray_Length_at_most_K.cpp"
```

### 93. LIS with a Segment Tree or Fenwick Tree

When: dp[i] = min/max(dp[j]) where j satisfies a non-contiguous condition (e.g. nums[j] < nums[i]).

Classic: LIS with a segment tree over compressed values.

#### 💻 LIS with Segment Tree

> 📁 `DSA Patterns/DP/Patterns/28_LIS_with_Segment_Tree.cpp`

```cpp file="DP/Patterns/28_LIS_with_Segment_Tree.cpp"
```

#### 💻 LIS with Fenwick Tree

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/01_LIS_with_Fenwick_Tree.cpp`

```cpp file="DP/Segment and Fenwick Trees/01_LIS_with_Fenwick_Tree.cpp"
```

#### 💻 Online LIS with Segment Tree

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/08_Online_LIS_with_Segment_Tree.cpp`

```cpp file="DP/Segment and Fenwick Trees/08_Online_LIS_with_Segment_Tree.cpp"
```

### 94. Count Increasing Subsequences

#### 💻 Count Increasing Subsequences

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/02_Count_Increasing_Subsequences.cpp`

```cpp file="DP/Segment and Fenwick Trees/02_Count_Increasing_Subsequences.cpp"
```

### 95. Maximum Sum Increasing Subsequence

#### 💻 Maximum Sum Increasing Subsequence

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/03_Maximum_Sum_Increasing_Subsequence.cpp`

```cpp file="DP/Segment and Fenwick Trees/03_Maximum_Sum_Increasing_Subsequence.cpp"
```

### 96. Count Inversions

#### 💻 Count Inversions

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/04_Count_Inversions.cpp`

```cpp file="DP/Segment and Fenwick Trees/04_Count_Inversions.cpp"
```

### 97. Range-Query DP: Previous Smaller Value

#### 💻 Range Query DP Previous Smaller

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/05_Range_Query_DP_Previous_Smaller.cpp`

```cpp file="DP/Segment and Fenwick Trees/05_Range_Query_DP_Previous_Smaller.cpp"
```

### 98. Longest Bitonic Subsequence

#### 💻 Longest Bitonic Subsequence

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/06_Longest_Bitonic_Subsequence.cpp`

```cpp file="DP/Segment and Fenwick Trees/06_Longest_Bitonic_Subsequence.cpp"
```

### 99. Maximum Subarray with Updates

#### 💻 Maximum Subarray with Updates

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/07_Maximum_Subarray_with_Updates.cpp`

```cpp file="DP/Segment and Fenwick Trees/07_Maximum_Subarray_with_Updates.cpp"
```

### 100. Weighted LIS

#### 💻 Weighted LIS

> 📁 `DSA Patterns/DP/Segment and Fenwick Trees/09_Weighted_LIS.cpp`

```cpp file="DP/Segment and Fenwick Trees/09_Weighted_LIS.cpp"
```

### 🎤 Interview Q&A

**Q1. LIS with tails is already O(N log N). Why learn the tree version?**
The tails method returns only the length and depends on every element having weight 1. The tree version keeps the full dp value for each ending value, so small changes solve many related problems: count increasing subsequences with a sum tree, maximise the total weight with a max tree, or limit the difference between neighbours with a range query from a[i]−d to a[i]+d. It also supports appending elements online. The price is coordinate compression and a slightly larger constant.

**Q2. When is a Fenwick tree not enough and a segment tree required?**
A Fenwick tree answers prefixes. Sums over any range work, because the difference of two prefixes is defined, but a maximum has no inverse, so the maximum over [l, r] with l > 1 cannot be taken from prefixes. It also cannot lower a stored maximum. If the query has a lower bound, if values must be replaced, or if nodes store combined data such as best subarray, I use a segment tree.

## 🧊 Multidimensional DP

### 101. Buy and Sell Stock with K Transactions

#### 💻 Stock with K Transactions

> 📁 `DSA Patterns/DP/Multidimensional/02_Stock_with_K_Transactions.cpp`

```cpp file="DP/Multidimensional/02_Stock_with_K_Transactions.cpp"
```

### 102. LCS of Three Strings

#### 💻 LCS of Three Strings

> 📁 `DSA Patterns/DP/Multidimensional/08_LCS_of_Three_Strings.cpp`

```cpp file="DP/Multidimensional/08_LCS_of_Three_Strings.cpp"
```

### 103. LIS with Limits on Sum and Odd Count

#### 💻 LIS with Sum and Parity Limits

> 📁 `DSA Patterns/DP/Multidimensional/10_LIS_with_Sum_and_Parity_Limits.cpp`

```cpp file="DP/Multidimensional/10_LIS_with_Sum_and_Parity_Limits.cpp"
```

### 🎤 Interview Q&A

**Q1. Explain the state for stocks with K transactions.**
The future depends on three things: the day, the number of transactions used and whether I hold a share. hold[k] is the best balance while holding during the k-th transaction, and cash[k] is the best balance after finishing k transactions. Each day, hold[k] = max(hold[k], cash[k−1] − price) and cash[k] = max(cash[k], hold[k] + price). That is O(N·K) time and O(K) memory. If K is at least N/2, there is no real limit, so adding all positive price differences gives the answer in O(N). A cooldown or a fee only changes one of the two transitions.

## ⚫ Optimisation Techniques

### 104. Convex Hull Trick (CHT) 🔥

**Theory:** Optimize DP recurrences of the form dp[i] = min over j<i of (dp[j] + b[j]\*a[i] + c[i]). This is "min of linear functions evaluated at point a[i]" — exactly what CHT solves. Reduces O(n²) DP to O(n log n) (with sorting/binary search) or O(n) (if queries/slopes are monotone).

**Recurrence form:** dp[i] = min(m[j] \* x[i] + b[j]) where m[j] and b[j] come from previous states.

```cpp
// Li-Chao tree or monotone deque for CHT
// Lines: y = m*x + b, Query: min y at x = x[i]
struct Line { long long m, b; long long eval(long long x){
return m*x+b; } };
deque<Line> hull;

bool bad(Line l1, Line l2, Line l3){ // is l2 redundant?
    return (__int128)(l3.b-l1.b)*(l1.m-l2.m) <= (__int128)(l2.b-l1.b)*(l1.m-l3.m);
}
void addLine(long long m, long long b){
    Line l={m,b};
    while(hull.size()>=2 && bad(hull[hull.size()- 2],hull.back(),l)) hull.pop_back();
    hull.push_back(l);
}
long long query(long long x){ // monotone x → pop from front
    while(hull.size()>=2 && hull[0].eval(x)>=hull[1].eval(x)) hull.pop_front();
    return hull.front().eval(x);
}
```

> 🔥 Classic problems: Divide chocolate optimally, convex hull trick on LIS variants, slope trick, economic scheduling.

When: dp[i] = min over j < i of dp[j] + b[j] \* a[i]. Each j is a line y = b[j]·x + dp[j], so you maintain the lower hull of lines.

⚠️ The PDF’s example used the wrong setup. Below is the classic valid case (Codeforces 319C style): slopes b strictly decreasing, queries a increasing, with a pointer walking the hull.

#### 💻 Convex Hull Trick Cut Trees

> 📁 `DSA Patterns/DP/Patterns/29_Convex_Hull_Trick_Cut_Trees.cpp`

```cpp file="DP/Patterns/29_Convex_Hull_Trick_Cut_Trees.cpp"
```

#### 💻 Full program

> 📁 `DSA Patterns/DP/Exercises/26_DP_ConvexHullTrick.cpp`

```cpp file="DP/Exercises/26_DP_ConvexHullTrick.cpp"
```

### 105. Divide and Conquer Optimisation

**Theory:** Optimizes DP where the optimal "split point" opt(i) is monotone: opt(i) ≤ opt(i+1). Instead of trying all j for each i (O(n²)), use divide and conquer on the i-range — compute opt for the middle i, then recurse left/right knowing opt is bounded. O(n log n).

**Condition (SMAWK / Knuth-Yao):** Cost function satisfies the quadrangle inequality: cost(a,c) + cost(b,d) ≤ cost(a,d) + cost(b,c) for a≤b≤c≤d.

```cpp
// dp[k][i] = min cost of splitting first i elements into k groups
void solve(int k, int lo, int hi, int optLo, int optHi){
    if(lo>hi) return;
    int mid=(lo+hi)/2, opt=optLo;
    dp[k][mid]=INF;
    for(int j=optLo;j<=min(mid-1,optHi);j++){
        long long val=dp[k-1][j]+cost(j+1,mid);
        if(val<dp[k][mid]){ dp[k][mid]=val; opt=j; }
    }
    solve(k, lo, mid-1, optLo, opt);
    solve(k, mid+1, hi, opt, optHi);
}
```

📐 Condition: dp[g][j] = min over k < j of dp[g-1][k] + cost(k, j), where the optimal k is non-decreasing as j grows.

🎯 Effect: each layer drops from O(n²) to O(n log n).

⚠️ The PDF had a placeholder groupCost. This is a complete example: split an array into m groups to minimize the sum of squared group sums.

#### 💻 Divide and Conquer Optimization

> 📁 `DSA Patterns/DP/Patterns/31_Divide_and_Conquer_Optimization.cpp`

```cpp file="DP/Patterns/31_Divide_and_Conquer_Optimization.cpp"
```

### 106. Knuth's Optimisation

📐 Condition: dp[i][j] = min over k of dp[i][k] + dp[k+1][j] + cost(i,j), where cost satisfies the quadrangle inequality and is monotone.

🎯 Guarantee: the optimal split satisfies opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j]. This reduces interval DP from O(n³) → O(n²).

Example: merge adjacent piles, where each merge costs the sum of the two piles.

#### 💻 Knuth Optimization Merge Piles

> 📁 `DSA Patterns/DP/Patterns/30_Knuth_Optimization_Merge_Piles.cpp`

```cpp file="DP/Patterns/30_Knuth_Optimization_Merge_Piles.cpp"
```

### 107. Matrix Exponentiation for Linear Recurrences

📐 When: the recurrence is linear, dp[n] = a1·dp[n-1] + ... + ak·dp[n-k], and n is huge (up to 10^18).

🎯 Idea: write one step as a matrix and use fast exponentiation, giving O(k³ log n).

#### 💻 Matrix Exponentiation Linear Recurrence

> 📁 `DSA Patterns/DP/Patterns/32_Matrix_Exponentiation_Linear_Recurrence.cpp`

```cpp file="DP/Patterns/32_Matrix_Exponentiation_Linear_Recurrence.cpp"
```

### 🎤 Interview Q&A

**Q1. How do you turn a linear recurrence into a matrix?**
Put the last k values into a vector, [dp[n], dp[n−1], …, dp[n−k+1]]. The next vector is a matrix times this one: the first row holds the coefficients a1..ak, and below it is a shifted identity that moves every value down by one place. Then dp[n] comes from the matrix raised to the power n−k+1, times the vector of base values. Fast exponentiation needs O(k³ log n). A constant term in the recurrence is handled by adding one more row that always stays 1.

**Q2. What is the difference between divide and conquer optimisation and Knuth's optimisation?**
Both use the fact that the best split point moves in one direction. Divide and conquer is for layered DP, dp[g][j] from dp[g−1][k], and needs only opt(j) ≤ opt(j+1); it costs O(N log N) per layer. Knuth is for interval DP, dp[i][j] from dp[i][k] + dp[k+1][j], and needs opt[i][j−1] ≤ opt[i][j] ≤ opt[i+1][j]. The search ranges along one diagonal then add up to O(N), so the total falls from O(N³) to O(N²).

## ⚡ Cheat Sheet

### 📊 Master Reference Table

| Catego ry | Problem | State | Transition | TC |
|---|---|---|---|---|
| Linear | Fibonacci | dp[i] | dp[i-1]+dp[i-2] | O(n) |
| Linear | House Robber | dp[i] | max(dp[i-1], val+dp[i-2]) | O(n) |
| Linear | LIS | dp[i] | max dp[j]+1 for j<i,a[j]<a[i] | O(n²)/O(n logn) |
| Strings | LCS | dp[i][j] | match→dp[i- 1][j-1]+1 else max | O(nm) |
| Strings | Edit Distance | dp[i][j] | min(ins,del,rep ) | O(nm) |
| Strings | Distinct Subseq | dp[i][j] | skip + (match?use:0) | O(nm) |
| Knapsa ck | 0/1 Knapsack | dp[w] | max(skip,take) , R→L | O(nW) |
| Knapsa ck | Unbounde d | dp[w] | max(skip,take) , L→R | O(nW) |
| Knapsa ck | Coin Change | dp[amt] | min(1+dp[rem]) | O(n×amt) |
| Grid | Min Path Sum | dp[i][j] | grid+min(up,lef t) | O(nm) |
| Grid | Maximal Square | dp[i][j] | 1+min(top,left, diag) | O(nm) |
| Grid | Dungeon Game | dp[i][j] | bottom-up min HP | O(nm) |
| Interv al | Matrix Chain | dp[i][j] | min over split k | O(n³) |
| Interv al | Burst Balloons | dp[i][j] | last balloon k | O(n³) |
| Interv al | Palindrom e Cut | dp[i] | min cuts + isPalin | O(n²) |
| Tree | Diameter | dp[u]=max depth | first+second child | O(n) |
| Tree | Vertex Cover | dp[u][0/1] | include/exclude node | O(n) |
| Advanc ed | Bitmask/ TSP | dp[mask][i] | extend to unvisited j | O(2ⁿn²) |
| Advanc ed | Digit DP | dp[pos][tight][s tate] | try each digit d | O(10×n×sta tes) |
| Advanc ed | CHT | dp[i]=min line | Add line + query | O(n logn)/O(n) |
| Advanc ed | D&C DP | dp[k][i] | monotone opt split | O(kn logn) |
| Advanc ed | SOS DP | f[mask] | f[mask^(1<<i)] | O(n·2ⁿ) |

### ⚡ DP Design

```text
STEP 1 — Define state clearly:
  What does dp[i] / dp[i][j] / dp[mask][i] represent?
  Be precise: "dp[i] = max value using first i items with capacity w"

STEP 2 — Write base cases:
  Smallest valid inputs. Often dp[0]=0 or dp[0]=1.
  Boundary conditions (empty string, zero capacity, etc.)

STEP 3 — Write recurrence:
  How does dp[i] depend on smaller states?
  Include ALL cases (skip/take, match/mismatch, etc.)

STEP 4 — Determine traversal order:
  Bottom-up: ensure all dependencies computed before current
  0/1 Knapsack → right to left
  Unbounded → left to right
  Interval DP → increasing length
  Tree DP → post-order DFS

STEP 5 — Optimize space if needed:
  Rolling array: 2D → 1D (if dp[i] only depends on dp[i-1])
  1D → O(1): if only last 1-2 values needed

COMMON MISTAKES:
  ❌ Off-by-one in indices (0-indexed vs 1-indexed)
  ❌ Integer overflow (use long long for large sums)
  ❌ Wrong traversal order in knapsack
  ❌ Not handling impossible states (return INF, not -1, for min problems)
  ❌ Forgetting base cases for empty prefix/suffix
```
