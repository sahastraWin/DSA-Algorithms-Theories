# 📘 Tries — Complete Theory

> 🎯 After these notes you can build a trie with arrays or maps, support deletion and counting, use a binary trie for XOR problems, and explain when a hash map is the better choice.

> ⚠️ Corrected in this edition: Trie deletion was rewritten, because the old version changed counters for missing words and never freed nodes.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Prefix sharing"] --> B["Insert, search, prefix"]
  B --> C["Delete, autocomplete"]
  A --> D["XOR trie"]
  B --> E["Compressed trie"]
  B --> F["Grid search, pairs"]
  B --> G["Aho-Corasick"]
```

## 🧠 1. What IS a Trie, Really?

At its core, a Trie (pronounced "try," derived from retrieval) is a tree-based data structure where each node represents a single character, and every path from the root to a node spells out a prefix of some stored string.

Unlike a hash map or binary search tree that stores entire strings as keys, a Trie decomposes strings character by character, sharing common prefixes among all strings that start with them.

```text
Strings inserted: "apple", "app", "apt", "bat", "bad"

              root
             /    \
            a      b
            |      |
            p      a
           / \    / \
          p   t  t   d
          |   |
          l   (end)
          |
          e
         (end)

Every path from root spells a prefix.
Marked nodes = complete words stored.
```

**The single most important idea:** Tries trade space for time by sharing common prefixes. If 10,000 strings all start with "inter", that prefix is stored exactly once — not 10,000 times. This prefix-sharing is what makes Tries uniquely powerful for prefix-based queries that no other data structure can match efficiently.

## 🔢 2. Why Tries? The Core Motivation

Consider these operations on a set of strings:

| Operation | Hash Map | Sorted Array | BST | Trie |
|---|---|---|---|---|
| Insert string | O(L) | O(L log n) | O(L log n) | O(L) |
| Search exact string | O(L) | O(L log n) | O(L log n) | O(L) |
| Search by prefix | ❌ O(n × L) | O(L log n) | O(L log n) | ✅ O(L) |
| Count strings with prefix | ❌ O(n × L) | O(log n) | O(log n) | ✅ O(L) |
| Lexicographically smallest with prefix | ❌ O(n × L) | O(L) | O(L) | ✅ O(L) |
| Delete string | O(L) | O(n) | O(L log n) | O(L) |
| Autocomplete (all strings with prefix) | ❌ O(n × L) | ❌ O(n × L) | ❌ O(n × L) | ✅ O(L + output) |

Where L = length of query string, n = number of strings. The Trie completely dominates for prefix-based operations. No other standard data structure can answer "how many strings start with prefix P?" in O(|P|) time.

**This is why Tries are used in:**

- 🔍 Search engine autocomplete
- 📱 Phone keyboard suggestions
- 🧬 DNA sequence matching
- 🛤️ IP routing tables (longest prefix matching)
- 🔤 Spell checkers
- 📖 Dictionary word lookup
- 🧩 Word games (Boggle, Scrabble AI)

## 📦 3. Trie Node Structure

### 🔵 Array-based Children (Fast, Fixed Alphabet)

```cpp
struct TrieNode {
    TrieNode* children[26];   // one slot per lowercase letter
    bool isEnd;               // true if a complete word ends here
    int count;                // number of words passing through this node
    int endCount;             // number of words ending exactly here

    TrieNode() {
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
        isEnd = false;
        count = 0;
        endCount = 0;
    }
};
```

**Memory per node:** 26 pointers × 8 bytes = 208 bytes + overhead.

**When to use:** When alphabet is small and fixed (a-z, A-Z, digits). O(1) child lookup by index.

### 🔵 HashMap-based Children (Flexible, Sparse Alphabet)

```cpp
struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd = false;
    int count = 0;
};
```

**Memory per node:** Only stores existing children — much more memory efficient for large/sparse alphabets.

**When to use:** When alphabet is large (Unicode, arbitrary characters), or when strings are sparse and few characters are shared.

### 🔵 Comparison

| Property | Array Children | HashMap Children |
|---|---|---|
| Child lookup | O(1) | O(1) average |
| Memory per node | O(alphabet size) | O(actual children) |
| Cache performance | ✅ Better | ❌ Worse |
| Alphabet flexibility | ❌ Fixed | ✅ Any |
| Competitive programming | ✅ Preferred | Sometimes needed |

## ⚡ 4. Core Trie Operations

### 🔵 Complete Trie Implementation

```cpp
struct Trie {
    struct TrieNode {
        TrieNode* children[26];
        bool isEnd;
        int prefixCount;   // words passing through (including this node)
        int wordCount;     // words ending exactly here

