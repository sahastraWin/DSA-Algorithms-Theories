# 📘 Tries — Algorithms and Programs

> 🎯 After these notes you can code 14 trie techniques: array and map tries, compressed tries, XOR tries, persistent tries and Aho-Corasick.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Basics: 1-3"] --> B["Memory: 4-6"]
  A --> C["XOR: 7-9"]
  C --> D["Persistent, XOR < K: 10, 13"]
  A --> E["Aho-Corasick, DP: 11-12"]
  D --> F["Euler tour: 14"]
```

## 🟡 BASICS

### 1. Standard Trie

**Theory:** A Trie (prefix tree / retrieval tree) is a tree where each edge represents a character, and each root-to-node path represents a prefix. All strings sharing a common prefix share the same path from root. Ideal for dictionary, autocomplete, and prefix-based lookups.

**Key properties:**

- Root = empty string
- Each node has up to 26 children (for lowercase English)
- Nodes marked isEnd = true → a complete word ends here
- Common prefix is stored only once → space-efficient for similar strings

```text
Insert: "cat", "cap", "car", "bat"

        root
       /    \
      c      b
      |      |
      a      a
    / | \    |
   t  p  r   t
(end)(end)(end)(end)
```

### 2. Search / Insert / Delete

**Theory:** All three core operations run in O(L) where L = length of the string — independent of how many strings are stored. This is the key advantage over hash maps (amortized O(L) but with collision overhead) and BSTs (O(L log n)).

**Insert:** Traverse character by character. If child doesn't exist, create it. Mark isEnd at last character.

**Search:** Traverse character by character. If any child missing → not found. Check isEnd at last character.

**Delete:** Recursively delete nodes that are no longer needed (no other words pass through them and no end marker).

```cpp
struct Trie {
    int ch[26]; bool isEnd;
    Trie(): isEnd(false) { fill(ch, ch+26, -1); }
};
vector<Trie> t(1); // node 0 = root

void insert(string& s) {
    int cur = 0;
    for(char c : s) {
        int i = c-'a';
        if(t[cur].ch[i] == -1) { t[cur].ch[i] = t.size();
t.emplace_back(); }
        cur = t[cur].ch[i];
    }
    t[cur].isEnd = true;
}

bool search(string& s) {
    int cur = 0;
    for(char c : s) {
        int i = c-'a';
        if(t[cur].ch[i] == -1) return false;
        cur = t[cur].ch[i];
    }
    return t[cur].isEnd;
}
```

| Operation | Time | Space |
|---|---|---|
| Insert | O(L) | O(L × 26) worst |
| Search | O(L) | O(1) |
| Delete | O(L) | O(1) |

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/01_StandardTrie_Insert_Search_Delete.cpp`

```cpp file="Tries/Exercises/01_StandardTrie_Insert_Search_Delete.cpp"
```

### 3. Prefix Search

**Theory:** Check if any word in the dictionary starts with a given prefix. Traverse the trie character by character — if you can traverse all characters of the prefix without hitting a missing child, the prefix exists. No need to check isEnd — reaching the last prefix character is enough.

```cpp
bool startsWith(string& prefix) {
    int cur = 0;
    for(char c : prefix) {
        int i = c-'a';
        if(t[cur].ch[i] == -1) return false; // prefix not present
        cur = t[cur].ch[i];
    }
    return true; // reached end of prefix → at least one word has it
}

// Count words with given prefix:
int countPrefix(string& prefix) {
    int cur = 0;
    for(char c : prefix) {
        int i = c-'a';
        if(t[cur].ch[i] == -1) return 0;
        cur = t[cur].ch[i];
    }
    return t[cur].cnt; // store cnt = number of words passing through this node
}
```

> 💡 Store a cnt field per node incremented on insert → O(1) prefix count queries.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/02_PrefixSearch.cpp`

```cpp file="Tries/Exercises/02_PrefixSearch.cpp"
```

## 🟠 MEMORY OPTIMIZATION

### 4. Trie using Arrays

**Theory:** Represent trie nodes as a 2D array ch[MAXNODES][26]. Each row = one node, each column = one character. Faster than pointer-based tries due to cache locality — array accesses are sequential in memory. Standard competitive programming implementation.

```cpp
const int MAXN = 1e6;
int ch[MAXN][26], isEnd[MAXN], cnt[MAXN], tot = 1;
// node indices start from 1 (0 = null/missing)

