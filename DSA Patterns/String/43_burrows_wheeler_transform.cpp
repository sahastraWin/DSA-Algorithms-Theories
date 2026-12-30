/*
 * QUESTION:
 * Burrows-Wheeler Transform (BWT)
 * A reversible string permutation that groups similar characters together,
 * enabling better compression (used in bzip2).
 * Input: String s
 * Output: BWT of s, and the inverse (recovering original string)
 *
 * INTUITION:
 * BWT Forward Transform:
 * 1. Append a sentinel '$' (lexicographically smallest) to s.
 * 2. Generate all n+1 rotations of s+"$".
 * 3. Sort the rotations lexicographically.
 * 4. BWT = last column of the sorted rotation matrix.
 * 5. Also record the row index 'I' where the original string appears.
 *
 * Why does BWT group similar chars? Adjacent characters in rotations are
 * characters that frequently precede the same context → naturally grouped.
 * This makes run-length encoding very effective after BWT.
 *
 * BWT Inverse:
 * Given BWT string L and index I:
 * 1. F = sorted(L) — the first column.
 * 2. Build LF-mapping: LF[i] = rank of L[i] among all L[j] == L[i] with j <= i,
 *    plus first occurrence of L[i] in F.
 * 3. Follow LF-mapping starting from I, tracing back through F:
 *    output F[I], then I = LF[I], repeat n times.
 * 4. Reverse the output (or start from end and trace forward).
 *
 * TC: O(n log n) for sorting rotations; O(n) for inverse
 * SC: O(n^2) for rotation matrix (O(n) with suffix array approach)
 */

#include <bits/stdc++.h>
using namespace std;

pair<string,int> bwtForward(const string &s) {
    string t = s + "$";
    int n = t.size();
    vector<int> sa(n);
    for (int i = 0; i < n; i++) sa[i] = i;
    sort(sa.begin(), sa.end(), [&](int a, int b){
        return t.substr(a) + t.substr(0,a) < t.substr(b) + t.substr(0,b);
    });
    string bwt = "";
    int idx = 0;
    for (int i = 0; i < n; i++) {
        bwt += t[(sa[i] - 1 + n) % n];
        if (sa[i] == 0) idx = i;
    }
    return {bwt, idx};
}

string bwtInverse(const string &bwt, int idx) {
    int n = bwt.size();
    // count occurrences
    int cnt[256] = {};
    for (int i = 0; i < n; i++) cnt[(unsigned char)bwt[i]]++;
    // first occurrence of each char in sorted (F column)
    int first[256] = {};
    int acc = 0;
    for (int i = 0; i < 256; i++) { first[i] = acc; acc += cnt[i]; }
    // LF mapping
    vector<int> lf(n);
    int occ[256] = {};
    for (int i = 0; i < n; i++) {
        lf[i] = first[(unsigned char)bwt[i]] + occ[(unsigned char)bwt[i]];
        occ[(unsigned char)bwt[i]]++;
    }
    // reconstruct
    string result(n, ' ');
    int cur = idx;
    for (int i = n-1; i >= 0; i--) {
        result[i] = bwt[cur];
        cur = lf[cur];
    }
    return result.substr(1); // remove '$'
}

int main() {
    string s = "banana";
    auto [bwt, idx] = bwtForward(s);
    cout << "BWT: " << bwt << "  idx=" << idx << "\n"; // "annb$aa" idx=3 (approx)
    cout << "Inverse: " << bwtInverse(bwt, idx) << "\n"; // "banana"
    return 0;
}
