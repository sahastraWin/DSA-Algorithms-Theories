/*
=============================================================================
  HUFFMAN CODING — Optimal Prefix-Free Code via Greedy + Heap
=============================================================================
  Category      : Graph / Greedy
  Function      : Build an optimal prefix-free encoding tree greedily.
  Algorithm Type: Greedy

  INTUITION:
  Assign shorter bit codes to more frequent characters.
  GREEDY STRATEGY: always merge the two LEAST FREQUENT trees first.

  ALGORITHM:
    1. Create a leaf node for each character with its frequency.
    2. Push all leaves into a MIN-HEAP.
    3. While heap has > 1 node:
         a. Extract two minimum-frequency nodes (left, right).
         b. Create a new internal node with freq = left.freq + right.freq.
         c. Push new node back to heap.
    4. Remaining node is the root of the Huffman tree.
    5. Traverse tree to assign codes (left=0, right=1).

  WHY OPTIMAL?
    Exchange argument: any swap of non-optimal assignment increases total
    encoded length. Huffman is provably optimal for fixed-length statistics.

  PROPERTIES:
    - Prefix-free: no code is a prefix of another
    - Optimal: minimizes expected encoded length E[len] = sum(freq * code_len)
    - Characters with higher frequency get shorter codes

  TC: O(n log n) for n distinct characters
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct HuffNode {
    char   ch;     // '\0' for internal nodes
    int    freq;
    HuffNode *left, *right;
    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    HuffNode(int f, HuffNode* l, HuffNode* r) : ch('\0'), freq(f), left(l), right(r) {}
    bool isLeaf() { return !left && !right; }
};

struct Cmp {
    bool operator()(HuffNode* a, HuffNode* b) { return a->freq > b->freq; }
};

// Build Huffman tree from frequency map
HuffNode* buildHuffmanTree(map<char,int>& freq) {
    priority_queue<HuffNode*, vector<HuffNode*>, Cmp> minHeap;
    for (auto& [ch, f] : freq)
        minHeap.push(new HuffNode(ch, f));

    while (minHeap.size() > 1) {
        HuffNode* left  = minHeap.top(); minHeap.pop();
        HuffNode* right = minHeap.top(); minHeap.pop();
        minHeap.push(new HuffNode(left->freq + right->freq, left, right));
    }
    return minHeap.top();
}

// Generate codes by DFS traversal
void generateCodes(HuffNode* node, string code, map<char,string>& codes) {
    if (!node) return;
    if (node->isLeaf()) { codes[node->ch] = code.empty() ? "0" : code; return; }
    generateCodes(node->left,  code + "0", codes);
    generateCodes(node->right, code + "1", codes);
}

// Encode a string
string encode(const string& text, map<char,string>& codes) {
    string result;
    for (char c : text) result += codes[c];
    return result;
}

// Decode a bit string using Huffman tree
string decode(const string& bits, HuffNode* root) {
    string result;
    HuffNode* cur = root;
    for (char bit : bits) {
        cur = (bit == '0') ? cur->left : cur->right;
        if (cur->isLeaf()) { result += cur->ch; cur = root; }
    }
    return result;
}

// Calculate total encoded length
double avgBitsPerChar(map<char,int>& freq, map<char,string>& codes) {
    int total = 0, totalFreq = 0;
    for (auto& [ch, f] : freq) { total += f * codes[ch].size(); totalFreq += f; }
    return (double)total / totalFreq;
}

// Print tree structure
void printTree(HuffNode* node, string prefix = "", bool isLeft = true) {
    if (!node) return;
    cout << prefix;
    cout << (isLeft ? "├── " : "└── ");
    if (node->isLeaf()) cout << "'" << node->ch << "'(" << node->freq << ")\n";
    else                cout << "[" << node->freq << "]\n";
    string child = prefix + (isLeft ? "│   " : "    ");
    printTree(node->left,  child, true);
    printTree(node->right, child, false);
}

// Free tree memory
void freeTree(HuffNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

int main() {
    cout << "===== Huffman Coding =====\n";
    string text = "abracadabra";
    cout << "Text: \"" << text << "\"\n";

    // Count frequencies
    map<char,int> freq;
    for (char c : text) freq[c]++;
    cout << "Frequencies: ";
    for (auto& [c,f] : freq) cout << c << ":" << f << " ";
    cout << "\n";

    HuffNode* root = buildHuffmanTree(freq);

    cout << "\nHuffman Tree:\n";
    printTree(root);

    map<char,string> codes;
    generateCodes(root, "", codes);

    cout << "\nCodes:\n";
    int total = 0;
    for (auto& [c, code] : codes) {
        cout << "  '" << c << "' (freq=" << freq[c] << "): " << code
             << " (" << code.size() << " bits)\n";
        total += freq[c] * code.size();
    }

    cout << "\n===== Encoding =====\n";
    string encoded = encode(text, codes);
    cout << "Encoded: " << encoded << "\n";
    cout << "Original: " << text.size() * 8 << " bits (8 bits/char)\n";
    cout << "Encoded:  " << encoded.size() << " bits\n";
    cout << "Compression ratio: " << fixed << setprecision(2)
         << (1.0 - (double)encoded.size() / (text.size() * 8)) * 100 << "%\n";
    cout << "Avg bits/char: " << avgBitsPerChar(freq, codes) << "\n";

    cout << "\n===== Decoding =====\n";
    string decoded = decode(encoded, root);
    cout << "Decoded: \"" << decoded << "\"\n";
    cout << "Match: " << (decoded == text ? "YES ✓" : "NO ✗") << "\n";

    freeTree(root);

    cout << "\n===== Another Example: 'AAAAABBBCCDE' =====\n";
    string text2 = "AAAAABBBCCDE";
    map<char,int> freq2;
    for (char c : text2) freq2[c]++;
    HuffNode* root2 = buildHuffmanTree(freq2);
    map<char,string> codes2;
    generateCodes(root2, "", codes2);
    cout << "Codes:\n";
    for (auto& [c,code] : codes2)
        cout << "  '" << c << "' freq=" << freq2[c] << " code=" << code << "\n";
    string enc2 = encode(text2, codes2);
    cout << "Encoded length: " << enc2.size() << " bits vs "
         << text2.size()*8 << " (fixed 8-bit)\n";
    cout << "Compression: " << fixed << setprecision(1)
         << (1.0 - (double)enc2.size()/(text2.size()*8))*100 << "% saved\n";
    freeTree(root2);

    return 0;
}