void insert(string& s) {
    int cur = 1;
    for(char c : s) {
        int i = c-'a';
        if(!ch[cur][i]) ch[cur][i] = ++tot;
        cur = ch[cur][i];
        cnt[cur]++;
    }
    isEnd[cur]++;
}

bool search(string& s) {
    int cur = 1;
    for(char c : s) {
        int i = c-'a';
        if(!ch[cur][i]) return false;
        cur = ch[cur][i];
    }
    return isEnd[cur] > 0;
}
```

> ⚡ Pre-allocate ch[MAXN][26] as global — faster than dynamic allocation. Reset with memset between test cases.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/03_TrieUsingArrays.cpp`

```cpp file="Tries/Exercises/03_TrieUsingArrays.cpp"
```

#### 🎤 Interview Q&A

**❓ Why do contest programmers store tries in arrays?**

All nodes lie in one block, a child is a 4-byte index, and allocation is just a counter. That needs half the memory of 8-byte pointers and is much faster than calling new for every node, and there is nothing to free: reset the counter and clear the used rows. The number of nodes must be estimated: total characters plus one, times the number of bits for an XOR trie. A vector of arrays grows automatically and avoids guessing.

### 5. Trie using Hash Maps

**Theory:** Replace the children[26] array with an unordered\_map<char, int>. Saves memory when the alphabet is large (Unicode, DNA sequences, arbitrary characters) — only allocates space for characters that actually appear. Trade-off: slightly slower due to hash map overhead vs O(1) array indexing.

```cpp
struct TrieNode {
    unordered_map<char, TrieNode*> ch;
    bool isEnd = false;
};

void insert(TrieNode* root, string& s) {
    TrieNode* cur = root;
    for(char c : s) {
        if(!cur->ch.count(c)) cur->ch[c] = new TrieNode();
        cur = cur->ch[c];
    }
    cur->isEnd = true;
}
```

| Property | Array Trie | HashMap Trie |
|---|---|---|
| Space | O(MAXNODES × 26) | O(total chars inserted) |
| Access time | O(1) | O(1) avg, O(n) worst |
| Alphabet | Fixed (26) | Any size |
| Cache | ✅ Friendly | ❌ Scattered |

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/04_TrieUsingHashMaps.cpp`

```cpp file="Tries/Exercises/04_TrieUsingHashMaps.cpp"
```

### 6. Compressed Trie (Patricia Trie)

**Theory:** Merge chains of single-child nodes into one edge labeled with a substring (not a single character). Reduces number of nodes from O(total chars) to O(number of strings). Each edge stores a string range [l, r] into original string. Used internally in Suffix Trees.

```text
Standard Trie for {"interview", "internal", "inter"}: i→n→t→e→r→(end) + v→i→e→w + n→a→l

Compressed (Patricia) Trie:
        root
         |
       "inter"
      /   |   \
   (end) "nal" "view"
          |     |
         end   end
```

```cpp
struct CompNode {
    map<char, pair<int,int>> ch; // ch[c] = {nodeId, edge substring [l,r]}
    bool isEnd = false;
};
// On insert: find longest common prefix with existing edge,
// split edge if needed, continue from split point
```

> 🧠 Compressed trie has at most 2n-1 nodes for n strings. Suffix tree = compressed trie of all suffixes — O(n) nodes despite O(n²) total suffix chars.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/05_CompressedTrie.cpp`

```cpp file="Tries/Exercises/05_CompressedTrie.cpp"
```

## 🔵 XOR TRIES

### 7. Binary (0/1) Trie

**Theory:** Store integers bit by bit from Most Significant Bit to Least Significant Bit. Each node has at most 2 children: 0-branch and 1-branch. Depth = number of bits (usually 30 or 31 for 32-bit integers). Enables O(log MAX) XOR queries — find the number in the trie that maximizes/minimizes XOR with a query.

```cpp
int ch[MAXN][2], tot = 1;

void insert(int x) {
    int cur = 1;
    for(int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1;
        if(!ch[cur][bit]) ch[cur][bit] = ++tot;
        cur = ch[cur][bit];
    }
}

int maxXOR(int x) {
    int cur = 1, res = 0;
    for(int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1;
        int want = 1 - bit; // prefer opposite bit for max XOR
        if(ch[cur][want]) { res |= (1<<i); cur = ch[cur][want];
}
        else cur = ch[cur][bit]; // forced to take same bit
    }
    return res;
}
```

