# 📘 String Algorithms — Algorithms and Programs

> 🎯 After these notes you can code 45 string algorithms: matching, hashing, suffix structures, tries, palindromes and string DP.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Strings"] --> B["Basics: 1-6"]
  A --> C["Matching: 7-12"]
  A --> D["Substrings: 13-18"]
  A --> E["Hashing: 19-21"]
  A --> F["Suffix structures: 22-27"]
  A --> G["Tries: 28-30"]
  A --> H["DP: 31-37"]
  A --> I["Advanced: 38-45"]
```

## 🟡 BASIC STRING OPERATIONS

### 1. String Traversal

**Theory:** The foundation of all string problems. Simply iterate over each character using index or range-based loop. Every string algorithm builds on this.

```cpp
for(int i = 0; i < s.size(); i++) cout << s[i];
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/01_string_traversal.cpp`

```cpp file="String/01_string_traversal.cpp"
```

### 2. String Reversal

**Theory:** Use two pointers — one at start, one at end — swap and move inward. In-place, O(n) time, O(1) space.

```cpp
int l = 0, r = s.size()-1;
while(l < r) swap(s[l++], s[r--]);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/02_string_reversal.cpp`

```cpp file="String/02_string_reversal.cpp"
```

### 3. Palindrome Check

**Theory:** A string reads the same forwards and backwards. Two-pointer approach: compare s[i] and s[n-1-i] simultaneously.

```cpp
bool isPalin = true;
for(int i = 0; i < s.size()/2; i++)
    if(s[i] != s[s.size()-1-i]) isPalin = false;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/03_palindrome_check.cpp`

```cpp file="String/03_palindrome_check.cpp"
```

### 4. Anagram Check

**Theory:** Two strings are anagrams if they have identical character frequencies. Sort both and compare, OR use a frequency array of size 26.

```cpp
sort(a.begin(), a.end());
sort(b.begin(), b.end());
bool isAnagram = (a == b);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/04_anagram_check.cpp`

```cpp file="String/04_anagram_check.cpp"
```

### 5. String Rotation Check

**Theory:** If B is a rotation of A, then B must appear as a substring in A+A. This is the famous concatenation trick — elegant and O(n).

```cpp
string doubled = a + a;
bool isRotation = (doubled.find(b) != string::npos);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/05_string_rotation_check.cpp`

```cpp file="String/05_string_rotation_check.cpp"
```

### 6. Character Frequency Count

**Theory:** Use an array of size 26 (for lowercase letters) as a hash map. Index = ch - 'a'. O(n) time, O(1) space.

```cpp
int freq[26] = {};
for(char c : s) freq[c - 'a']++;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/06_character_frequency_count.cpp`

```cpp file="String/06_character_frequency_count.cpp"
```

## 🟠 PATTERN MATCHING

### 7. Naive / Brute Force Search

**Theory:** Slide a window of pattern length over the text. At each position, compare character by character. O(n·m) worst case.

```cpp
for(int i = 0; i <= n-m; i++) {
    if(text.substr(i, m) == pat) cout << i;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/07_naive_brute_force_search.cpp`

```cpp file="String/07_naive_brute_force_search.cpp"
```

### 8. KMP Algorithm 🔥

**Theory:** Precompute a failure function (LPS array) — for each prefix of pattern, store the length of longest proper prefix which is also a suffix. On mismatch, don't restart from scratch — jump using LPS. O(n+m).

**LPS Build:**

```cpp
vector<int> lps(m, 0);
int len = 0, i = 1;
while(i < m) {
    if(pat[i] == pat[len]) lps[i++] = ++len;
    else if(len) len = lps[len-1];
    else lps[i++] = 0;
}
```

**Search:**

```cpp
int i = 0, j = 0;
while(i < n) {
    if(text[i] == pat[j]) { i++; j++; }
    if(j == m) { cout << i-j; j = lps[j-1]; }
    else if(i < n && text[i] != pat[j]) {
        if(j) j = lps[j-1]; else i++;
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/08_kmp_algorithm.cpp`

```cpp file="String/08_kmp_algorithm.cpp"
```

### 9. Rabin-Karp Algorithm

**Theory:** Compute a rolling hash of the pattern and each window of text. Compare hashes first (O(1)), then verify on match. Expected O(n+m). Hash collisions handled by actual string compare.

```cpp
long long ph = 0, th = 0, p = 31, MOD = 1e9+7;
// compute hash of pattern and first window, then roll:
th = (th - (text[i-m] - 'a' + 1) * power % MOD + MOD) % MOD;
th = (th * p + (text[i] - 'a' + 1)) % MOD;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/09_rabin_karp_algorithm.cpp`

```cpp file="String/09_rabin_karp_algorithm.cpp"
```

### 10. Z-Algorithm

**Theory:** Build a Z-array where Z[i] = length of the longest substring starting at i that is also a prefix of the string. Z[0] is undefined (or set to n). Used for pattern matching by concatenating pat + $ + text.

```cpp
vector<int> z(n, 0);
int l = 0, r = 0;
for(int i = 1; i < n; i++) {
    if(i < r) z[i] = min(r-i, z[i-l]);
    while(i+z[i] < n && s[z[i]] == s[i+z[i]]) z[i]++;
    if(i+z[i] > r) l = i, r = i+z[i];
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/10_z_algorithm.cpp`

```cpp file="String/10_z_algorithm.cpp"
```

### 11. Boyer-Moore Algorithm

**Theory:** Scan pattern right to left. Two heuristics:

- 🔴 Bad Character: On mismatch, shift pattern so the bad character aligns with its last occurrence in pattern
- 🔵 Good Suffix: Shift so a matching suffix realigns

Best case O(n/m), worst O(nm) but practically fastest for large alphabets.

```cpp
// Bad character table
int badChar[256];
fill(badChar, badChar+256, -1);
for(int i = 0; i < m; i++) badChar[pat[i]] = i;
// shift = max(1, j - badChar[text[i+j]])
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/11_boyer_moore_algorithm.cpp`

```cpp file="String/11_boyer_moore_algorithm.cpp"
```

### 12. Aho-Corasick Algorithm 🔥

**Theory:** Build a trie of all patterns, then add failure links (like KMP's LPS but on trie). Allows simultaneous multi-pattern search in O(n + total\_pattern\_length + matches). Used in antiviruses, spell checkers.

```cpp
// Each trie node has: children[26], fail link, output
// Build trie → BFS to set fail links → traverse text
struct Node { int ch[26], fail, out; };
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/12_aho_corasick_algorithm.cpp`

```cpp file="String/12_aho_corasick_algorithm.cpp"
```

#### 🎤 Interview Q&A

**❓ How does Aho-Corasick extend KMP to many patterns?**

All patterns are stored in a trie. The failure link of a node points to the longest proper suffix of its string that is also a prefix of some pattern, which is the same idea as LPS. Links are computed with BFS, because a link always leads to a shallower node. While scanning the text we follow a child if it exists and otherwise the failure link. Matches at a node also include those reachable through failure links. The total time is O(total pattern length × alphabet + text length + matches).

## 🟢 SUBSTRING PROBLEMS

### 13. Longest Common Substring

**Theory:** DP table where dp[i][j] = length of LCS ending at a[i-1] and b[j-1]. If characters match, extend; else reset to 0. Track the maximum. O(n·m) time and space (optimizable).

```cpp
int dp[n+1][m+1], ans = 0;
for(int i = 1; i <= n; i++)
    for(int j = 1; j <= m; j++) {
        dp[i][j] = (a[i-1]==b[j-1]) ? dp[i-1][j-1]+1 : 0;
        ans = max(ans, dp[i][j]);
    }
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/13_longest_common_substring.cpp`

```cpp file="String/13_longest_common_substring.cpp"
```

### 14. Longest Palindromic Substring

**Theory:** Two approaches:

- DP: dp[i][j] = true if s[i..j] is palindrome. Fill diagonally.
- Manacher's: O(n) using palindrome symmetry (see below)

```cpp
// Expand around center approach O(n²)
for(int c = 0; c < n; c++) {
    int l = c, r = c; // odd length
    while(l>=0 && r<n && s[l]==s[r]) l--, r++;
    // [l+1, r-1] is palindrome
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/14_longest_palindromic_substring.cpp`

```cpp file="String/14_longest_palindromic_substring.cpp"
```

### 15. Manacher's Algorithm 🔥

**Theory:** Transform string as #a#b#a# to handle even/odd uniformly. Maintain a center c and right boundary r of the rightmost palindrome. For each position i, use mirror to avoid redundant expansion. O(n) — linear palindrome detection!

```cpp
string t = "#";
for(char c : s) t += c, t += '#';
int n = t.size();
vector<int> p(n, 0);
int c = 0, r = 0;
for(int i = 0; i < n; i++) {
    if(i < r) p[i] = min(r-i, p[2*c-i]);
    while(i-p[i]-1>=0 && i+p[i]+1<n && t[i-p[i]- 1]==t[i+p[i]+1]) p[i]++;
    if(i+p[i] > r) c = i, r = i+p[i];
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/15_manachers_algorithm.cpp`

```cpp file="String/15_manachers_algorithm.cpp"
```

### 16. Minimum Window Substring

**Theory:** Sliding window + hashing. Maintain a window [l, r]. Expand r to include all needed characters, then shrink l to minimize. Use frequency maps to track what's needed vs what's in window. O(n).

```cpp
unordered_map<char,int> need, have;
int formed = 0, required = need.size();
int l = 0;
for(int r = 0; r < n; r++) {
    have[t[r]]++;
    if(need.count(t[r]) && have[t[r]]==need[t[r]]) formed++;
    while(formed == required) { /* update answer; shrink l */
}
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/16_minimum_window_substring.cpp`

```cpp file="String/16_minimum_window_substring.cpp"
```

### 17. Longest Substring Without Repeating Characters

**Theory:** Classic sliding window. Use a set or last-seen index map. When duplicate found, shrink window from left. O(n).

```cpp
unordered_map<char,int> last;
int l = 0, ans = 0;
for(int r = 0; r < n; r++) {
    if(last.count(s[r])) l = max(l, last[s[r]]+1);
    last[s[r]] = r;
    ans = max(ans, r-l+1);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/17_longest_substring_no_repeat.cpp`

```cpp file="String/17_longest_substring_no_repeat.cpp"
```

### 18. Count Distinct Substrings

**Theory:** Build a Suffix Array + LCP array. Total substrings = n(n+1)/2. Subtract sum of LCP array (these are the duplicates). Result = n(n+1)/2 - Σ(LCP).

```cpp
long long total = (long long)n*(n+1)/2;
for(int x : lcp) total -= x;
// total = distinct substrings
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/18_count_distinct_substrings.cpp`

```cpp file="String/18_count_distinct_substrings.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you count the distinct substrings of a string?**

Every substring is a prefix of at least one suffix. In the sorted suffix array, the suffix at position i adds n − sa[i] prefixes, and the first lcp[i] of them were already counted with the previous suffix. So the answer is n(n+1)/2 − sum of the LCP array. In a suffix automaton it is the sum of len[v] − len[link[v]] over all states, which is O(N). Hashing all substrings also works but costs O(N²).

## 🔴 STRING HASHING

### 19. Polynomial Rolling Hash

**Theory:** Map string to integer: H = s[0]·p⁰ + s[1]·p¹ + ... mod M. Prefix hashes allow O(1) substring comparison after O(n) preprocessing. Collision risk → use double hashing.

```cpp
vector<long long> h(n+1,0), pw(n+1,1);
long long p=31, MOD=1e9+7;
for(int i=0;i<n;i++){
    h[i+1]=(h[i]+(s[i]-'a'+1)*pw[i])%MOD;
    pw[i+1]=pw[i]*p%MOD;
}
// hash of s[l..r]: (h[r+1]-h[l]+MOD)*inv(pw[l])%MOD
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/19_polynomial_rolling_hash.cpp`

```cpp file="String/19_polynomial_rolling_hash.cpp"
```

### 20. Double Hashing

**Theory:** Use two independent hash functions with different bases and mods. Probability of collision drops to \~1/(M1·M2) ≈ 10⁻¹⁸. Essential for competitive programming.

```cpp
long long h1 = ..., h2 = ...; // two separate hashes
pair<long long,long long> getHash(l, r) { return {hash1(l,r), hash2(l,r)}; }
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/20_double_hashing.cpp`

```cpp file="String/20_double_hashing.cpp"
```

### 21. Hash-based Palindrome Check

**Theory:** Precompute prefix hashes of both s and reverse(s). To check if s[l..r] is palindrome: compare its forward hash with the corresponding reverse hash. O(1) per query.

```cpp
// hash of s[l..r] == hash of rev_s[n-1-r..n-1-l]
bool isPalin(int l, int r) {
    return getHash(h, l, r) == getHash(rh, n-1-r, n-1-l);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/21_hash_palindrome_check.cpp`

```cpp file="String/21_hash_palindrome_check.cpp"
```

## 🔵 SUFFIX STRUCTURES

### 22. Suffix Array — O(n log n) 🔥

**Theory:** Array of all suffixes of a string, sorted lexicographically. Backbone of many string queries. Built in O(n log n) using prefix doubling — sort by rank of first k characters, then 2k, then 4k...

```cpp
// sa[i] = starting index of i-th smallest suffix
// Conceptually: sort indices by suffix string
vector<int> sa(n); iota(sa.begin(), sa.end(), 0);
sort(sa.begin(), sa.end(), [&](int a, int b){
    return s.substr(a) < s.substr(b); // naive O(n²logn)
});
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/22_suffix_array.cpp`

```cpp file="String/22_suffix_array.cpp"
```

### 23. LCP Array — Kasai's Algorithm

**Theory:** LCP[i] = length of longest common prefix between suffix\_array[i] and suffix\_array[i-1]. Kasai's builds it in O(n) using the inverse suffix array and the fact that LCP can only decrease by 1 when moving to next suffix.

```cpp
vector<int> rank_(n), lcp(n);
for(int i=0;i<n;i++) rank_[sa[i]]=i;
int h=0;
for(int i=0;i<n;i++){
    if(rank_[i]>0){
        int j=sa[rank_[i]-1];
        while(i+h<n && j+h<n && s[i+h]==s[j+h]) h++;
        lcp[rank_[i]]=h;
        if(h) h--;
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/23_lcp_array_kasai.cpp`

```cpp file="String/23_lcp_array_kasai.cpp"
```

#### 🎤 Interview Q&A

**❓ Why is Kasai's algorithm O(N)?**

It processes suffixes in text order. If suffix i has a common prefix of length h with its neighbour in the suffix array, then suffix i + 1 has at least h − 1 with its own neighbour, because removing the first character keeps the relation. So h falls by at most 1 per step and can rise to at most N, which bounds all comparisons by about 2N. The naive way compares each neighbouring pair from the beginning, O(N²) for a string such as "aaaa".

### 24. Suffix Array + LCP (Queries)

**Theory:** Combine SA + LCP + RMQ (Range Minimum Query) using sparse table. LCP of any two suffixes sa[i] and sa[j] = min(lcp[i+1..j]). Enables O(1) LCP queries → solves distinct substrings, string search, etc.

```cpp
// LCP(sa[i], sa[j]) = RMQ(lcp, i+1, j)  [assuming i < j]
// Build sparse table on lcp array for O(1) range min
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/24_sa_lcp_queries.cpp`

```cpp file="String/24_sa_lcp_queries.cpp"
```

### 25. Suffix Tree

**Theory:** Compressed trie of all suffixes. Each edge represents a substring (stored as index range, not actual string). Enables O(m) pattern search, O(n) construction via Ukkonen's algorithm. More powerful than SA but harder to implement.

```text
"banana" suffix tree:
root → "a" → "na" → "na$"
     → "banana$"
     → "na" → "na$" ...
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/25_suffix_tree.cpp`

```cpp file="String/25_suffix_tree.cpp"
```

### 26. Suffix Automaton (SAM) 🔥

**Theory:** Minimal DFA that accepts all substrings of a string. O(n) construction, O(n) states. Each state represents an equivalence class of substrings with the same set of end positions (endpos). Supports: count distinct substrings, longest common substring, occurrences.

```cpp
struct State { int len, link; map<char,int> next; };
vector<State> sa(2*MAXN);
int last = 0, sz = 1;
// sa_extend(char c) adds character c to automaton
void extend(char c) {
    int cur=sz++; sa[cur].len=sa[last].len+1;
    int p=last;
    while(p!=-1 && !sa[p].next.count(c)){sa[p].next[c]=cur;p=sa[p].link;}
    // ... (set suffix link)
    last=cur;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/26_suffix_automaton.cpp`

```cpp file="String/26_suffix_automaton.cpp"
```

#### 🎤 Interview Q&A

**❓ Suffix array, suffix tree or suffix automaton?**

The suffix array is the most compact and the simplest to code; with LCP and a sparse table it answers most questions about common prefixes. The suffix tree gives the same information as an explicit tree and is linear, but the code is long and uses more memory. The suffix automaton is built online in O(N) with at most 2N states, and it is best for questions such as "is this a substring", number of occurrences, or the longest common substring of several strings. In an interview I explain the array first.

### 27. Generalized Suffix Array

**Theory:** Extend suffix array to handle multiple strings simultaneously. Concatenate strings with unique separators ($, #, etc.) that are lexicographically smaller than alphabet chars. Then build SA on concatenated string. Enables multi-string LCP queries.

```cpp
string combined = s1 + "$" + s2 + "#"; // build SA on this
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/27_generalized_suffix_array.cpp`

```cpp file="String/27_generalized_suffix_array.cpp"
```

## 🟣 TRIE-BASED ALGORITHMS

### 28. Trie (Prefix Tree)

**Theory:** Tree where each node represents a character. Root to node path = a prefix. Insert/Search in O(L) where L = string length. Ideal for autocomplete, prefix queries, dictionary lookups.

```cpp
struct Trie {
    int ch[26]; bool end;
    Trie() { fill(ch,ch+26,-1); end=false; }
};
vector<Trie> t(1);
void insert(string s) {
    int node=0;
    for(char c:s){
        if(t[node].ch[c-'a']==-1){t[node].ch[c- 'a']=t.size();t.emplace_back();}
        node=t[node].ch[c-'a'];
    }
    t[node].end=true;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/28_trie_prefix_tree.cpp`

```cpp file="String/28_trie_prefix_tree.cpp"
```

### 29. Compressed Trie (Patricia Trie)

**Theory:** Merge chains of single-child nodes into single edges labeled with substrings. Reduces space from O(n·alphabet) to O(n) nodes. Used in suffix trees internally.

```text
Normal:  root→a→p→p→l→e
Patricia: root→"apple"  (single edge)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/29_compressed_trie_patricia.cpp`

```cpp file="String/29_compressed_trie_patricia.cpp"
```

### 30. XOR Trie

**Theory:** Build a binary trie on binary representations of numbers. At each bit level, go left (0) or right (1). Find max/min XOR pair in O(log MAX) per query. Classic CP trick!

```cpp
int ch[MAXN*32][2], sz=1;
void insert(int x){
    int node=0;
    for(int i=31;i>=0;i--){
        int bit=(x>>i)&1;
        if(!ch[node][bit]) ch[node][bit]=sz++;
        node=ch[node][bit];
    }
}
int maxXOR(int x){
    int node=0, res=0;
    for(int i=31;i>=0;i--){
        int bit=(x>>i)&1, want=1-bit;
        if(ch[node][want]) node=ch[node][want], res|=(1<<i);
        else node=ch[node][bit];
    }
    return res;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/30_xor_trie.cpp`

```cpp file="String/30_xor_trie.cpp"
```

## 🩷 STRING DP

### 31. Longest Common Subsequence (LCS)

**Theory:** Unlike LCSubstring, characters need not be contiguous. dp[i][j] = LCS of a[0..i-1] and b[0..j-1]. If a[i-1]==b[j-1], extend; else take max of excluding either.

```cpp
for(int i=1;i<=n;i++)
    for(int j=1;j<=m;j++)
        dp[i][j] = (a[i-1]==b[j-1]) ? dp[i-1][j-1]+1
                                     : max(dp[i-1][j],dp[i][j-1]);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/31_longest_common_subsequence.cpp`

```cpp file="String/31_longest_common_subsequence.cpp"
```

### 32. Edit Distance (Levenshtein)

**Theory:** Minimum insert/delete/replace to transform string A → B. dp[i][j] = edit distance between a[0..i-1] and b[0..j-1]. Three transitions: insert, delete, replace.

```cpp
for(int i=0;i<=n;i++) dp[i][0]=i;
for(int j=0;j<=m;j++) dp[0][j]=j;
for(int i=1;i<=n;i++)
    for(int j=1;j<=m;j++)
        dp[i][j] = (a[i-1]==b[j-1]) ? dp[i-1][j-1]
                 : 1+min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/32_edit_distance.cpp`

```cpp file="String/32_edit_distance.cpp"
```

### 33. Wildcard Matching (\* and ?)

**Theory:** ? matches any single char, \* matches any sequence (including empty). dp[i][j] = can pattern p[0..j-1] match s[0..i-1].

```cpp
// if p[j-1]=='*': dp[i][j] = dp[i-1][j] || dp[i][j-1]
// if p[j-1]=='?' or match: dp[i][j] = dp[i-1][j-1]
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/33_wildcard_matching.cpp`

```cpp file="String/33_wildcard_matching.cpp"
```

### 34. Regex Matching (. and \*)

**Theory:** . matches one char, \* matches zero or more of preceding. Trickier than wildcard. p[j-1]=='\*' means either skip x\* (zero occurrences) or use it (if previous char matches).

```cpp
// p[j-1]=='*': dp[i][j] = dp[i][j-2]  (zero occurrences)
//              || (match(s[i-1],p[j-2]) && dp[i-1][j])
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/34_regex_matching.cpp`

```cpp file="String/34_regex_matching.cpp"
```

#### 🎤 Interview Q&A

**❓ What is the difference between wildcard and regex matching in the DP?**

In wildcard matching `*` stands alone and matches any sequence, so dp[i][j] = dp[i][j−1] (empty) or dp[i−1][j] (one more character). In regex matching `*` repeats the character before it. So zero copies means skipping two pattern characters, dp[i][j−2], and one more copy, dp[i−1][j], is allowed only when the previous pattern character equals s[i−1] or is a dot. The first row also needs care: patterns such as a*b* match the empty string.

### 35. Palindrome Partitioning

**Theory:** Find minimum cuts to split string so every part is palindrome. Precompute isPalin[i][j] using DP or Manacher's. Then dp[i] = min cuts for s[0..i].

```cpp
// dp[i] = min cuts for s[0..i]
for(int i=1;i<n;i++){
    dp[i]=i; // worst case: cut every char
    for(int j=0;j<=i;j++)
        if(isPalin[j][i]) dp[i]=min(dp[i], j==0?0:dp[j-1]+1);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/35_palindrome_partitioning.cpp`

```cpp file="String/35_palindrome_partitioning.cpp"
```

### 36. Scramble String

**Theory:** String T is scramble of S if we can split S into two parts, optionally swap, and recursively scramble. Use memoized recursion with string pair as key, or 3D DP dp[i][j][len].

```cpp
map<tuple<string,string>,bool> memo;
bool isScramble(string s, string t) {
    if(s==t) return true;
    if(memo.count({s,t})) return memo[{s,t}];
    // try all split points, with and without swap
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/36_scramble_string.cpp`

```cpp file="String/36_scramble_string.cpp"
```

### 37. Interleaving Strings

**Theory:** Check if C is formed by interleaving A and B (maintaining relative order of both). dp[i][j] = can we form C[0..i+j-1] using A[0..i-1] and B[0..j-1].

```cpp
for(int i=0;i<=n;i++)
    for(int j=0;j<=m;j++)
        dp[i][j]=(i>0 && dp[i-1][j] && a[i-1]==c[i+j-1])
               ||(j>0 && dp[i][j-1] && b[j-1]==c[i+j-1]);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/37_interleaving_strings.cpp`

```cpp file="String/37_interleaving_strings.cpp"
```

## ⚫ ADVANCED / CP STRINGS

### 38. Lyndon Factorization (Duval's Algorithm)

**Theory:** A Lyndon word is a string strictly smaller than all its rotations. Every string has a unique factorization into non-increasing sequence of Lyndon words. Duval's does it in O(n) time, O(1) space.

```cpp
int i=0;
while(i<n){
    int j=i, k=i+1;
    while(k<n && s[j]<=s[k]){
        if(s[j]<s[k]) j=i; else j++;
        k++;
    }
    while(i<=j){ cout<<s.substr(i,k-j); i+=k-j; }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/38_lyndon_factorization_duval.cpp`

```cpp file="String/38_lyndon_factorization_duval.cpp"
```

### 39. Booth's Algorithm

**Theory:** Find the lexicographically smallest rotation of a string in O(n). Uses a modified failure function. Result is the starting index of the minimum rotation.

```cpp
string s2=s+s; int n=s2.size();
vector<int> f(n,-1);
int k=0;
for(int j=1;j<n;j++){
    int i=f[j-1-k];
    while(i!=-1 && s2[j]!=s2[k+i+1]){
        if(s2[j]<s2[k+i+1]) k=j-i-1;
        i=f[i];
    }
    if(s2[j]!=s2[k+i+1]){if(s2[j]<s2[k]) k=j; f[j-k]=-1;}
    else f[j-k]=i+1;
}
// k = starting index of lex smallest rotation
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/39_booths_algorithm.cpp`

```cpp file="String/39_booths_algorithm.cpp"
```

### 40. String Hashing + Segment Tree

**Theory:** Combine polynomial hashing with segment tree to support range substring hash queries with updates. Each node stores hash of its range. Merge by: hash(l,r) = hash(l,mid) \* p^(r-mid) + hash(mid+1,r).

```cpp
// Seg tree node: {hash_val, length}
// merge(left, right): {left.h * pw[right.len] + right.h, left.len+right.len}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/40_string_hashing_segtree.cpp`

```cpp file="String/40_string_hashing_segtree.cpp"
```

### 41. Eertree (Palindromic Tree) 🔥

**Theory:** Implicit trie of all distinct palindromic substrings. Has at most n+2 nodes (n palindromes + 2 roots: one for odd length, one for even). Each node stores: length, suffix link (longest proper palindromic suffix), children. Built online in O(n).

```cpp
struct Node { int len, link, cnt; map<char,int> ch; };
// Two roots: node 0 (len=-1, imaginary), node 1 (len=0, empty palindrome)
// Suffix link of root = root
// For each char, find longest palindromic suffix that can be extended
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/41_eertree_palindromic_tree.cpp`

```cpp file="String/41_eertree_palindromic_tree.cpp"
```

#### 🎤 Interview Q&A

**❓ What does an eertree store?**

Each node is one distinct palindromic substring; there are at most N of them, because each new character can create at most one new palindrome, the longest palindromic suffix. An edge with character c adds c on both sides. The suffix link goes to the longest proper palindromic suffix. There are two roots, with lengths −1 and 0. Building it takes O(N) for a constant alphabet, and it answers the number of distinct palindromes, their occurrences and the number of palindromes that end at each position.

### 42. Heavy Path on Trie

**Theory:** Apply Heavy-Light Decomposition on a trie for efficient path update/query. Each trie node has children; the "heavy child" is the one with the largest subtree. Paths decompose into O(log n) chains, each queryable with a segment tree. Used in advanced string + tree problems.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/42_heavy_path_on_trie.cpp`

```cpp file="String/42_heavy_path_on_trie.cpp"
```

### 43. Burrows-Wheeler Transform (BWT)

**Theory:** Reversible permutation that groups similar characters together — great for compression (bzip2). Build all rotations of string, sort them, take last column. The inverse transform recovers original. Foundation of bioinformatics alignment tools.

```cpp
// All rotations sorted → last column = BWT
string bwt = "";
vector<string> rotations;
for(int i=0;i<n;i++) rotations.push_back(s.substr(i)+s.substr(0,i));
sort(rotations.begin(), rotations.end());
for(auto& r:rotations) bwt += r.back();
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/43_burrows_wheeler_transform.cpp`

```cpp file="String/43_burrows_wheeler_transform.cpp"
```

### 44. Bitset String Matching

**Theory:** For multi-pattern matching, represent pattern occurrences as bitsets and use bitwise operations. Shift-Or algorithm: maintain a bitset D where D[i]=0 means pattern[0..i] matches current text suffix. Each step: D = (D<<1 | pat\_bits[text[i]]). O(n·m/64) — massive speedup using 64-bit words.

```cpp
// D starts as all 1s (no match)
// pat_mask[c] = bitmask of positions where pattern has char c
bitset<MAXM> D(~0ULL), pat_mask[256];
for(int i=0;i<m;i++) pat_mask[pat[i]][i]=0;
for(int i=0;i<n;i++){
    D=(D<<1)|pat_mask[text[i]];
    if(!D[m-1]) cout<<"match at "<<i-m+1;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/44_bitset_string_matching.cpp`

```cpp file="String/44_bitset_string_matching.cpp"
```

### 45. Sparse Table on LCP

**Theory:** Build a sparse table on the LCP array for O(1) Range Minimum Queries. LCP of any two suffixes sa[i] and sa[j] = RMQ(lcp, i+1, j). Combined with SA, this enables O(1) substring comparison and O(n log n) suffix array construction verification.

```cpp
// Sparse table on lcp array
vector<vector<int>> sp(LOG, vector<int>(n));
sp[0] = lcp;
for(int j=1;j<LOG;j++)
    for(int i=0;i+(1<<j)<=n;i++)
        sp[j][i]=min(sp[j-1][i], sp[j-1][i+(1<<(j-1))]);
// Query: min(l,r) in O(1)
auto query=[&](int l,int r){int k=__lg(r-l+1);return min(sp[k][l],sp[k][r-(1<<k)+1]);};
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/45_sparse_table_lcp.cpp`

```cpp file="String/45_sparse_table_lcp.cpp"
```

## ⚡ Cheat Sheet — Quick Reference Map

| Color | Category | Key Idea |
|---|---|---|
| 🟡 | Basic Ops | Traversal, Two Pointers, Frequency |
| 🟠 | Pattern Matching | KMP/Z/BM/Aho-Corasick |
| 🟢 | Substring | DP + Sliding Window + Manacher |
| 🔴 | Hashing | Polynomial hash, Rolling, Double |
| 🔵 | Suffix Structures | SA + LCP + SAM + Suffix Tree |
| 🟣 | Trie | Prefix, Patricia, XOR |
| 🟡 | String DP | LCS, Edit Distance, Wildcard |
| ⚫ | Advanced | BWT, Eertree, Lyndon, Bitset |

