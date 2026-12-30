# 📘 Strings — Complete Theory

> 🎯 After these notes you can explain how strings are stored, use windows and two pointers, derive KMP, the Z function, hashing and Manacher, and solve the standard string DPs.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Characters and memory"] --> B["Frequency, two pointers"]
  B --> C["Sliding window"]
  A --> D["Pattern matching"]
  D --> E["KMP, Z, hashing"]
  A --> F["Trie"]
  A --> G["Palindromes, string DP"]
```

## 🧠 1. What IS a String, Really?

At the hardware level, a string is a contiguous sequence of characters stored in memory, where each character is encoded as a numeric value.

In C++, a string has two personalities:

**C-style string:** A char array terminated by a null character '\\0'. The null terminator is what tells functions like printf and strlen where the string ends.

```cpp
char s[] = {'h', 'e', 'l', 'l', 'o', '\0'};
// OR
char s[] = "hello";  // compiler adds '\0' automatically
// s occupies 6 bytes, not 5
```

std::string: A class that manages a heap-allocated char array internally, tracks its own size, and handles memory automatically.

```cpp
string s = "hello";
// s.size() = 5, null terminator managed internally
```

**The single most important idea:** a string is just an array of integers. Every character is a number ('A' = 65, 'a' = 97, '0' = 48). This is the foundation of everything — hashing, pattern matching, frequency counting.

## 🔢 2. Character Encoding — The Foundation

Every character maps to a numeric ASCII value. Memorize these ranges cold:

```text
'0' → '9'  :  48 → 57      (digits, contiguous)
'A' → 'Z'  :  65 → 90      (uppercase, contiguous)
'a' → 'z'  :  97 → 122     (lowercase, contiguous)
' '        :  32            (space)
'\n'       :  10            (newline)
'\0'       :  0             (null terminator)
```

**Why contiguity matters:** 'a' + 5 == 'f' is always true. So you can compute the index of a character in the alphabet as c - 'a' (gives 0 for 'a', 25 for 'z').

```cpp
char c = 'g';
int idx = c - 'a';   // 6 — position in alphabet
char back = 'a' + 6; // 'g' — convert back

// Uppercase to lowercase:
char lower = c - 'A' + 'a';  // or just c + 32
// But use tolower(c) in production — handles all edge cases
```

Difference between '0' and 0: '0' is the character zero, ASCII value 48. The integer 0 is the null terminator. int digit = c - '0' converts a digit character to its integer value.

```cpp
char c = '7';
int val = c - '0';  // 7 — correct
int wrong = c;      // 55 — ASCII value, NOT what you want
```

## 📦 3. std::string Internals — What Actually Happens

std::string maintains three things internally:

- A pointer to heap-allocated char array
- Current size (number of characters, not counting '\\0')
- Current capacity (allocated memory)

**Small String Optimization (SSO):** Most modern compilers (GCC, Clang) store strings of length ≤ 15 directly on the stack inside the string object itself, avoiding heap allocation entirely. This makes short strings blazing fast.

```cpp
string s = "hello";   // likely on stack (SSO)
string t(100, 'x');   // definitely on heap
```

Key operations and their complexities:

| Operation | Complexity | Notes |
|---|---|---|
| s[i] | O(1) | Random access, like array |
| s.size() | O(1) | Cached, not computed |
| s.push\_back(c) | O(1) amortized | Like vector |
| s += c | O(1) amortized | Single char append |
| s += t | O(\|t\|) | Appending string |
| s + t | O(\|s\| + \|t\|) | Creates new string |
| s.substr(i, len) | O(len) | Creates new string |
| s.find(t) | O(\|s\| × \|t\|) | Naive, not KMP |
| s == t | O(min(\|s\|,\|t\|)) | Lexicographic compare |
| s.insert(i, t) | O(\|s\| + \|t\|) | Shifts everything right |
| s.erase(i, len) | O(\|s\|) | Shifts everything left |

> ⚠️ The + trap: Building a string by repeated concatenation with + is O(n²):

```cpp
// BAD — O(n²) because each + creates a new string
string result = "";
for (int i = 0; i < n; i++)
    result = result + s[i];