> 🧠 At each bit level, greedily take the opposite bit if available → maximizes XOR from MSB down.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/06_BinaryTrie_01Trie.cpp`

```cpp file="Tries/Exercises/06_BinaryTrie_01Trie.cpp"
```

### 8. Max XOR Pair

**Theory:** Find two numbers in an array whose XOR is maximum. Insert all numbers into binary trie. For each number x, query the trie for the number that maximizes x XOR y (greedily take opposite bit at each level). Answer = max over all queries.

```cpp
int maxXORPair(vector<int>& a) {
    // Build trie with all elements
    for(int x : a) insert(x);
    int ans = 0;
    for(int x : a)
        ans = max(ans, maxXOR(x)); // query best XOR for each x
    return ans;
}
```

| Case | Time | Space |
|---|---|---|
| All | O(n × 30) = O(n log | MAX) O(n × 30) |

> 💡 Brute force = O(n²). Trie = O(n log MAX). For n=10⁵, log MAX=30 → 3×10⁶ ops vs 10¹⁰.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/07_MaxXORPair.cpp`

```cpp file="Tries/Exercises/07_MaxXORPair.cpp"
```

### 9. Max XOR Subarray

**Theory:** Find subarray [l, r] with maximum XOR. Key insight: XOR(l, r) = prefXOR[r] XOR prefXOR[l-1]. So for each r, find prefXOR[j] (j < r) that maximizes prefXOR[r] XOR prefXOR[j] — exactly the max XOR pair problem on prefix XORs! Insert prefix XOR values into trie as you go.

```cpp
int maxXORSubarray(vector<int>& a) {
    int n = a.size(), prefXOR = 0, ans = 0;
    insert(0); // insert prefix XOR of empty prefix
    for(int x : a) {
        prefXOR ^= x;
        ans = max(ans, maxXOR(prefXOR)); // best XOR with any previous prefix
        insert(prefXOR);
    }
    return ans;
}
```

> 🔥 O(n log MAX). The insert(0) handles subarrays starting from index 0.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/08_MaxXORSubarray.cpp`

```cpp file="Tries/Exercises/08_MaxXORSubarray.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you find the subarray with the maximum XOR?**

The XOR of a[l..r] equals pre[r+1] ^ pre[l]. So the task becomes the maximum XOR of a pair among the prefix values. Insert pre[0] = 0 first, which stands for subarrays that start at index 0, then for every prefix query the trie and insert it. That is O(N·31). The same reduction from a subarray to a pair of prefixes is used for "number of subarrays with XOR equal to K", there with a hash map.

## 🔴 ADVANCED CP

### 10. Persistent Trie

**Theory:** A persistent data structure maintains all historical versions. Instead of modifying nodes in place, create new nodes only along the modified path (path copying). For a trie of depth 30, each insert creates at most 30 new nodes. Query "state after i insertions" by using version i's root pointer.

```cpp
// Each version has its own root; nodes are never modified
int ch[MAXN][2], tot = 0;
vector<int> roots; // roots[i] = root of trie after i insertions

int insert(int prev, int x) { // returns new root
    int root = ++tot, cur = root;
    for(int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1;
        ch[cur][bit^1] = ch[prev][bit^1]; // copy unchanged child
        ch[cur][bit]   = ++tot;           // new node on modified path
        cur = ch[cur][bit]; prev = ch[prev][bit];
    }
    return root;
}

// Query: max XOR of x with any element inserted in versions [l, r]
// Use roots[r] and roots[l-1] simultaneously — count nodes to decide which path to take
int queryXOR(int vl, int vr, int x) {
    int res = 0;
    for(int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1, want = 1-bit;
        // if version vr has more nodes in 'want' branch than version vl → element exists in range
        if(ch[vr][want] - ch[vl][want] > 0) { res |= (1<<i); vr = ch[vr][want]; vl = ch[vl][want]; }
        else { vr = ch[vr][bit]; vl = ch[vl][bit]; }
    }
    return res;
}
```

> 🔥 Used for: max XOR in range [l,r], k-th XOR, offline range queries on tries.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/09_PersistentTrie.cpp`

```cpp file="Tries/Exercises/09_PersistentTrie.cpp"
```

#### 🎤 Interview Q&A

**❓ What can a persistent trie answer that a normal one cannot?**

Queries on a range of the array, such as the maximum XOR of x with any a[i], l ≤ i ≤ r. Version i contains the first i numbers, and each node stores how many numbers pass through it. A child exists inside the range if its count in version r is larger than in version l − 1. We walk down both versions together and take the opposite bit when that difference is positive. Each insertion creates only about 31 new nodes, so the memory is O(31·N).

### 11. Aho-Corasick Automaton 🔥

**Theory:** Build a trie of all patterns. Add failure links (like KMP's failure function but on a trie): fail[v] = longest proper suffix of the string at node v that is also a prefix of some pattern. Build failure links via BFS. Text traversal: follow trie edges, fall back on failure links on mismatch. Finds all occurrences of all patterns in O(n + total pattern length + matches).

```cpp
struct AhoCorasick {
    vector<array<int,26>> ch;
    vector<int> fail, out; // out[v] = pattern index ending here
    int tot = 1;
    AhoCorasick(){ ch.push_back({}); fail.push_back(0);
out.push_back(-1); }

