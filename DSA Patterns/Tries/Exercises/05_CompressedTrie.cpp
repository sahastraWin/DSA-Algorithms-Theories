/*
 * QUESTION:
 * Implement a Compressed Trie (also called Patricia Trie or Radix Tree).
 * In a compressed trie, nodes with only a single child are merged with their
 * parent, reducing memory usage. Each edge stores a string (or substring)
 * rather than a single character.
 *
 * Support:
 *   - insert(word)
 *   - search(word)       -> exact match
 *   - startsWith(prefix) -> prefix match
 *
 * Example:
 *   Insert: "apple", "app", "apt", "application"
 *
 *   Standard trie: a -> p -> p -> l -> e
 *                              \-> i -> c -> a -> t -> i -> o -> n
 *                          \-> t
 *
 *   Compressed trie:
 *     root -> "app" -> "le"     (word end: app, apple)
 *                   -> "lication" (word end: application)
 *          -> "apt"              (word end: apt)
 *
 * TIME COMPLEXITY:
 *   Insert / Search / StartsWith : O(L)  where L = length of word
 *
 * SPACE COMPLEXITY:
 *   O(N)  where N = number of distinct words (much lower than standard trie
 *   when strings share long common prefixes)
 *
 * INTUITION (How to think about this):
 *   - A standard trie wastes nodes when a path has only one direction to go
 *     (no branching). Compressing means we store the whole repeated segment
 *     as a single edge label (a string).
 *   - During INSERT: walk existing edge labels. If a new word diverges
 *     at some character k within an existing edge, SPLIT that edge into two
 *     parts at position k, creating a new branch node.
 *   - During SEARCH: at each node, consume as many characters of the key
 *     as the edge label says. If the label doesn't match the key, return false.
 *   - Key insight: number of nodes <= 2 * number_of_words - 1 (unlike standard
 *     trie where nodes can equal total characters).
 */

#include <bits/stdc++.h>
using namespace std;

struct CompressedTrieNode
{
    // edge_label = the string on the edge from parent to this node
    string edge_label;
    bool isEnd;
    map<char, CompressedTrieNode *> children; // keyed by first char of edge label

    CompressedTrieNode(const string &label = "", bool end = false)
        : edge_label(label), isEnd(end) {}
};

class CompressedTrie
{
public:
    CompressedTrieNode *root;

    CompressedTrie()
    {
        root = new CompressedTrieNode("", false);
    }

    void insert(const string &word)
    {
        insertHelper(root, word, 0);
    }

    void insertHelper(CompressedTrieNode *node, const string &word, int pos)
    {
        if (pos == (int)word.size())
        {
            node->isEnd = true;
            return;
        }

        char c = word[pos];

        if (node->children.find(c) == node->children.end())
        {
            // No child starting with c; create a new leaf
            CompressedTrieNode *leaf = new CompressedTrieNode(word.substr(pos), true);
            node->children[c] = leaf;
            return;
        }

        CompressedTrieNode *child = node->children[c];
        const string &label = child->edge_label;

        // Find longest common prefix between label and word[pos..]
        int i = 0;
        while (i < (int)label.size() && pos + i < (int)word.size() && label[i] == word[pos + i])
        {
            i++;
        }

        if (i == (int)label.size())
        {
            // Entire label matched; go deeper
            insertHelper(child, word, pos + i);
        }
        else
        {
            // Split the edge at position i
            // New internal node with common prefix label[0..i-1]
            CompressedTrieNode *splitNode = new CompressedTrieNode(label.substr(0, i), false);

            // Old child gets remaining label
            child->edge_label = label.substr(i);
            splitNode->children[label[i]] = child;

            // New leaf for the diverging suffix of the new word
            int remainingPos = pos + i;
            if (remainingPos == (int)word.size())
            {
                splitNode->isEnd = true;
            }
            else
            {
                CompressedTrieNode *newLeaf =
                    new CompressedTrieNode(word.substr(remainingPos), true);
                splitNode->children[word[remainingPos]] = newLeaf;
            }

            node->children[c] = splitNode;
        }
    }

    bool search(const string &word)
    {
        return searchHelper(root, word, 0, true);
    }

    bool startsWith(const string &prefix)
    {
        return searchHelper(root, prefix, 0, false);
    }

    bool searchHelper(CompressedTrieNode *node, const string &key,
                      int pos, bool exactMatch)
    {
        if (pos == (int)key.size())
        {
            return exactMatch ? node->isEnd : true;
        }

        char c = key[pos];
        if (node->children.find(c) == node->children.end())
            return false;

        CompressedTrieNode *child = node->children[c];
        const string &label = child->edge_label;

        int i = 0;
        while (i < (int)label.size() && pos + i < (int)key.size() && label[i] == key[pos + i])
        {
            i++;
        }

        // If we consumed entire key within the label
        if (pos + i == (int)key.size())
        {
            return exactMatch ? (i == (int)label.size() && child->isEnd) : true;
        }

        // If we consumed entire label but not entire key
        if (i == (int)label.size())
        {
            return searchHelper(child, key, pos + i, exactMatch);
        }

        // Mismatch before consuming either fully
        return false;
    }

    void printTrie(CompressedTrieNode *node, const string &indent)
    {
        cout << indent << "[\"" << node->edge_label << "\"]"
             << (node->isEnd ? " *" : "") << "\n";
        for (auto &p : node->children)
        {
            printTrie(p.second, indent + "  ");
        }
    }
};

int main()
{
    CompressedTrie ct;

    ct.insert("apple");
    ct.insert("app");
    ct.insert("apt");
    ct.insert("application");
    ct.insert("bat");
    ct.insert("ball");

    cout << "Compressed Trie Structure:\n";
    ct.printTrie(ct.root, "");

    cout << "\nsearch(\"apple\")       : " << (ct.search("apple") ? "true" : "false") << "\n";
    cout << "search(\"app\")         : " << (ct.search("app") ? "true" : "false") << "\n";
    cout << "search(\"ap\")          : " << (ct.search("ap") ? "true" : "false") << "\n";
    cout << "search(\"application\") : " << (ct.search("application") ? "true" : "false") << "\n";
    cout << "startsWith(\"app\")     : " << (ct.startsWith("app") ? "true" : "false") << "\n";
    cout << "startsWith(\"ba\")      : " << (ct.startsWith("ba") ? "true" : "false") << "\n";
    cout << "startsWith(\"xyz\")     : " << (ct.startsWith("xyz") ? "true" : "false") << "\n";

    return 0;
}