        TrieNode() : isEnd(false), prefixCount(0), wordCount(0) {
            for (int i = 0; i < 26; i++)
                children[i] = nullptr;
        }
    };

    TrieNode* root;

    Trie() { root = new TrieNode(); }

    // ─────────────────────────────────────────────
    // INSERT a word — O(L)
    // ─────────────────────────────────────────────
    void insert(string word) {
        TrieNode* curr = root;

        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx])
                curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
            curr->prefixCount++;     // increment for every node on path
        }

        curr->isEnd = true;
        curr->wordCount++;           // increment at terminal node
    }

    // ─────────────────────────────────────────────
    // SEARCH for exact word — O(L)
    // ─────────────────────────────────────────────
    bool search(string word) {
        TrieNode* curr = root;

        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx])
                return false;        // prefix path broken
            curr = curr->children[idx];
        }

        return curr->isEnd;          // path exists AND it's a complete word
    }

    // ─────────────────────────────────────────────
    // STARTS WITH prefix check — O(L)
    // ─────────────────────────────────────────────
    bool startsWith(string prefix) {
        TrieNode* curr = root;

        for (char c : prefix) {
            int idx = c - 'a';
            if (!curr->children[idx])
                return false;
            curr = curr->children[idx];
        }

        return true;                 // path exists (don't care if word ends here)
    }

    // ─────────────────────────────────────────────
    // COUNT words with given prefix — O(L)
    // ─────────────────────────────────────────────
    int countPrefix(string prefix) {
        TrieNode* curr = root;

        for (char c : prefix) {
            int idx = c - 'a';
            if (!curr->children[idx])
                return 0;
            curr = curr->children[idx];
        }

        return curr->prefixCount;    // stored count — O(1) after traversal
    }

    // ─────────────────────────────────────────────
    // COUNT exact occurrences of word — O(L)
    // ─────────────────────────────────────────────
    int countWord(string word) {
        TrieNode* curr = root;

        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx])
                return 0;
            curr = curr->children[idx];
        }

        return curr->wordCount;
    }
};
```

### 🔵 Dry Run of Insert and Search

```text
Insert "apple":
root → a → p → p → l → e (isEnd=true)
Each node's prefixCount++ along the way

Insert "app":
root → a → p → p (isEnd=true, wordCount=1)
Nodes 'a', 'p', 'p' already exist — just increment prefixCount
Third 'p' gets isEnd=true

Insert "apt":
root → a → p → t (isEnd=true)
't' is a new child of second 'p' node

Search "app":
root → a ✅ → p ✅ → p ✅
Third node has isEnd=true → return true ✅

Search "ap":
root → a ✅ → p ✅
Second node has isEnd=false → return false ✅

startsWith "ap":
root → a ✅ → p ✅
Path exists → return true ✅
```

### 📊 Diagram

➕ A trie with "app", "apple" and "bat"; a double circle marks the end of a word:

```mermaid
flowchart LR
  R(("root")) --> A["a"]
  A --> P["p"]
  P --> Q((("p")))
  Q --> L["l"]
  L --> E((("e")))
  R --> B["b"]
  B --> C["a"]
  C --> T((("t")))
```

> 📁 Runnable file: `DSA Patterns/Tries/Theory/01_Trie_Core.cpp`

### 🎤 Interview Q&A

**❓ Trie or hash set for a dictionary?**

For exact lookup both need O(L), since hashing also reads the whole word, and the hash set uses less memory and is usually faster. The trie wins as soon as prefixes matter: does any word start with this prefix, how many, what is the next word in alphabetical order, or the longest matching prefix as in IP routing. It can also stop at the first wrong character and never has collisions. So I ask if prefix queries, ordering or step-by-step typing are needed, and if not I take the hash set.

## 🌀 5. Trie Deletion — The Tricky Operation

Deletion requires care — you can't just remove nodes blindly because they might be shared by other words.

**Three cases when deleting a word:**

1. Word doesn't exist — do nothing
2. Word is a prefix of another word — just unmark isEnd, don't delete nodes
3. Word shares a prefix with other words — delete only the unshared suffix nodes

```cpp
// Returns true if the node can be deleted (no children, no other words)
// Returns true when curr is no longer used by any word and can be freed.
// Every node on the path loses one word, so its prefixCount goes down by one.
bool deleteWord(TrieNode* curr, string& word, int depth) {
    if (depth > 0) curr->prefixCount--;      // the root keeps no counter

    if (depth == (int)word.size()) {
        curr->wordCount--;                   // remove one copy of the word
        if (curr->wordCount == 0) curr->isEnd = false;
    } else {
        int idx = word[depth] - 'a';
        if (deleteWord(curr->children[idx], word, depth + 1)) {
            delete curr->children[idx];
            curr->children[idx] = nullptr;
        }
    }

    return depth > 0 && curr->prefixCount == 0;   // no word passes through here
}