// GOOD — O(n) using push_back or += with char
string result = "";
for (int i = 0; i < n; i++)
    result += s[i];  // += with char is O(1) amortized

// BEST — for building from many pieces, use stringstream or reserve
string result;
result.reserve(n);  // pre-allocate to avoid re-allocations
for (int i = 0; i < n; i++)
    result += s[i];
```

### 🎤 Interview Q&A

**❓ Why is building a string with `s = s + c` in a loop O(N²)?**

`s + c` creates a new string and copies all characters so far, so the copies add up to 1 + 2 + … + N. `s += c` appends in place, and the buffer grows by a constant factor, so the total is O(N). With reserve even the reallocations disappear. In C++ short strings, usually up to 15 characters, are stored inside the object itself without a heap allocation; this is called small string optimisation.

## ⚡ 4. Essential std::string Operations

```cpp
string s = "hello world";

// Size and access
s.size();          // 11
s.length();        // 11 (same as size())
s.empty();         // false
s[0];              // 'h' — no bounds check
s.at(0);           // 'h' — with bounds check, throws exception if out of range
s.front();         // 'h' — first character
s.back();          // 'd' — last character

// Modifying
s.push_back('!');  // "hello world!"
s.pop_back();      // "hello world"
s += " again";     // "hello world again"
s.clear();         // ""

// Substrings
s = "hello world";
s.substr(6);       // "world"     — from index 6 to end
s.substr(6, 3);    // "wor"       — from index 6, length 3
s.substr(0, 5);    // "hello"

// Searching
s.find("world");   // 6          — first occurrence
s.find("xyz");     // string::npos — not found
s.rfind("l");      // 9          — last occurrence of 'l'
s.find('o');       // 4          — find character

// Comparison
s == "hello world";  // true/false
s < "zebra";         // true (lexicographic)
s.compare("hello world");  // 0 if equal, <0 if less, >0 if greater

// Case conversion (character by character)
for (char& c : s)
    c = tolower(c);  // or toupper(c)

// Erase and insert
s.erase(5, 6);     // remove " world", result = "hello"
s.insert(5, " there"); // "hello there"

// Replace
s.replace(6, 5, "everyone"); // replace "world" with "everyone"
```

> 📁 Runnable file: `DSA Patterns/String/Theory/01_String_Operations.cpp`

## 🔄 5. String Traversal Patterns

```cpp
string s = "hello";

// Classic index loop
for (int i = 0; i < (int)s.size(); i++)
    cout << s[i];

// Range-based for loop (read only)
for (char c : s)
    cout << c;

// Range-based for loop (modify)
for (char& c : s)
    c = toupper(c);

// Reverse traversal
for (int i = (int)s.size() - 1; i >= 0; i--)
    cout << s[i];

// Two pointers (palindrome check)
int lo = 0, hi = (int)s.size() - 1;
while (lo < hi) {
    if (s[lo] != s[hi]) { /* not palindrome */ break; }
    lo++; hi--;
}
```

> ⚠️ The s.size() unsigned trap:

```cpp
// DANGEROUS — s.size() returns size_t (unsigned)
// If s is empty, s.size() - 1 wraps to a huge positive number
for (int i = 0; i <= s.size() - 2; i++)  // BUG if s.size() < 2

// SAFE — always cast to int
for (int i = 0; i <= (int)s.size() - 2; i++)
```

## 🧩 6. Character Frequency — The Most Fundamental String Technique

For strings with only lowercase letters, a frequency array of size 26 solves a huge class of problems.

```cpp
string s = "anagram";

// Frequency array
int freq[26] = {0};
for (char c : s)
    freq[c - 'a']++;

// Check anagram
bool isAnagram(string s, string t) {
    if (s.size() != t.size()) return false;
    int freq[26] = {0};
    for (char c : s) freq[c - 'a']++;
    for (char c : t) freq[c - 'a']--;
    for (int i = 0; i < 26; i++)
        if (freq[i] != 0) return false;
    return true;
}
```

For general characters (unicode, mixed), use unordered\_map<char, int>:

```cpp
unordered_map<char, int> freq;
for (char c : s)
    freq[c]++;
