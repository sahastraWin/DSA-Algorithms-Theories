/*
=============================================================================
        GREEDY PATTERN 3: HUFFMAN CODING
=============================================================================
INTUITION:
  Build an optimal prefix-free encoding that minimizes total encoded length.
  More frequent characters -> shorter codes. Rare characters -> longer codes.

  GREEDY CHOICE: always merge the two LEAST FREQUENT nodes.

  ALGORITHM (using min-heap):
    1. Create a leaf node for each character with its frequency.
    2. Push all into a min-heap (by frequency).
    3. While heap size > 1:
         Pop two nodes with smallest frequencies (left, right).
         Create internal node with freq = left.freq + right.freq.
         Push internal node back.
    4. The remaining node is the root of the Huffman tree.

  ASSIGN CODES: traverse tree — going left adds '0', going right adds '1'.

  TC: O(n log n) — n heap operations, each O(log n)
  SC: O(n) — tree nodes + heap
*/

#include <bits/stdc++.h>
using namespace std;

struct HuffNode
{
    char ch;
    int freq;
    HuffNode *left, *right;
    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    HuffNode(int f, HuffNode *l, HuffNode *r) : ch(0), freq(f), left(l), right(r) {}
};

struct HuffCmp
{
    bool operator()(HuffNode *a, HuffNode *b) { return a->freq > b->freq; }
};

HuffNode *buildHuffman(vector<pair<char, int>> &charFreqs)
{
    priority_queue<HuffNode *, vector<HuffNode *>, HuffCmp> pq;
    for (auto &[c, f] : charFreqs)
        pq.push(new HuffNode(c, f));

    while (pq.size() > 1)
    {
        HuffNode *left = pq.top();
        pq.pop();
        HuffNode *right = pq.top();
        pq.pop();
        pq.push(new HuffNode(left->freq + right->freq, left, right));
    }
    return pq.top();
}

void assignCodes(HuffNode *root, string code, map<char, string> &codes)
{
    if (!root)
        return;
    if (!root->left && !root->right)
    {
        codes[root->ch] = code.empty() ? "0" : code;
        return;
    }
    assignCodes(root->left, code + "0", codes);
    assignCodes(root->right, code + "1", codes);
}

map<char, string> huffmanCodes(vector<pair<char, int>> &charFreqs)
{
    HuffNode *root = buildHuffman(charFreqs);
    map<char, string> codes;
    assignCodes(root, "", codes);
    return codes;
}

int huffmanEncodedLength(vector<pair<char, int>> &charFreqs)
{
    auto codes = huffmanCodes(charFreqs);
    int total = 0;
    for (auto &[c, f] : charFreqs)
        total += f * codes[c].size();
    return total;
}

int main()
{
    vector<pair<char, int>> freqs = {{'a', 5}, {'b', 9}, {'c', 12}, {'d', 13}, {'e', 16}, {'f', 45}};
    auto codes = huffmanCodes(freqs);

    cout << "Huffman codes:\n";
    for (auto &[c, code] : codes)
        cout << "  '" << c << "': " << code << "\n";

    cout << "Encoded length: " << huffmanEncodedLength(freqs) << " bits\n"; // Expected: 224

    return 0;
}