void remove(string word) {
    if (!search(word)) return;    // missing word: counters must not change
    deleteWord(root, word, 0);
}
```

Dry run — Delete "apple" when "app" also exists:

```text
Path: root → a → p → p → l → e

At 'e': isEnd=false → wordCount=0. Has no children → return true (delete 'e')
At 'l': delete children['e']. prefixCount-- = 0. isEnd=false → return true (delete 'l')
At 'p'(3rd): delete children['l']. prefixCount-- = 1.
             isEnd=true (because "app" ends here) → return false (keep this node)
'p' stays, 'l' and 'e' are deleted ✅
```

> ⚠️ Correction: the original version reduced counters even when the word was missing, and it never freed nodes, because the count of the last node was not reduced. The code above is fixed and tested.

> 📁 Runnable file: `DSA Patterns/Tries/Theory/02_Trie_Deletion.cpp`

### 🎤 Interview Q&A

**❓ How do you delete a word from a trie without breaking others?**

First check that the word exists, otherwise the counters would be damaged. Then go down, reduce the prefix count of every node on the path, and unmark the end of the word. On the way back, a node can be freed when no other word passes through it, which is when its prefix count is zero. For "app" and "apple", deleting "apple" frees only "l" and "e". If memory is not important, unmarking the end and reducing the counts is enough.

## 🧩 6. Autocomplete — Collecting All Words with a Prefix

```cpp
// Collect all words starting from a given node
void collectWords(TrieNode* node, string current, vector<string>& result) {
    if (!node) return;

    if (node->isEnd)
        result.push_back(current);   // found a complete word

    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            collectWords(
                node->children[i],
                current + (char)('a' + i),
                result
            );
        }
    }
}

// Return all words with given prefix
vector<string> autocomplete(string prefix) {
    TrieNode* curr = root;

    for (char c : prefix) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return {};           // prefix doesn't exist
        curr = curr->children[idx];
    }

    vector<string> result;
    collectWords(curr, prefix, result);
    return result;
}

// autocomplete("ap") with {"apple", "app", "apt"} inserted
// → ["app", "apple", "apt"]  (in lexicographic order)
```

**Time complexity:** O(L + total characters in all matching words) where L = prefix length.

> 📁 Runnable file: `DSA Patterns/Tries/Theory/03_Autocomplete.cpp`

## 🔍 7. Lexicographically Smallest String with Prefix

Since Trie children are naturally indexed 0-25 (a-z), a DFS always visits children in alphabetical order.

```cpp
string lexSmallestWithPrefix(string prefix) {
    TrieNode* curr = root;

    // Navigate to prefix end
    for (char c : prefix) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return "";           // prefix doesn't exist
        curr = curr->children[idx];
    }

    // If prefix itself is a word, it's the smallest
    if (curr->isEnd) return prefix;

    // Otherwise, extend greedily — always pick smallest available child
    string result = prefix;
    while (!curr->isEnd) {
        for (int i = 0; i < 26; i++) {
            if (curr->children[i]) {
                result += (char)('a' + i);
                curr = curr->children[i];
                break;           // take first (smallest) child
            }
        }
    }

    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Tries/Theory/04_Lexicographically_Smallest.cpp`

## 🔢 8. XOR Trie — For Maximum XOR Problems

A XOR Trie stores integers in binary representation (bit by bit from MSB to LSB). This enables finding the number in the Trie that gives maximum XOR with a query number.

**Core insight:** For maximum XOR, at each bit position, try to pick the opposite bit from the query. If the opposite bit's branch exists, take it (XOR contributes 1). Otherwise, take the same bit (XOR contributes 0).

```cpp
struct XORTrie {
    struct TrieNode {
        TrieNode* children[2];   // 0 and 1 only
        TrieNode() : children{nullptr, nullptr} {}
    };

    TrieNode* root = new TrieNode();
    int BITS = 30;   // for numbers up to 2^30

    // ─────────────────────────────────────────────
    // INSERT number as binary path (MSB first)
    // ─────────────────────────────────────────────
    void insert(int num) {
        TrieNode* curr = root;
        for (int i = BITS; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (!curr->children[bit])
                curr->children[bit] = new TrieNode();
            curr = curr->children[bit];
        }
    }