```

> 📁 Runnable file: `DSA Patterns/String/Theory/02_Anagram_Frequency.cpp`

## 🌀 7. Two Pointers on Strings

Two pointers is one of the most powerful string techniques — reduces many O(n²) problems to O(n).

Pattern 1 — Palindrome check:

```cpp
bool isPalindrome(string s) {
    int lo = 0, hi = (int)s.size() - 1;
    while (lo < hi) {
        if (s[lo] != s[hi]) return false;
        lo++; hi--;
    }
    return true;
}
```

Pattern 2 — Reverse a string in-place:

```cpp
void reverse(string& s) {
    int lo = 0, hi = (int)s.size() - 1;
    while (lo < hi) {
        swap(s[lo], s[hi]);
        lo++; hi--;
    }
}
```

Pattern 3 — Valid palindrome with skip (ignore non-alphanumeric):

```cpp
bool isPalindromeSkip(string s) {
    int lo = 0, hi = (int)s.size() - 1;
    while (lo < hi) {
        while (lo < hi && !isalnum(s[lo])) lo++;
        while (lo < hi && !isalnum(s[hi])) hi--;
        if (tolower(s[lo]) != tolower(s[hi])) return false;
        lo++; hi--;
    }
    return true;
}
```

Pattern 4 — Merge two sorted strings:

```cpp
string mergeSorted(string a, string b) {
    string result;
    int i = 0, j = 0;
    while (i < (int)a.size() && j < (int)b.size()) {
        if (a[i] <= b[j]) result += a[i++];
        else               result += b[j++];
    }
    while (i < (int)a.size()) result += a[i++];
    while (j < (int)b.size()) result += b[j++];
    return result;
}
```

> 📁 Runnable file: `DSA Patterns/String/Theory/03_Two_Pointers.cpp`

## 🪟 8. Sliding Window on Strings

The sliding window technique solves problems about substrings with some property — typically minimum/maximum length, or containing specific characters.

**Core idea:** Maintain a window [lo, hi]. Expand hi to add characters, shrink lo to remove characters when the window becomes invalid.

Classic — Longest substring without repeating characters:

```cpp
int lengthOfLongestSubstring(string s) {
    unordered_map<char, int> lastSeen;
    int maxLen = 0, lo = 0;

    for (int hi = 0; hi < (int)s.size(); hi++) {
        char c = s[hi];

        // If c was seen inside current window, shrink from left
        if (lastSeen.count(c) && lastSeen[c] >= lo)
            lo = lastSeen[c] + 1;

        lastSeen[c] = hi;
        maxLen = max(maxLen, hi - lo + 1);
    }

    return maxLen;
}
```

Classic — Minimum window substring containing all chars of t:

```cpp
string minWindow(string s, string t) {
    unordered_map<char, int> need, have;
    for (char c : t) need[c]++;

    int formed = 0, required = (int)need.size();
    int lo = 0, minLen = INT_MAX, minStart = 0;

    for (int hi = 0; hi < (int)s.size(); hi++) {
        char c = s[hi];
        have[c]++;

        // Check if current char's freq satisfies requirement
        if (need.count(c) && have[c] == need[c])
            formed++;

        // Shrink window from left while valid
        while (formed == required) {
            if (hi - lo + 1 < minLen) {
                minLen = hi - lo + 1;
                minStart = lo;
            }
            char leftChar = s[lo];
            have[leftChar]--;
            if (need.count(leftChar) && have[leftChar] < need[leftChar])
                formed--;
            lo++;
        }
    }

    return minLen == INT_MAX ? "" : s.substr(minStart, minLen);
}
```

> 📁 Runnable file: `DSA Patterns/String/Theory/04_Sliding_Window.cpp`

### 🎤 Interview Q&A

**❓ Describe the general window template and use it for "minimum window substring".**

Move the right end and update the counts. While the window is valid, record it, then move the left end to make it smaller. For the minimum window I keep the needed count of each character and a counter of missing characters. When a character with a positive need enters, missing goes down; when missing is 0, the window is valid and I shrink it until it breaks. Each character enters and leaves once, so it is O(N + M). For "longest" problems the roles change: shrink while the window is invalid and record after that.

## 🔍 9. Pattern Matching — Naive to KMP

### 🔵 Naive Pattern Matching — O(n × m)

```cpp
// Find all occurrences of pattern p in text s
vector<int> naiveSearch(string s, string p) {
    vector<int> result;
    int n = s.size(), m = p.size();

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && s[i + j] == p[j])
            j++;
        if (j == m)
            result.push_back(i);
    }

    return result;
}
```

Why O(n × m)? For each of the n positions, we might compare m characters before failing.

**Worst case:** s = "aaaaaaa", p = "aaab" — every comparison goes m-1 characters before failing.

### 🔵 KMP (Knuth-Morris-Pratt) — O(n + m)

KMP avoids redundant comparisons by precomputing a failure function (LPS array) for the pattern.

LPS (Longest Proper Prefix which is also Suffix):

For pattern p, lps[i] = length of the longest proper prefix of p[0..i] that is also a suffix.

```text
p = "aabaaab"
      i: 0 1 2 3 4 5 6
  lps:   0 1 0 1 2 2 3
