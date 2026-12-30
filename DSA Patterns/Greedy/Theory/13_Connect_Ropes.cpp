/*
 * Minimum Cost to Connect Ropes
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// This is exactly Huffman Coding!
int connectRopes(vector<int>& ropes) {
    priority_queue<int, vector<int>, greater<int>> minPQ(
        ropes.begin(), ropes.end()
    );

    int totalCost = 0;

    while (minPQ.size() > 1) {
        int first = minPQ.top(); minPQ.pop();
        int second = minPQ.top(); minPQ.pop();
        int cost = first + second;
        totalCost += cost;
        minPQ.push(cost);
    }

    return totalCost;
}
// ropes = [4, 3, 2, 6] → 29
// Step 1: connect 2+3=5. cost=5. ropes=[4,5,6]
// Step 2: connect 4+5=9. cost=9. ropes=[6,9]
// Step 3: connect 6+9=15. cost=15.
// Total = 5 + 9 + 15 = 29 ✅

int main() {
    vector<int> r = {4, 3, 2, 6};
    assert(connectRopes(r) == 29);
    cout << "Minimum Cost to Connect Ropes: all checks passed\n";
    return 0;
}