    // ─────────────────────────────────────────────
    // QUERY maximum XOR of num with any number in Trie
    // ─────────────────────────────────────────────
    int maxXOR(int num) {
        TrieNode* curr = root;
        int result = 0;

        for (int i = BITS; i >= 0; i--) {
            int bit = (num >> i) & 1;
            int want = 1 - bit;           // opposite bit gives XOR = 1

            if (curr->children[want]) {
                result |= (1 << i);       // this bit of XOR is 1
                curr = curr->children[want];
            } else {
                // Opposite not available — take same bit (XOR = 0)
                curr = curr->children[bit];
            }
        }

        return result;
    }
};

// Maximum XOR of two numbers in array:
int findMaximumXOR(vector<int>& nums) {
    XORTrie trie;
    for (int x : nums) trie.insert(x);

    int maxVal = 0;
    for (int x : nums)
        maxVal = max(maxVal, trie.maxXOR(x));

    return maxVal;
}
// nums = [3, 10, 5, 25, 2, 8]
// Max XOR = 25 XOR 5 = 28 ✅
```

Why MSB first? XOR is maximized by making the most significant differing bits 1 first. Going MSB to LSB and greedily picking opposite bits ensures we maximize the contribution from the highest bit positions first.

**Time complexity:** O(n × BITS) for building, O(BITS) per query. For 32-bit integers, BITS = 31.

> 📁 Runnable file: `DSA Patterns/Tries/Theory/05_XOR_Trie.cpp`

## 🧮 9. Maximum XOR of Two Numbers in Array — Detailed

```cpp
// Alternative approach using prefix XOR technique
// For each prefix XOR, find the number in the set that maximizes XOR

int findMaximumXOR(vector<int>& nums) {
    XORTrie trie;
    int maxXOR = 0;

    for (int x : nums) {
        // Insert x, then immediately query for max XOR with x
        // This handles the case where we want max XOR of x with any
        // previously inserted number
        trie.insert(x);
        maxXOR = max(maxXOR, trie.maxXOR(x));
    }

    return maxXOR;
}
```

### 🎤 Interview Q&A

**❓ Why is the greedy choice in the XOR trie correct?**

The highest bit is worth more than all lower bits together, because 2^k > 2^k − 1. So getting a 1 at the highest possible position is always better, whatever happens below. At each bit we want the opposite bit of the query; if that child exists we go there, otherwise we must take the same bit. All numbers must be inserted with the same number of bits, with leading zeros, otherwise the positions do not match. A query takes about 31 steps, so all pairs cost O(31·N) and not O(N²).

## 🔗 10. Maximum XOR with Elements from Array (Query-based)

```cpp
// For each query (xi, mi), find max XOR of xi with any array element ≤ mi

vector<int> maximizeXOR(vector<int>& nums, vector<vector<int>>& queries) {
    sort(nums.begin(), nums.end());

    // Sort queries by mi (offline processing)
    int q = queries.size();
    vector<int> idx(q);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        return queries[a][1] < queries[b][1];
    });

    XORTrie trie;
    vector<int> result(q);
    int ni = 0;

    for (int i : idx) {
        int xi = queries[i][0], mi = queries[i][1];

        // Insert all nums ≤ mi
        while (ni < (int)nums.size() && nums[ni] <= mi) {
            trie.insert(nums[ni]);
            ni++;
        }

        if (ni == 0)
            result[i] = -1;      // no valid number ≤ mi
        else
            result[i] = trie.maxXOR(xi);
    }

    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Tries/Theory/06_Max_XOR_with_Limit.cpp`

## 🌲 11. Compressed Trie (Patricia Trie / Radix Tree)

A standard Trie wastes space when strings have long non-branching chains. A compressed Trie merges chains of single-child nodes into a single edge labeled with the entire substring.

```text
Standard Trie for {"interview", "interact"}:
root → i → n → t → e → r → v → i → e → w
                          ↘ a → c → t

Compressed (Patricia) Trie:
root → "inter" → "view"
              ↘ "act"
```

**Why it matters:** For n strings of average length L, a standard Trie uses O(n × L) nodes. A compressed Trie uses O(n) nodes (each insertion adds at most 2 new nodes — one for the split point and one for the new string).

```cpp
struct CompressedTrieNode {
    unordered_map<char, CompressedTrieNode*> children;
    string label;     // the edge label (substring)
    bool isEnd = false;