```

lps[4] = 2 means p[0..4] = "aabaa" has longest proper prefix-suffix of length 2 which is "aa".

**Building the LPS array:**

```cpp
vector<int> buildLPS(string p) {
    int m = p.size();
    vector<int> lps(m, 0);
    int len = 0;  // length of previous longest prefix-suffix
    int i = 1;

    while (i < m) {
        if (p[i] == p[len]) {
            lps[i] = len + 1;
            len++;
            i++;
        } else {
            if (len != 0) {
                // Fall back — don't increment i
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}
```

**KMP Search:**

```cpp
vector<int> kmpSearch(string s, string p) {
    vector<int> result;
    int n = s.size(), m = p.size();
    vector<int> lps = buildLPS(p);

    int i = 0;  // index for s
    int j = 0;  // index for p

    while (i < n) {
        if (s[i] == p[j]) {
            i++; j++;
        }

        if (j == m) {
            result.push_back(i - j);  // match found at index i-j
            j = lps[j - 1];           // use LPS to continue search
        } else if (i < n && s[i] != p[j]) {
            if (j != 0)
                j = lps[j - 1];  // fall back using LPS
            else
                i++;              // no fallback, advance in text
        }
    }

    return result;
}
```

Why O(n + m)? The i pointer in the text never goes backward. j can go backward but only as much as it went forward, so total work is O(n). Building LPS is O(m). Total: O(n + m). 🚀

### 🔵 Z-Algorithm — O(n + m) Alternative to KMP

**The Z-array:** Z[i] = length of the longest substring starting at s[i] that matches a prefix of s.

```cpp
vector<int> zFunction(string s) {
    int n = s.size();
    vector<int> z(n, 0);
    z[0] = n;  // by convention
    int l = 0, r = 0;

    for (int i = 1; i < n; i++) {
        if (i < r)
            z[i] = min(r - i, z[i - l]);

        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;

        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    return z;
}

// Pattern matching using Z-function
vector<int> zSearch(string text, string pattern) {
    string combined = pattern + "$" + text;  // $ is separator not in alphabet
    vector<int> z = zFunction(combined);
    vector<int> result;
    int m = pattern.size();

    for (int i = m + 1; i < (int)combined.size(); i++)
        if (z[i] == m)
            result.push_back(i - m - 1);  // match at index in original text

    return result;
}
```

Why the $ separator? To prevent the Z-values from extending across the pattern-text boundary.

### 📊 Diagram

➕ How KMP reacts to each text character:

```mermaid
flowchart LR
  A["compare text[i], pat[j]"] --> B{"equal?"}
  B -->|"yes"| C["i++, j++"]
  B -->|"no, j > 0"| D["j = lps[j-1], keep i"]
  B -->|"no, j = 0"| E["i++"]
  C --> F{"j == m?"}
  F -->|"yes"| G["match, j = lps[j-1]"]
```

> 📁 Runnable file: `DSA Patterns/String/Theory/05_Pattern_Matching.cpp`

### 🎤 Interview Q&A

**❓ What does the LPS array mean, and why is KMP linear?**

lps[j] is the length of the longest proper prefix of the pattern that is also a suffix of pattern[0..j]. After a mismatch at j, the last lps[j−1] matched characters are already a prefix of the pattern, so we continue from there and never move back in the text. For the time bound, look at j: it grows by at most one per text character, and every fallback makes it smaller, so there are at most N fallbacks. The total is O(N + M). The LPS array also gives the smallest period of a string: n − lps[n−1], if it divides n.

## 🔢 10. String Hashing — Polynomial Rolling Hash

Hashing enables O(1) substring comparison after O(n) preprocessing. This is the backbone of Rabin-Karp and many competitive programming solutions.

**Polynomial hash formula:**

```text
hash(s) = s[0]*p^(n-1) + s[1]*p^(n-2) + ... + s[n-1]*p^0 (mod M)
```

Where p is a prime base (31 or 37 for lowercase letters) and M is a large prime modulus.

```cpp
const long long MOD = 1e9 + 7;
const long long BASE = 31;

// Precompute prefix hashes and powers
vector<long long> buildHash(string s) {
    int n = s.size();
    vector<long long> h(n + 1, 0), pw(n + 1, 1);

    for (int i = 0; i < n; i++) {
        h[i + 1] = (h[i] * BASE + (s[i] - 'a' + 1)) % MOD;
        pw[i + 1] = pw[i] * BASE % MOD;
    }

    return h;  // return both h and pw in practice
}

// Hash of substring s[l..r] (0-indexed, inclusive)
long long getHash(vector<long long>& h, vector<long long>& pw, int l, int r) {
    return (h[r + 1] - h[l] * pw[r - l + 1] % MOD + MOD) % MOD;
}
```

Why + MOD before taking mod? Because h[r+1] - h[l] \* pw[...] can be negative in C++ when using % with negative numbers. Adding MOD ensures the result is non-negative.

Rabin-Karp pattern matching using hashing:

```cpp
vector<int> rabinKarp(string s, string p) {
    int n = s.size(), m = p.size();
    vector<int> result;

    vector<long long> hs(n + 1, 0), hp(m + 1, 0), pw(max(n, m) + 1, 1);

    for (int i = 0; i < n; i++)
        hs[i + 1] = (hs[i] * BASE + (s[i] - 'a' + 1)) % MOD;
    for (int i = 0; i < m; i++)
        hp[i + 1] = (hp[i] * BASE + (p[i] - 'a' + 1)) % MOD;
    for (int i = 1; i <= max(n, m); i++)
        pw[i] = pw[i - 1] * BASE % MOD;

    long long patHash = hp[m];

    for (int i = 0; i <= n - m; i++) {
        long long subHash = (hs[i + m] - hs[i] * pw[m] % MOD + MOD) % MOD;
        if (subHash == patHash)
            result.push_back(i);  // potential match (verify if hash collisions possible)
    }

    return result;
}
```

> ⚠️ Hash collisions: Two different strings can have the same hash. For competitive programming, use double hashing (two different MODs/BASEs) to reduce collision probability to near zero.

> 📁 Runnable file: `DSA Patterns/String/Theory/06_Rolling_Hash.cpp`

### 🎤 Interview Q&A

**❓ How do you compare two substrings in O(1), and how safe is it?**

With prefix hashes h and powers p, the hash of s[l..r] is h[r+1] − h[l]·p[r−l+1] modulo M. Equal substrings always have equal hashes, but different ones can collide. For one modulus near 10^9 the chance per comparison is about 10^−9. With 10^5 different substrings compared with each other, the birthday effect makes a collision likely, so I use two moduli or one modulus of 2^61 − 1. In contests with open hacking the base should be random. If certainty is needed, verify a match directly or use a suffix array.

## 🌲 11. Trie (Prefix Tree) — The String Dictionary

A Trie is a tree where each node represents a character, and paths from root to nodes represent prefixes of stored strings.

Why use Trie?

- Insert/Search in O(L) where L = string length
- Find all strings with a given prefix in O(L + output)
- Count strings with prefix in O(L)

```cpp
struct TrieNode {
    TrieNode* children[26];
    bool isEnd;
    int count;  // how many words pass through this node

    TrieNode() : isEnd(false), count(0) {
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};

struct Trie {
    TrieNode* root;

    Trie() { root = new TrieNode(); }

    void insert(string word) {
        TrieNode* curr = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx])
                curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
            curr->count++;
        }
        curr->isEnd = true;
    }

    bool search(string word) {
        TrieNode* curr = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return curr->isEnd;
    }

    bool startsWith(string prefix) {
        TrieNode* curr = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return true;
    }

    int countPrefix(string prefix) {
        TrieNode* curr = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!curr->children[idx]) return 0;
            curr = curr->children[idx];
        }
        return curr->count;
    }
};
```

**Space complexity:** O(total characters across all inserted strings × 26) — can be large. Use unordered\_map<char, TrieNode\*> as children for sparse alphabets.

> 📁 Runnable file: `DSA Patterns/String/Theory/07_Trie.cpp`

## 🔁 12. String DP — Classic Problems

Dynamic programming on strings is one of the highest-frequency interview topics.

### 🔵 Longest Common Subsequence (LCS)

```text
dp[i][j] = LCS of s[0..i-1] and t[0..j-1]
```

```cpp
int lcs(string s, string t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    return dp[n][m];
}
```

### 🔵 Edit Distance (Levenshtein Distance)

Minimum number of insertions, deletions, or substitutions to convert s to t.

```cpp
int editDistance(string s, string t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // Base cases
    for (int i = 0; i <= n; i++) dp[i][0] = i;  // delete all of s
    for (int j = 0; j <= m; j++) dp[0][j] = j;  // insert all of t

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1])
                dp[i][j] = dp[i - 1][j - 1];        // no operation needed
            else
                dp[i][j] = 1 + min({dp[i - 1][j],   // delete from s
                                    dp[i][j - 1],    // insert into s
                                    dp[i - 1][j - 1] // substitute
                                   });
        }
    }

    return dp[n][m];
}
```

### 🔵 Longest Palindromic Subsequence

```cpp
int longestPalinSubseq(string s) {
    string t = s;
    reverse(t.begin(), t.end());
    return lcs(s, t);  // LPS = LCS of s and its reverse
}
```

### 🔵 Minimum Insertions to Make Palindrome

```cpp
int minInsertions(string s) {
    int n = s.size();
    // Answer = n - length of longest palindromic subsequence
    return n - longestPalinSubseq(s);
}
```

### 🔵 Longest Palindromic Substring

Expand Around Center — O(n²):

```cpp
string longestPalinSubstr(string s) {
    int n = s.size();
    int start = 0, maxLen = 1;

    auto expand = [&](int lo, int hi) {
        while (lo >= 0 && hi < n && s[lo] == s[hi]) {
            if (hi - lo + 1 > maxLen) {
                maxLen = hi - lo + 1;
                start = lo;
            }
            lo--; hi++;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);      // odd length palindromes
        expand(i, i + 1);  // even length palindromes
    }

    return s.substr(start, maxLen);
}
```

> 📁 Runnable file: `DSA Patterns/String/Theory/08_String_DP.cpp`

## 🧮 13. Manacher's Algorithm — O(n) Longest Palindromic Substring

Manacher's computes the radius of the longest palindrome centered at every position in O(n) total using previously computed information — same spirit as KMP.

```cpp
// Returns array P where P[i] = radius of longest palindrome centered at i
// Works on transformed string: "abc" -> "#a#b#c#"
// This handles both even and odd length palindromes uniformly

