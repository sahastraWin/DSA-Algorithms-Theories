#include <bits/stdc++.h>
using namespace std;

vector<int> sosDP(vector<int>& a, int n) {
    vector<int> f = a; // f[mask] starts as a[mask]

    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & (1 << bit)) {
                f[mask] += f[mask ^ (1 << bit)];
            }
        }
    }
    return f;
}

int main() {
    int n = 3;
    vector<int> a = {1, 2, 3, 4, 5, 6, 7, 8};
    vector<int> f = sosDP(a, n);
    for (int value : f) cout << value << " ";
    cout << "\n"; // 1 3 4 10 6 14 17 36
    return 0;
}

/*
🧠 INTUITION:
Process one bit at a time. After handling bit b, f[mask] covers all submasks
that differ from mask only in bits 0..b. Each bit pass folds in the "bit
cleared" half, so after all bits every submask has been counted exactly once.

⏱️ TC / SC:
Time O(n * 2^n)  (vs O(3^n) naive submask enumeration), Space O(2^n)
*/