    CompressedTrieNode(string lbl = "") : label(lbl) {}
};
```

Implementation of compressed Trie is significantly more complex than standard Trie. In competitive programming, standard Trie with arrays is almost always sufficient given the constraint n ≤ 10^5.

> 📁 Runnable file: `DSA Patterns/Tries/Theory/07_Compressed_Trie_Node.cpp`

## 🔢 12. Trie for Counting Distinct Substrings

Every distinct substring of a string s corresponds to a path in the Suffix Trie (Trie of all suffixes).

```cpp
// Build suffix trie and count distinct substrings
// Naive approach — O(n^2) space and time
int countDistinctSubstrings(string s) {
    Trie trie;
    int n = s.size();

    // Insert every suffix
    for (int i = 0; i < n; i++)
        trie.insert(s.substr(i));

    // Count total nodes created (each node = one distinct non-empty prefix = one distinct substring)
    // Implementation: track node creation count in Trie
    return trie.nodeCount - 1;  // subtract root
}
```

> ⚠️ For large strings, use Suffix Automaton or Suffix Array instead — they handle this in O(n) space.

> 📁 Runnable file: `DSA Patterns/Tries/Theory/08_Count_Distinct_Substrings.cpp`

## 🎯 13. Word Search in Grid — Trie Optimization

**Problem:** Given a grid of characters and a list of words, find all words that exist in the grid (can move in 4 directions).

**Naive:** Run DFS for each word separately — O(words × 4^L × grid cells). Trie optimization: Build Trie of all words, run one DFS that checks the Trie simultaneously — O(4^L × grid cells) regardless of word count.

```cpp
struct TrieNode {
    TrieNode* children[26];
    string word;   // non-empty when a complete word ends here
    TrieNode() : word("") {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
};

vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
    // Build Trie from word list
    TrieNode* root = new TrieNode();
    for (string& w : words) {
        TrieNode* curr = root;
        for (char c : w) {
            int idx = c - 'a';
            if (!curr->children[idx])
                curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
        }
        curr->word = w;   // store complete word at terminal node
    }

    int rows = board.size(), cols = board[0].size();
    vector<string> result;
    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    function<void(int, int, TrieNode*)> dfs = [&](int r, int c, TrieNode* node) {
        char ch = board[r][c];
        if (ch == '#') return;         // visited marker
        int idx = ch - 'a';
        TrieNode* next = node->children[idx];
        if (!next) return;             // no word with this prefix

        if (!next->word.empty()) {
            result.push_back(next->word);
            next->word = "";           // avoid duplicates
        }

        board[r][c] = '#';             // mark visited
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols)
                dfs(nr, nc, next);
        }
        board[r][c] = ch;              // restore
    };

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            dfs(r, c, root);

    return result;
}
```

Why Trie here? Without Trie, for each cell you'd restart a DFS for every word. With Trie, a single DFS from each cell simultaneously checks all words — if the current path doesn't match any word prefix, the Trie returns null immediately and DFS backtracks early.

> 📁 Runnable file: `DSA Patterns/Tries/Theory/09_Word_Search_II.cpp`

## 🔁 14. Palindrome Pairs Using Trie

**Problem:** Given a list of words, find all pairs (i, j) where words[i] + words[j] is a palindrome.

```cpp
// Insert reversed words into Trie with their index
// For each word, check:
// Case 1: word + reversed_suffix (remaining Trie part is palindrome)
// Case 2: palindrome_prefix + word (word maps to exact reversed word)

struct PalindromeTrie {
    struct TrieNode {
        int children[26];
        int wordIdx;              // index of word ending here (-1 if none)
        vector<int> palindromeIdx;  // indices where suffix from here is palindrome

        TrieNode() : wordIdx(-1) {
            fill(children, children + 26, -1);
        }
    };

    vector<TrieNode> nodes;

    PalindromeTrie() { nodes.emplace_back(); }

    bool isPalin(string& s, int lo, int hi) {
        while (lo < hi)
            if (s[lo++] != s[hi--]) return false;
        return true;
    }

