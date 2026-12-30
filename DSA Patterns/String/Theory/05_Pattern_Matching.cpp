/*
 * Pattern Matching - Naive to KMP
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Find all occurrences of pattern p in text s
vector<int> naiveSearch(string s, string p) {
    vector<int> result;
    int n = s.size(), m = p.size();

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && s[i + j] == p[j])
            j++;
        if (j == m)
            result.push_back(i);
    }

    return result;
}

vector<int> buildLPS(string p) {
    int m = p.size();
    vector<int> lps(m, 0);
    int len = 0;  // length of previous longest prefix-suffix
    int i = 1;

    while (i < m) {
        if (p[i] == p[len]) {
            lps[i] = len + 1;
            len++;
            i++;
        } else {
            if (len != 0) {
                // Fall back — don't increment i
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}

vector<int> kmpSearch(string s, string p) {
    vector<int> result;
    int n = s.size(), m = p.size();
    vector<int> lps = buildLPS(p);

    int i = 0;  // index for s
    int j = 0;  // index for p

    while (i < n) {
        if (s[i] == p[j]) {
            i++; j++;
        }

        if (j == m) {
            result.push_back(i - j);  // match found at index i-j
            j = lps[j - 1];           // use LPS to continue search
        } else if (i < n && s[i] != p[j]) {
            if (j != 0)
                j = lps[j - 1];  // fall back using LPS
            else
                i++;              // no fallback, advance in text
        }
    }

    return result;
}

vector<int> zFunction(string s) {
    int n = s.size();
    vector<int> z(n, 0);
    z[0] = n;  // by convention
    int l = 0, r = 0;

    for (int i = 1; i < n; i++) {
        if (i < r)
            z[i] = min(r - i, z[i - l]);

        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;

        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    return z;
}

// Pattern matching using Z-function
vector<int> zSearch(string text, string pattern) {
    string combined = pattern + "$" + text;  // $ is separator not in alphabet
    vector<int> z = zFunction(combined);
    vector<int> result;
    int m = pattern.size();

    for (int i = m + 1; i < (int)combined.size(); i++)
        if (z[i] == m)
            result.push_back(i - m - 1);  // match at index in original text

    return result;
}

int main() {
    vector<int> want = {0, 1, 2};
    assert(naiveSearch("aaaa", "aa") == want && kmpSearch("aaaa", "aa") == want && zSearch("aaaa", "aa") == want);
    assert((buildLPS("aabaaab") == vector<int>{0, 1, 0, 1, 2, 2, 3}));
    cout << "Pattern Matching: all checks passed\n";
    return 0;
}
