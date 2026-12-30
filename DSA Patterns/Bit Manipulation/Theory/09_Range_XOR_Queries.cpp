/*
 * XOR Prefix - Range XOR Queries
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// XOR of arr[l..r] = prefix[r] ^ prefix[l-1]
// Because prefix[r]   = arr[0] ^ arr[1] ^ ... ^ arr[r]
//       prefix[l-1]   = arr[0] ^ arr[1] ^ ... ^ arr[l-1]
// XOR of these cancels everything before l, leaving arr[l..r]

vector<int> buildXORPrefix(vector<int>& arr) {
    int n = arr.size();
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] ^ arr[i];
    return prefix;
}

int rangeXOR(vector<int>& prefix, int l, int r) {
    return prefix[r + 1] ^ prefix[l];
}

int main() {
    vector<int> a = {1, 3, 4, 8};
    vector<int> p = buildXORPrefix(a);
    assert(rangeXOR(p, 1, 2) == (3 ^ 4));
    assert(rangeXOR(p, 0, 3) == (1 ^ 3 ^ 4 ^ 8));
    cout << "XOR Prefix: all checks passed\n";
    return 0;
}