    void insert(string& word, int idx) {
        int curr = 0;
        for (int i = word.size() - 1; i >= 0; i--) {
            // If suffix word[0..i] is palindrome, store idx
            if (isPalin(word, 0, i))
                nodes[curr].palindromeIdx.push_back(idx);

            int c = word[i] - 'a';
            if (nodes[curr].children[c] == -1) {
                nodes[curr].children[c] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[c];
        }
        nodes[curr].wordIdx = idx;
        nodes[curr].palindromeIdx.push_back(idx);
    }

    void search(string& word, int idx, vector<pair<int,int>>& result) {
        int curr = 0;
        for (int i = 0; i < (int)word.size(); i++) {
            // If a complete reversed word is here and remaining word[i..] is palindrome
            if (nodes[curr].wordIdx != -1 &&
                nodes[curr].wordIdx != idx &&
                isPalin(word, i, word.size() - 1))
                result.push_back({idx, nodes[curr].wordIdx});

            int c = word[i] - 'a';
            if (nodes[curr].children[c] == -1) return;
            curr = nodes[curr].children[c];
        }

        // At end of word — collect all palindrome suffixes
        for (int j : nodes[curr].palindromeIdx)
            if (j != idx)
                result.push_back({idx, j});
    }
};
```

> 📁 Runnable file: `DSA Patterns/Tries/Theory/10_Palindrome_Pairs.cpp`

## 🔴 15. Edge Cases and Common Pitfalls

🔴 Calling search before any insert: An empty Trie has only the root node with all null children. search will immediately return false at the first character — correct behavior, no crash. But always verify Trie is initialized.

🔴 Forgetting isEnd flag: The path root → a → p → p exists whether you inserted "app" or "apple". Without isEnd, you can't distinguish between them.

```cpp
// WRONG — treats prefix "ap" as a valid word if "app" was inserted:
bool search(string word) {
    // ... traverse ...
    return curr != nullptr;   // BUG: returns true for any prefix!
}

// CORRECT:
return curr != nullptr && curr->isEnd;
```

🔴 Memory leak — not deleting Trie nodes: Always implement a destructor or use smart pointers.

```cpp
void deleteTrie(TrieNode* node) {
    if (!node) return;
    for (int i = 0; i < 26; i++)
        deleteTrie(node->children[i]);
    delete node;
}

~Trie() { deleteTrie(root); }
```

🔴 Using 1 << k instead of 1LL << k in XOR Trie for 32-bit numbers: When BITS = 31, 1 << 31 is undefined behavior for int. Use 1LL << i or 1u << i.

```cpp
// DANGEROUS:
int bit = (num >> 31) & 1;   // right shift of negative signed int — implementation-defined

// SAFE:
int bit = ((unsigned)num >> i) & 1;
// OR: process only up to 30 bits for typical CP problems
```

🔴 Off-by-one in XOR Trie bit range: If numbers can go up to 10^9 < 2^30, use BITS = 29 (bits 0 to 29). If up to 2^31 - 1, use BITS = 30.

```cpp
// For numbers up to 10^9:
const int BITS = 29;   // 2^30 > 10^9, so bits 0-29 suffice
for (int i = BITS; i >= 0; i--) { ... }
```

🔴 XOR Trie query on empty Trie: If no numbers are inserted and you call maxXOR, you'll dereference null pointers. Check if the Trie is empty before querying.

🔴 Duplicate words with wordCount: If you insert "apple" twice and want to count distinct words, track isEnd only. If you want to count all insertions (including duplicates), use wordCount. Be clear which one the problem needs.

🔴 prefixCount not decremented during deletion: If you implement deletion without updating prefixCount, all prefix-count queries after deletion will return stale values.

## 📐 16. Space and Time Complexity Analysis

### 🔵 Standard Trie

```text
Space: O(ALPHABET_SIZE × N × L)
  - N = number of words
  - L = average length of words
  - ALPHABET_SIZE = 26 for lowercase letters

BUT in the best case (heavy prefix sharing):
  Space: O(ALPHABET_SIZE × T)
  where T = total characters in Trie (much less than N × L)
```

**Example:**

- 10,000 words each of length 10, all starting with "pre" (3 chars shared)
- Standard: 10,000 × 10 × 26 bytes = 26,000,000 bytes ≈ 26 MB
- With prefix sharing: (3 + 10,000 × 7) × 26 bytes ≈ 18 MB
- Worst case (no sharing): same as standard

### 🔵 XOR Trie

```text
Space: O(N × BITS)
  - N = number of integers
  - BITS = 31 for 32-bit integers

Time per insert:  O(BITS)
Time per query:   O(BITS)
```

### 🔵 Operations Summary

| Operation | Time | Space |
|---|---|---|
| Insert word | O(L) | O(L × ALPHA) per new path |
| Search exact | O(L) | O(1) extra |
| Search prefix | O(L) | O(1) extra |
| Count with prefix | O(L) | O(1) extra |
| Delete word | O(L) | O(1) extra |
| Autocomplete | O(L + output) | O(output) |
| XOR insert | O(BITS) | O(BITS) |
| XOR max query | O(BITS) | O(1) extra |

### 🎤 Interview Q&A

**❓ How large can a trie become, and how do you reduce the memory?**

In the worst case no prefixes are shared, and there is one node per character of the input. With 26 pointers of 8 bytes, that is more than 200 bytes per character. Options are: 4-byte indices into one array of nodes, a hash map or a sorted small vector for the children, or a compressed trie that joins chains of single children into one edge, so it has at most 2·N nodes for N words. If the words are known in advance, a sorted array with binary search also answers prefix queries with no additional memory.

## 🎯 17. Classic Problems and Pattern Recognition

> 📌 "Is word in dictionary?" → Standard Trie search(word).

> 📌 "How many words start with prefix P?" → Trie with prefixCount at each node. countPrefix(P) in O(|P|).

> 📌 "Autocomplete — list all words matching prefix" → Navigate to prefix end node, then DFS to collect all words. O(L + output).

> 📌 "Maximum XOR of two elements in array" → XOR Trie. Insert all, query each. O(n × BITS).

> 📌 "For each element, find max XOR with previous elements" → XOR Trie, insert as you go, query before or after each insert.

> 📌 "Word search in grid" → Build Trie from word list. Single DFS on grid checking Trie simultaneously.

> 📌 "Minimum XOR of element with array" → XOR Trie but greedily pick the SAME bit (not opposite) at each level.

> 📌 "Count distinct substrings" → Insert all suffixes into Trie, count nodes. (Better: Suffix Array or SA+LCP.)

> 📌 "Replace words with shortest root" → Build Trie from dictionary of roots. For each word, find shortest prefix that is a root.

```cpp
string replaceWords(vector<string>& dictionary, string sentence) {
    Trie trie;
    for (string& root : dictionary)
        trie.insert(root);

    istringstream iss(sentence);
    string word, result = "";

    while (iss >> word) {
        if (!result.empty()) result += " ";

        // Find shortest root that is a prefix of word
        TrieNode* curr = trie.root;
        string replacement = word;

        for (int i = 0; i < (int)word.size(); i++) {
            int idx = word[i] - 'a';
            if (!curr->children[idx]) break;
            curr = curr->children[idx];
            if (curr->isEnd) {
                replacement = word.substr(0, i + 1);
                break;
            }
        }

        result += replacement;
    }

    return result;
}
// dictionary = ["cat","bat","rat"], sentence = "the cattle was rattled by the battery"
// → "the cat was rat by the bat"
```

> 📁 Runnable file: `DSA Patterns/Tries/Theory/11_Replace_Words.cpp`

## 🔗 18. Trie vs Other Data Structures — When to Use Trie

**Use Trie when:**

- You need fast prefix queries (autocomplete, prefix count, prefix search)
- You have a common prefix-sharing pattern in your data
- You need to find the maximum/minimum XOR with binary Trie
- You need to search for multiple patterns simultaneously in a text (Aho-Corasick builds on Trie)

Don't use Trie when:

- You only need exact match queries → use unordered\_map or unordered\_set
- Memory is very tight → each Trie node with 26 pointers costs \~200 bytes
- Strings are over a large/variable alphabet → use HashMap children or consider other structures
- You need substring search (not just prefix) → use KMP, Z-algorithm, Suffix Array

## 🧠 19. Aho-Corasick — Trie + Failure Links (Advanced)

Aho-Corasick extends a Trie with failure links (like KMP's LPS array) to simultaneously search for multiple patterns in a text in O(n + m + output) time where n = text length, m = total pattern length.

```cpp
struct AhoCorasick {
    struct Node {
        int children[26];
        int fail;           // failure link
        vector<int> output; // pattern indices ending here

