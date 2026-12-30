#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 19. HUFFMAN TREE
// ============================================================================
/*
INTUITION:
  (Covered in Greedy patterns — included here for completeness in Trees.)

  Huffman coding builds an OPTIMAL PREFIX-FREE binary tree for data compression.
  More frequent characters get SHORTER codes (closer to root).
  Less frequent characters get LONGER codes (deeper in tree).

  GREEDY CHOICE: always MERGE the TWO LEAST FREQUENT nodes.

  PROOF OF OPTIMALITY: if two symbols have the lowest frequencies,
  they should be siblings at the deepest level. Any other arrangement
  can only increase the total encoded length.

  The resulting tree gives the minimum expected code length, achieving
  Shannon's entropy bound for prefix-free codes.

  Think: build a tree bottom-up. The two rarest symbols merge first,
  forming a new "combined" symbol. This combined symbol competes with
  others for the next merge. Frequent symbols bubble up (short codes).
*/
struct HuffmanNode {
    char ch; int freq;
    HuffmanNode *left, *right;
    HuffmanNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct HuffCmp {
    bool operator()(HuffmanNode* a, HuffmanNode* b) { return a->freq > b->freq; }
};

map<char,string> buildHuffman(vector<pair<char,int>>& freqs) {
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, HuffCmp> pq;
    for (auto& [c, f] : freqs) pq.push(new HuffmanNode(c, f));

    while (pq.size() > 1) {
        HuffmanNode* l = pq.top(); pq.pop();
        HuffmanNode* r = pq.top(); pq.pop();
        HuffmanNode* p = new HuffmanNode(0, l->freq + r->freq);
        p->left = l; p->right = r;
        pq.push(p);
    }

    map<char,string> codes;
    function<void(HuffmanNode*, string)> assign = [&](HuffmanNode* node, string code) {
        if (!node) return;
        if (!node->left && !node->right) { codes[node->ch] = code.empty() ? "0" : code; return; }
        assign(node->left,  code + "0");
        assign(node->right, code + "1");
    };
    assign(pq.top(), "");
    return codes;
}
/*
  TC: O(n log n) — n heap operations
  SC: O(n) — tree nodes + heap
*/

int main() {
    cout << "===== 19. HUFFMAN TREE =====\n";
    vector<pair<char,int>> hfreqs={{'a',5},{'b',9},{'c',12},{'d',13},{'e',16},{'f',45}};
    auto hcodes = buildHuffman(hfreqs);
    cout << "Huffman codes:\n";
    for(auto&[c,code]:hcodes){ cout<<"  '"<<c<<"': "<<code<<"\n"; }
    int totalBits=0;
    for(auto&[c,f]:hfreqs) totalBits+=f*hcodes[c].size();
    cout << "Total encoded bits: " << totalBits << "\n"; // 224
    return 0;
}
