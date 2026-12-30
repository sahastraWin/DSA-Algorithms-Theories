/*
 * QUESTION:
 * Given a list of words and a list of prefix queries, for each query determine
 * how many words in the dictionary start with that prefix.
 *
 * Input:
 *   words[]   = {"apple", "app", "apt", "application", "bat", "ball"}
 *   queries[] = {"ap", "app", "ba", "xyz"}
 *
 * Output (count of words starting with each prefix):
 *   "ap"  -> 3  (apple, app, apt... wait: apple, app, apt, application = 4)
 *   "app" -> 3  (apple, app, application)
 *   "ba"  -> 2  (bat, ball)
 *   "xyz" -> 0
 *
 * TIME COMPLEXITY:
 *   Building Trie : O(N * L)  where N = number of words, L = avg word length
 *   Each Query    : O(P)      where P = prefix length
 *
 * SPACE COMPLEXITY:
 *   O(N * L * 26)  for storing the trie nodes
 *
 * INTUITION (How to think about this):
 *   - Insert every word into the Trie, but at each node also store a COUNT
 *     of how many words pass through that node (i.e., increment count
 *     at every node visited during insertion).
 *   - For a prefix query, simply walk the trie following the prefix characters.
 *     If you reach the end of the prefix successfully, the COUNT stored at
 *     that node is exactly how many words start with this prefix.
 *   - This gives O(P) per query instead of O(N*L) brute force.
 *   - Think of the count at each node as a "popularity score" for that prefix.
 */

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* children[26];
    int count; // number of words passing through this node

    TrieNode() {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
        count = 0;
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* node = root;
        for (int i = 0; i < (int)word.size(); i++) {
            int idx = word[i] - 'a';
            if (node->children[idx] == nullptr) {
                node->children[idx] = new TrieNode();
            }
            node = node->children[idx];
            node->count++; // increment count at every node on the path
        }
    }

    // Returns number of words starting with given prefix
    int countWordsWithPrefix(const string& prefix) {
        TrieNode* node = root;
        for (int i = 0; i < (int)prefix.size(); i++) {
            int idx = prefix[i] - 'a';
            if (node->children[idx] == nullptr) return 0;
            node = node->children[idx];
        }
        return node->count;
    }
};

int main() {
    vector<string> words = {"apple", "app", "apt", "application", "bat", "ball"};
    vector<string> queries = {"ap", "app", "ba", "xyz", "a"};

    Trie trie;
    for (int i = 0; i < (int)words.size(); i++) {
        trie.insert(words[i]);
    }

    for (int i = 0; i < (int)queries.size(); i++) {
        cout << "Words starting with \"" << queries[i] << "\": "
             << trie.countWordsWithPrefix(queries[i]) << "\n";
    }

    return 0;
}