        Node() : fail(0) {
            fill(children, children + 26, -1);
        }
    };

    vector<Node> nodes;

    AhoCorasick() { nodes.emplace_back(); }

    void insert(string& pattern, int idx) {
        int curr = 0;
        for (char c : pattern) {
            int ci = c - 'a';
            if (nodes[curr].children[ci] == -1) {
                nodes[curr].children[ci] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[ci];
        }
        nodes[curr].output.push_back(idx);
    }

    void build() {
        queue<int> q;

        // Initialize: root's children get fail link to root
        for (int c = 0; c < 26; c++) {
            if (nodes[0].children[c] == -1)
                nodes[0].children[c] = 0;    // missing child → root
            else {
                nodes[nodes[0].children[c]].fail = 0;
                q.push(nodes[0].children[c]);
            }
        }

        while (!q.empty()) {
            int curr = q.front(); q.pop();

            for (int c = 0; c < 26; c++) {
                int child = nodes[curr].children[c];

                if (child == -1) {
                    // Missing child → follow fail link
                    nodes[curr].children[c] = nodes[nodes[curr].fail].children[c];
                } else {
                    nodes[child].fail = nodes[nodes[curr].fail].children[c];
                    // Inherit output from fail link
                    auto& fout = nodes[nodes[child].fail].output;
                    nodes[child].output.insert(
                        nodes[child].output.end(), fout.begin(), fout.end()
                    );
                    q.push(child);
                }
            }
        }
    }

    // Search text and return all (pattern_idx, position) matches
    vector<pair<int,int>> search(string& text) {
        vector<pair<int,int>> matches;
        int curr = 0;

        for (int i = 0; i < (int)text.size(); i++) {
            curr = nodes[curr].children[text[i] - 'a'];
            for (int patIdx : nodes[curr].output)
                matches.push_back({patIdx, i});
        }

        return matches;
    }
};
```

**When to use Aho-Corasick:**

- Multiple pattern search in a single text pass
- Competitive programming problems asking for all occurrences of k patterns in a text
- Virus scanning, spam filtering (multiple keyword detection)

> 📁 Runnable file: `DSA Patterns/Tries/Theory/12_Aho_Corasick.cpp`

## 🎓 20. The Questions You Should Answer Cold

**❓ What is the difference between search and startsWith in a Trie?**

search(word) returns true only if word was explicitly inserted — the path exists AND isEnd is true at the final node. startsWith(prefix) returns true if the path exists regardless of isEnd — it only checks if any inserted word starts with that prefix.

**❓ Why is a Trie more memory-efficient than storing all strings separately when they share prefixes?**

Common prefixes are physically shared — stored once in the Trie tree. If 1000 strings all start with "program", those 7 characters occupy exactly 7 nodes in the Trie regardless of how many strings share them. Storing all 1000 strings separately would store "program" 1000 times.

**❓ Why does XOR Trie process bits from MSB to LSB?**

To maximize XOR, we want to make the highest-value bits 1 first. MSB contributes 2^30 while LSB contributes 1. Processing MSB first and greedily picking opposite bits ensures we maximize the contribution of the most significant bit positions before worrying about less significant ones.

**❓ When would you use a HashMap for Trie children instead of an array?**

When the alphabet is large or variable (Unicode characters, arbitrary characters, digits and letters combined). An array of 26 pointers wastes 26 × 8 = 208 bytes per node even when most children are null. A HashMap only stores existing children, saving memory when the alphabet is large but actual children per node are sparse.

**❓ Can a Trie have duplicate words? How do you handle them?**

A Trie can handle duplicates by using a wordCount integer at each terminal node instead of a boolean isEnd. wordCount++ on insert, wordCount-- on delete. search returns true if wordCount > 0.

**❓ What is the time complexity of finding all words in a grid using Trie vs brute force?**

Brute force: O(W × R × C × 4^L) where W = number of words, L = max word length. Trie: O(R × C × 4^L) — the Trie eliminates the W factor because all words are checked simultaneously in one DFS pass per cell.

**❓ Why does standard Trie use O(ALPHABET × N × L) space in the worst case?**

Worst case is when no two strings share any prefix. Then each string creates L entirely new nodes, each needing ALPHABET child pointers. With N strings this gives N × L nodes, each of size ALPHABET. In practice (heavy prefix sharing), space is much less.

## 🏁 Summary — The Core Mental Model

A Trie is a tree where paths spell words and common prefixes share nodes. The root represents the empty string, and every path from root to any node represents a unique prefix of some stored string.

The three defining properties that make Tries uniquely powerful:

1. Prefix sharing — common prefixes are stored once, not once per string. This is what makes prefix queries O(|prefix|) regardless of how many strings match.
2. Natural lexicographic ordering — children indexed 0-25 (a-z) means in-order traversal naturally produces alphabetical output. The lexicographically smallest string with a given prefix is found by always taking the leftmost (lowest-indexed) child.
3. Simultaneous multi-pattern check — one traversal of the Trie can simultaneously verify all inserted patterns against a query, enabling the word search grid optimization and Aho-Corasick multiple pattern matching.

**The power hierarchy:**

- Standard Trie → O(L) prefix queries, autocomplete, word existence
- Trie with counts → O(L) prefix counting, ranking
- XOR Trie → O(BITS) maximum XOR queries on integers
- Aho-Corasick → O(n + m + output) simultaneous multi-pattern search in text

Everything in Trie theory — from the elegance of prefix sharing reducing memory, to the XOR Trie's greedy bit-by-bit maximization, to Aho-Corasick's failure links turning a Trie into a finite automaton — flows from one fact: a Trie decomposes strings into individual characters and organizes them as a tree, so any query that walks character by character through the tree costs only O(query length), completely independent of how many strings are stored. 🚀

## ⚡ Cheat Sheet

| Operation | Time | Note |
|---|---|---|
| Insert, search, prefix, delete | O(L) | independent of the number of words |
| Count words with a prefix | O(L) | prefixCount |
| All words with a prefix | O(L + size of the subtree) | |
| Maximum XOR with x | O(bits) | go to the opposite bit |
| Many patterns in a text | O(text + matches) | Aho-Corasick |

> 🔑 Path = prefix, flag = word. `startsWith` ignores the flag, `search` needs it.
