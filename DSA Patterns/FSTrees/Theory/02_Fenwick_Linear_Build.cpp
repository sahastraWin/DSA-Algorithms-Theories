/*
 * Building a Fenwick Tree - O(n) Construction
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> build(vector<int>& arr) {
    int n = arr.size();
    vector<int> bit(n + 1, 0);

    // Copy arr into bit (1-indexed)
    for (int i = 0; i < n; i++)
        bit[i + 1] = arr[i];

    // Propagate sums upward
    for (int i = 1; i <= n; i++) {
        int j = i + (i & (-i));  // parent in BIT
        if (j <= n)
            bit[j] += bit[i];
    }
    return bit;
}

int main() {
    vector<int> a = {3, 2, 5, 1};
    assert((build(a) == vector<int>{0, 3, 5, 5, 11}));
    cout << "Building a Fenwick Tree: all checks passed\n";
    return 0;
}
