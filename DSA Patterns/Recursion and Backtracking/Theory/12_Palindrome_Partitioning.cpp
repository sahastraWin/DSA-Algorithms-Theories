/*
 * Palindrome Partitioning
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isPalin(string& s, int lo, int hi) {
    while (lo < hi)
        if (s[lo++] != s[hi--]) return false;
    return true;
}

void backtrack(string& s, int start,
               vector<string>& current, vector<vector<string>>& result) {
    if (start == (int)s.size()) {
        result.push_back(current);   // all characters partitioned
        return;
    }

    for (int end = start; end < (int)s.size(); end++) {
        if (isPalin(s, start, end)) {            // PRUNE: only try palindromes
            current.push_back(s.substr(start, end - start + 1));  // MAKE
            backtrack(s, end + 1, current, result);
// RECURSE
            current.pop_back();
// UNDO
        }
    }
}

vector<vector<string>> partition(string s) {
    vector<vector<string>> result;
    vector<string> current;
    backtrack(s, 0, current, result);
    return result;
}
// s="aab" → [["a","a","b"],["aa","b"]]

int main() {
    assert(partition("aab").size() == 2);
    cout << "Palindrome Partitioning: all checks passed\n";
    return 0;
}