string longestPalinManacher(string s) {
    // Transform: insert # between every char and at boundaries
    string t = "#";
    for (char c : s) { t += c; t += '#'; }
    int n = t.size();
    vector<int> P(n, 0);
    int center = 0, right = 0;  // rightmost palindrome boundary

    for (int i = 1; i < n - 1; i++) {
        int mirror = 2 * center - i;  // mirror of i w.r.t. center

        if (i < right)
            P[i] = min(right - i, P[mirror]);

        // Expand around i
        while (i + P[i] + 1 < n && i - P[i] - 1 >= 0
               && t[i + P[i] + 1] == t[i - P[i] - 1])
            P[i]++;

        // Update center and right boundary
        if (i + P[i] > right) {
            center = i;
            right = i + P[i];
        }
    }

    // Find maximum
    int maxLen = 0, centerIdx = 0;
    for (int i = 0; i < n; i++) {
        if (P[i] > maxLen) {
            maxLen = P[i];
            centerIdx = i;
        }
    }

    // Extract from original string
    int start = (centerIdx - maxLen) / 2;
    return s.substr(start, maxLen);
}
```

Why O(n)? The right pointer only ever moves right, and the total work done expanding is bounded by right. This is the same amortized argument as in KMP.

> 📁 Runnable file: `DSA Patterns/String/Theory/09_Manacher.cpp`

### 🎤 Interview Q&A

**❓ Give the idea of Manacher's algorithm.**

Put separators between the characters so that every palindrome has odd length. Scan the centres from left to right and keep the palindrome that reaches farthest right, with centre C and right border R. For a centre i inside it, the mirrored centre 2C − i already has a radius, and by symmetry the radius at i is at least min(R − i, radius of the mirror). Only beyond R do we compare new characters, and each successful comparison moves R to the right. So there are at most N of them and the time is O(N).

## 🔗 14. String Sorting

### 🔵 Lexicographic Comparison

Strings compare character by character. "apple" < "application" because at index 5, "apple" ends (treated as smaller) while "application" continues.

```cpp
vector<string> words = {"banana", "apple", "cherry"};
sort(words.begin(), words.end());
// Result: {"apple", "banana", "cherry"}