    void insert(string& s, int id) {
        int cur = 0;
        for(char c : s) {
            int i = c-'a';
            if(!ch[cur][i]){ ch[cur][i]=tot++; ch.push_back({});
fail.push_back(0); out.push_back(-1); }
            cur = ch[cur][i];
        }
        out[cur] = id;
    }

    void build() { // BFS to compute failure links
        queue<int> q;
        for(int c = 0; c < 26; c++)
            if(ch[0][c]) q.push(ch[0][c]);
        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(int c = 0; c < 26; c++) {
                if(ch[u][c]) { fail[ch[u][c]] = ch[fail[u]][c];
q.push(ch[u][c]); }
                else ch[u][c] = ch[fail[u]][c]; // shortcut: redirect to fail's child
            }
        }
    }

    void search(string& text) {
        int cur = 0;
        for(char c : text) {
            cur = ch[cur][c-'a'];
            for(int v = cur; v; v = fail[v])
                if(out[v] != -1) { /* pattern out[v] found */ }
        }
    }
};
```

| Phase | Time |
|---|---|
| Build trie | O(Σ |
| Build fail links | O(Σ |
| Search text | O( |

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/10_AhoCorasick.cpp`

```cpp file="Tries/Exercises/10_AhoCorasick.cpp"
```

### 12. Trie with DP

**Theory:** Combine trie structure with dynamic programming. DP state lives on trie nodes — process strings character by character, propagate DP values along trie edges. Used for: counting strings with constraints, shortest/longest string matching, digit DP on tries.

**Example:** Count strings from a set that are prefixes of a query:

```cpp
// dp[node] = number of words in trie that are prefixes of query
int countPrefixMatches(string& query) {
    int cur = 0, cnt = 0;
    for(char c : query) {
        int i = c-'a';
        if(t[cur].ch[i] == -1) break;
        cur = t[cur].ch[i];
        if(t[cur].isEnd) cnt++; // this trie word is a prefix of query
    }
    return cnt;
}
```

**Example:** Number of ways to split string into dictionary words (Word Break II):

```cpp
// dp[i] = number of ways to form s[0..i-1] using dictionary
// At each position, traverse trie to find all valid dictionary words ending here
vector<int> dp(n+1, 0); dp[0] = 1;
for(int i = 0; i < n; i++) {
    if(!dp[i]) continue;
    int cur = 0;
    for(int j = i; j < n; j++) {
        int c = s[j]-'a';
        if(t[cur].ch[c]==-1) break;
        cur = t[cur].ch[c];
        if(t[cur].isEnd) dp[j+1] += dp[i];
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/11_TrieWithDP.cpp`

```cpp file="Tries/Exercises/11_TrieWithDP.cpp"
```

### 13. XOR Less Than K

**Theory:** Count pairs (aᵢ, aⱼ) with i < j such that aᵢ XOR aⱼ < K. For each element x, query the trie (containing all previous elements) for count of numbers y such that x XOR y < K. At each bit of K:

- If K's bit = 1: all pairs going the same bit direction as x contribute (their XOR has 0 in this bit, definitely < K so far) — add their count. Then must go the opposite direction (XOR bit = 1 = K's bit, continue).
- If K's bit = 0: must go the same direction (XOR bit = 0 = K's bit, continue).

```cpp
int ch[MAXN][2], cnt[MAXN], tot = 1;

// Count numbers in trie whose XOR with x is < k
int countLessThan(int x, int k) {
    int cur = 1, res = 0;
    for(int i = 29; i >= 0; i--) {
        int xb = (x>>i)&1, kb = (k>>i)&1;
        if(kb == 1) {
            // XOR bit = 0 (same direction): these pairs have XOR < k at this bit → count all
            if(ch[cur][xb]) res += cnt[ch[cur][xb]];
            // must take opposite to keep XOR bit = 1 = kb (continue comparing)
            if(!ch[cur][xb^1]) break;
            cur = ch[cur][xb^1];
        } else {
            // must take same direction (XOR bit = 0 = kb, continue)
            if(!ch[cur][xb]) break;
            cur = ch[cur][xb];
        }
    }
    return res;
}

long long countPairsXORLessK(vector<int>& a, int k) {
    long long ans = 0;
    for(int x : a) { ans += countLessThan(x, k); insert(x); }
    return ans;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/12_XORLessThanK.cpp`

