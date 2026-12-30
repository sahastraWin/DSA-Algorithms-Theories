/*
 * Finding Kth Element in Fenwick Tree - O(log n)
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Find smallest index where prefix sum >= k (0-based result)
int kthElement(vector<int>& bit, int n, int k) {
    int pos = 0;
    int logn = __lg(n);  // floor(log2(n))

    for (int pw = logn; pw >= 0; pw--) {
        int next = pos + (1 << pw);
        if (next <= n && bit[next] < k) {
            pos = next;
            k -= bit[next];
        }
    }
    return pos;  // 0-based index
}

int main() {
    int n = 8;
    vector<int> bit(n + 1, 0);
    auto add = [&](int v) { for (int i = v; i <= n; i += i & -i) bit[i]++; };
    for (int v : {2, 5, 5, 7}) add(v);         // values are 1-indexed positions
    assert(kthElement(bit, n, 1) + 1 == 2);         // the function returns a 0-based index
    assert(kthElement(bit, n, 3) + 1 == 5);
    assert(kthElement(bit, n, 4) + 1 == 7);
    cout << "Finding Kth Element in Fenwick Tree: all checks passed\n";
    return 0;
}