// Custom sort: by length, then lexicographic
sort(words.begin(), words.end(), [](const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
});
```

### 🔵 Largest Number from Array (Tricky Comparator)

```cpp
// Given [3, 30, 34, 5, 9], form largest number: "9534330"
string largestNumber(vector<int>& nums) {
    vector<string> strs;
    for (int n : nums) strs.push_back(to_string(n));

    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;  // "9" + "30" = "930" > "30" + "9" = "309"
    });

    if (strs[0] == "0") return "0";  // edge case: all zeros

    string result;
    for (string& s : strs) result += s;
    return result;
}
```

> 📁 Runnable file: `DSA Patterns/String/Theory/10_String_Sorting.cpp`

## 🔴 15. Edge Cases Every Expert Knows

🔴 Empty string: s.size() == 0. s[0] is undefined behavior. s.back() is undefined behavior. Always check s.empty() before accessing characters.

🔴 Single character string: Many two-pointer palindrome checks, reverse operations, or window problems need to handle n == 1 — usually the trivially correct answer.

🔴 All same characters: "aaaaaaa" — breaks naive anagram checks if only checking individual chars. Frequency counts handle this correctly.

🔴 String with spaces: cin >> s stops at whitespace. Use getline(cin, s) for strings with spaces. After using cin >> n followed by getline, there's a leftover '\\n' in the buffer — use cin.ignore() to flush it.

```cpp
int n;
cin >> n;
cin.ignore();        // IMPORTANT: flush newline
string s;
getline(cin, s);     // now reads correctly
```

🔴 Comparing s.size() - 1 when empty: s.size() is size\_t (unsigned). If s is empty, s.size() - 1 wraps to SIZE\_MAX (a huge number), not -1. Always cast: (int)s.size() - 1.

🔴 Modifying string while iterating with index: If you erase characters inside a loop, indices shift. Iterate in reverse or collect indices first.

🔴 string::npos: s.find(t) returns string::npos (which is size\_t(-1) = a huge number) when not found. Never compare with -1:

```cpp
// WRONG:
if (s.find("abc") != -1) { ... }

