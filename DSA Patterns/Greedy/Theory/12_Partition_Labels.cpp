/*
 * Partition Labels
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> partitionLabels(string s) {
    // Last occurrence of each character
    int lastOccur[26];
    for (int i = 0; i < (int)s.size(); i++)
        lastOccur[s[i] - 'a'] = i;

    vector<int> result;
    int start = 0, end = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        end = max(end, lastOccur[s[i] - 'a']);  // extend partition to include all occurrences

        if (i == end) {
            result.push_back(end - start + 1);
            start = i + 1;
        }
    }

    return result;
}
// s = "ababcbacadefegdehijhklij"
// → [9, 7, 8]  (partitions: "ababcbaca", "defegde", "hijhklij")

int main() {
    assert((partitionLabels("ababcbacadefegdehijhklij") == vector<int>{9, 7, 8}));
    cout << "Partition Labels: all checks passed\n";
    return 0;
}