```cpp file="Tries/Exercises/12_XORLessThanK.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you count pairs with XOR less than K?**

For each x walk down the trie along the bits of K. If the current bit of K is 1, all numbers in the child with the same bit as x give XOR bit 0 there, which is already smaller, so add the count of that whole subtree and continue in the opposite child. If the bit of K is 0, the XOR bit must be 0, so continue in the same child. Numbers with XOR exactly K are not counted. The time is O(N·31), with counts stored in the nodes.

### 14. Trie + Euler Tour

**Theory:** Map a trie to a linear array using DFS/Euler tour (entry time tin[v] and exit time tout[v]). All nodes in a subtree of v occupy the contiguous range [tin[v], tout[v]]. This converts subtree queries on the trie into range queries on an array — solvable with BIT/segment tree. Used for: counting strings with a given prefix (subtree of prefix node), range updates on all strings sharing a prefix.

```cpp
int tin[MAXN], tout[MAXN], order[MAXN], timer = 0;

void dfs(int u) {
    tin[u] = timer;
    order[timer++] = u; // record node in DFS order
    for(int c = 0; c < 26; c++)
        if(t[u].ch[c] != -1) dfs(t[u].ch[c]);
    tout[u] = timer - 1;
}

// After DFS: subtree of node u = positions [tin[u], tout[u]] in order[]
// "All strings with prefix P" = subtree of node reached by traversing P from root
// Query: BIT range sum on [tin[prefix_node], tout[prefix_node]]
```

> 🔥 Enables: offline string prefix queries, adding weights to all strings with a prefix in O(log n), combining trie structure with segment tree / BIT operations.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tries/Exercises/13_TrieEulerTour.cpp`

```cpp file="Tries/Exercises/13_TrieEulerTour.cpp"
```

## 📊 Master Reference Table

| Topic | Core Idea | Time | Space |
|---|---|---|---|
| Standard Trie | Edge = char, root-to-node = prefix | O(L) per op | O(N×26) |
| Insert/Search/Delete | Traverse char by char | O(L) | O(1) extra |
| Prefix Search | Traverse prefix, no isEnd check | O(L) | O(1) |
| Array Trie | 2D array, cache- friendly | O(L) | O(MAXN×26) |
| HashMap Trie | Map children, large alphabets | O(L) avg | O(total chars) |
| Compressed Trie | Merge single- child chains | O(L) | O(n) nodes |
| Binary Trie | Bit-by-bit, depth=30 | O(30) per op | O(n×30) |
| Max XOR Pair | Greedily take opposite bit | O(n log MAX) | O(n log MAX) |
| Max XOR Subarray | Prefix XOR + binary trie | O(n log MAX) | O(n log MAX) |
| Persistent Trie | Path copying, O(30) new nodes/insert | O(log MAX) per op | O(n log MAX) |
| Aho-Corasick | Trie + BFS failure links | O(Σ\|p\| + \|text\|) | O(Σ\|p\|×26) |
| Trie + DP | DP state on trie nodes | Problem- dependent | O(nodes) |
| XOR < K | Bit-by-bit count at split | O(n log MAX) | O(n log MAX) |
| Trie + Euler Tour | DFS order → range queries | O(n log n) queries | O(n) |

## ⚡ Trie Cheat Sheet

```cpp
// Key design decisions:
// 1. Array [MAXN][26] → fastest, fixed alphabet
// 2. map/unordered_map → flexible alphabet, more memory
// 3. Struct + new → clean OOP, slower allocation

// Always store:
// ch[26] or map → children
// isEnd → word ends here
// cnt  → words passing through (for prefix count)
// val  → for XOR tries, DP values, etc.

// Binary Trie:
// Always go MSB to LSB (bit 29 down to 0 for 30-bit numbers)
// Greedy: want = 1 - bit for MAX XOR, want = bit for MIN XOR
// insert(0) first for subarray XOR problems (handles prefix from index 0)

// Persistent Trie:
// New nodes per insert = O(log MAX) = O(30)
// Total nodes = O(n × 30)
// Version array: roots[0] = empty, roots[i] = after i-th insert
```

