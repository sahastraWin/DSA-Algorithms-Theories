/*
 * Huffman Encoding - Greedy Tree Building
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int huffmanCoding(vector<pair<char,int>>& chars) {
    // min-heap: {frequency, node_id}
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> minPQ;

    for (auto& [c, freq] : chars)
        minPQ.push({freq, c});

    int totalCost = 0;

    while (minPQ.size() > 1) {
        auto [f1, n1] = minPQ.top(); minPQ.pop();
        auto [f2, n2] = minPQ.top(); minPQ.pop();

        int merged = f1 + f2;
        totalCost += merged;        // cost = sum of all internal node values
        minPQ.push({merged, n1});   // push merged node
    }

    return totalCost;
    // The Huffman-encoded total bits = sum of all internal node frequencies
}
// Time: O(n log n)
// Space: O(n)

int main() {
    vector<pair<char,int>> c = {{'a', 45}, {'b', 13}, {'c', 12}, {'d', 16}, {'e', 9}, {'f', 5}};
    assert(huffmanCoding(c) == 224);
    cout << "Huffman Encoding: all checks passed\n";
    return 0;
}
