/*
 * The Two Core Operations
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// arr is 0-indexed externally, BIT is 1-indexed internally
void update(vector<int>& bit, int n, int i, int delta) {
    i++;  // shift to 1-based
    while (i <= n) {
        bit[i] += delta;
        i += i & (-i);  // move to next responsible cell
    }
}

int query(vector<int>& bit, int i) {
    i++;  // shift to 1-based
    int sum = 0;
    while (i > 0) {
        sum += bit[i];
        i -= i & (-i);  // move to parent
    }
    return sum;
}

int rangeQuery(vector<int>& bit, int l, int r) {
    int result = query(bit, r);
    if (l > 0) result -= query(bit, l - 1);
    return result;
}

int main() {
    vector<int> a = {3, 2, 5, 1}, bit(5, 0);
    for (int i = 0; i < 4; i++) update(bit, 4, i, a[i]);
    assert(query(bit, 3) == 11);
    assert(rangeQuery(bit, 1, 2) == 7);
    assert(rangeQuery(bit, 0, 1) == 5);
    cout << "The Two Core Operations: all checks passed\n";
    return 0;
}
