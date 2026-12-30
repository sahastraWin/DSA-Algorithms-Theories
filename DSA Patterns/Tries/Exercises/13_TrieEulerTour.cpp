/*
 * QUESTION:
 * Given a Trie of N strings, and Q queries of the form:
 *   - UPDATE (word, val): Add val to the frequency of the given word in the trie.
 *   - QUERY (prefix): Return the sum of frequencies of all words starting
 *     with the given prefix.
 *
 * The key idea: map the Trie onto a flat array using an Euler Tour (DFS in/out times),
 * then use a BIT/Fenwick tree for O(log N) range sum queries.
 *
 * Example:
 *   Insert words: "apple"(freq=3), "app"(freq=2), "apt"(freq=5), "bat"(freq=1)
 *   Query prefix "ap"  -> words starting with "ap": app(2) + apple(3) + apt(5) = 10
 *   Query prefix "app" -> app(2) + apple(3) = 5
 *   Update "app" += 4  -> app freq = 6
 *   Query prefix "app" -> 6 + 3 = 9
 *
 * TIME COMPLEXITY:
 *   Build trie + Euler tour : O(N * L)
 *   Update                  : O(L + log N)  -- L to find node, log N for BIT
 *   Query                   : O(L + log N)  -- L to find prefix node, log N for BIT range sum
 *
 * SPACE COMPLEXITY:
 *   O(N * L)  for trie nodes + O(N * L) for BIT
 *
 * INTUITION (How to think about this):
 *   - In the trie, a "prefix query" asks for the sum over an entire SUBTREE.
 *   - Euler Tour (DFS): assign each node an in-time (entry) and out-time (exit).
 *     All nodes in the subtree of node u have in-times in [in[u], out[u]].
 *   - This maps the 2D subtree sum problem to a 1D range sum problem!
 *   - Place the "frequency" of each word at position in[leaf] in a BIT.
 *   - To query prefix p: find the trie node for p, then range-sum BIT[in[p]..out[p]].
 *   - To update a word's frequency: find the trie node, point-update BIT at in[node].
 *   - This is a general technique: any subtree query on a tree can be converted
 *     to a range query on an array via Euler Tour.
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;

// ---- Trie ----
int ch[MAXN][26];
int nodeCnt = 1; // 0 = null, nodes start from 1 (root = 1)
int inTime[MAXN], outTime[MAXN];
int timer = 0;

void trieInsert(const string& word) {
    int cur = 1; // root
    for (int i = 0; i < (int)word.size(); i++) {
        int c = word[i] - 'a';
        if (ch[cur][c] == 0) {
            ch[cur][c] = ++nodeCnt;
        }
        cur = ch[cur][c];
    }
}

int trieFind(const string& word) {
    int cur = 1;
    for (int i = 0; i < (int)word.size(); i++) {
        int c = word[i] - 'a';
        if (ch[cur][c] == 0) return -1; // not found
        cur = ch[cur][c];
    }
    return cur;
}

// DFS to assign Euler tour times
void dfs(int node) {
    inTime[node] = ++timer;
    for (int c = 0; c < 26; c++) {
        if (ch[node][c] != 0) {
            dfs(ch[node][c]);
        }
    }
    outTime[node] = timer;
}

// ---- Fenwick Tree (BIT) ----
long long bit[MAXN];
int bitSize;

void bitUpdate(int pos, long long val) {
    for (; pos <= bitSize; pos += pos & (-pos))
        bit[pos] += val;
}

long long bitQuery(int pos) {
    long long s = 0;
    for (; pos > 0; pos -= pos & (-pos))
        s += bit[pos];
    return s;
}

long long bitRangeQuery(int l, int r) {
    if (l > r) return 0;
    return bitQuery(r) - bitQuery(l - 1);
}

// ---- Main Operations ----
void updateWord(const string& word, long long val) {
    int node = trieFind(word);
    if (node == -1) return;
    bitUpdate(inTime[node], val);
}

long long queryPrefix(const string& prefix) {
    int node = trieFind(prefix);
    if (node == -1) return 0;
    return bitRangeQuery(inTime[node], outTime[node]);
}

int main() {
    // Initialize trie root
    memset(ch, 0, sizeof(ch));
    nodeCnt = 1; // root is node 1

    // Insert all words into trie first
    vector<string> words = {"apple", "app", "apt", "bat", "ball", "be"};
    for (int i = 0; i < (int)words.size(); i++) {
        trieInsert(words[i]);
    }

    // Build Euler tour from root (node 1)
    timer = 0;
    dfs(1);
    bitSize = timer;

    // Set initial frequencies
    // (word, frequency)
    vector<pair<string,long long>> freqs = {
        {"apple", 3}, {"app", 2}, {"apt", 5}, {"bat", 1}, {"ball", 4}, {"be", 6}
    };
    for (int i = 0; i < (int)freqs.size(); i++) {
        updateWord(freqs[i].first, freqs[i].second);
    }

    cout << "Initial frequencies: apple=3, app=2, apt=5, bat=1, ball=4, be=6\n\n";

    cout << "Query prefix \"ap\"  : " << queryPrefix("ap")  << "\n"; // 3+2+5 = 10
    cout << "Query prefix \"app\" : " << queryPrefix("app") << "\n"; // 2+3 = 5
    cout << "Query prefix \"ba\"  : " << queryPrefix("ba")  << "\n"; // 1+4 = 5
    cout << "Query prefix \"b\"   : " << queryPrefix("b")   << "\n"; // 1+4+6 = 11

    cout << "\nUpdate 'app' += 4 (new freq = 6)\n";
    updateWord("app", 4);

    cout << "Query prefix \"app\" : " << queryPrefix("app") << "\n"; // 6+3 = 9
    cout << "Query prefix \"ap\"  : " << queryPrefix("ap")  << "\n"; // 3+6+5 = 14

    return 0;
}