// CORRECT:
if (s.find("abc") != string::npos) { ... }
```

## 🔢 16. Number ↔ String Conversions

```cpp
// int/long to string
int n = 42;
string s = to_string(n);      // "42"

// string to int/long
string s = "42";
int n = stoi(s);              // 42
long long m = stoll(s);       // 42LL
double d = stod(s);           // 42.0

// With base conversion
int hex = stoi("ff", nullptr, 16);  // 255
int bin = stoi("1010", nullptr, 2); // 10

// Manual digit extraction
string s = "12345";
for (char c : s) {
    int digit = c - '0';  // 1, 2, 3, 4, 5
}
```

## 🌐 17. String Rotation

A string t is a rotation of s if and only if t is a substring of s + s.

```cpp
bool isRotation(string s, string t) {
    if (s.size() != t.size()) return false;
    string doubled = s + s;
    return doubled.find(t) != string::npos;
}
// "abcde" rotated by 2 = "cdeab"
// "abcdeabcde".find("cdeab") != npos → true ✅
```

Why does this work? Any rotation of s by k positions is a substring of s + s starting at position k. So checking all rotations at once reduces to one substring search.

> 📁 Runnable file: `DSA Patterns/String/Theory/11_String_Rotation.cpp`

## 📐 18. Important String Problem Patterns at a Glance

| Problem Type | Technique |
|---|---|
| Count character frequencies | Frequency array of size 26 or unordered\_map |
| Anagram check | Compare frequency arrays |
| Palindrome check | Two pointers from both ends |
| Longest palindrome substring | Expand around center / Manacher's |
| Pattern matching (one shot) | s.find(p) — O(n×m) |
| Pattern matching (fast) | KMP / Z-algorithm — O(n+m) |
| All substrings with property | Sliding window |
| Prefix/suffix queries | Prefix hashing |
| Autocomplete / prefix search | Trie |
| LCS, Edit distance | String DP |
| Is t a rotation of s? | Check if t is substring of s+s |
| Count distinct substrings | Hashing or Suffix Array |
| Lexicographically smallest | Sort + careful comparator |

## 🎓 19. The Questions You Should Answer Cold

**❓ Why is s + t O(|s| + |t|) but s += t is O(|t|)?**

s + t creates a brand new string requiring allocation and copying both. s += t appends to existing allocation (amortized).

**❓ What's the difference between substr and a string view?**

substr copies — O(len). A string\_view (C++17) is just a pointer + length — O(1) to create. Use string\_view when you only need to read a portion of a string without owning it.

**❓ Why does KMP never go backward in the text?**

The LPS array tells us the maximum we can "reuse" from previous matches. We only fall back in the pattern pointer j, never in the text pointer i.

**❓ What makes Trie better than a hash map for prefix queries?**

A hash map can check if an exact string exists in O(L). A Trie can check if a prefix exists and enumerate all strings with that prefix — hash maps can't do this efficiently.

**❓ Can you do LCS in better than O(n²) space?**

Yes — since dp[i][j] only depends on dp[i-1][j-1], dp[i-1][j], and dp[i][j-1], you only need two rows at a time: O(min(n, m)) space.

**❓ Why use 31 as the base for polynomial hashing?**

It's a prime larger than 26 (size of lowercase alphabet), and the resulting hash distributes well. 31 is also compiler-friendly for optimization. For mixed-case or full ASCII, use 131.

**❓ What is the probability of a hash collision with double hashing?**

With two independent hash functions with moduli around 10⁹, the collision probability is approximately 1/(10⁹ × 10⁹) = 10⁻¹⁸ per comparison — effectively zero.

## 🏁 Summary — The Core Mental Model

A string is a named, contiguous sequence of integer-valued characters. Its name (pointer to first character) is the gateway to all operations. Every string problem reduces to one of three fundamental ideas:

1. Character-level analysis — frequency counts, ASCII arithmetic, case conversion
2. Substring operations — sliding window, two pointers, hashing, pattern matching
3. String structure — DP relationships between characters, palindromic structure, prefix/suffix overlap (LPS, Z-array)

The spectrum from brute force to optimal:

- Brute force substring search → O(n × m)
- With hashing → O(n + m) expected
- With KMP/Z-algorithm → O(n + m) worst case
- Palindromic substring → O(n²) expand-center, O(n) Manacher's

Everything in string theory — from the O(n²) trap of naive concatenation, to the elegance of KMP's failure function, to the power of rolling hashes — is a consequence of one fact: strings are arrays of characters, and characters are just integers, so any technique that works on numbers works on strings.

## ⚡ Cheat Sheet

| Task | Tool | Time |
|---|---|---|
| Anagram | frequency array | O(N) |
| Longest / shortest window | sliding window | O(N) |
| Find a pattern | KMP or Z | O(N + M) |
| Compare substrings | rolling hash | O(1) after O(N) |
| Many patterns | Aho-Corasick | O(total + matches) |
| Longest palindromic substring | expand / Manacher | O(N²) / O(N) |
| Edit distance, LCS | DP | O(N·M) |
| Rotation check | search t in s + s | O(N) |

> 🔑 Cast `size()` to int before subtracting, use `string::npos`, and call `cin.ignore()` before `getline`.
