/*
 * Problem: String s consists of lowercase letters.
 * Partition s into as many parts as possible so that
 * each letter appears in at most one part.
 * Return the sizes of each part.
 *
 * Input:
 * s = "ababcbacadefegdehijhklij"
 *
 * Output: [9, 7, 8]
 * Parts: "ababcbaca" | "defegde" | "hijhklij"
 * Each letter appears in only one part ✓
 *
 * Intuition:
 * - GREEDY KEY INSIGHT:
 *   For each character, find its LAST occurrence in s
 *   Once we commit to a partition starting at position i,
 *   we must include all characters up to the last occurrence
 *   of every character we've seen so far
 * - Use last[c] = last index where character c appears
 * - Maintain 'end' = farthest last occurrence seen so far
 * - When current index i == end → we can cut here (complete partition)
 * - This is greedy: always extend the current partition only as needed
 *
 * WHY IT'S CORRECT:
 * - Every character in current partition must stay together
 *   (can't appear in another partition)
 * - 'end' tracks the minimum right boundary we must include
 * - When i == end, all chars seen so far have their last occurrence ≤ end
 *   → safe to cut here
 *
 * TC: O(N)
 * SC: O(1) (last array has fixed size 26)
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> partitionLabels(string& s) {
    int n = s.size();

    // Precompute last occurrence of each character
    int last[26] = {};
    for (int i = 0; i < n; i++)
        last[s[i] - 'a'] = i;

    vector<int> result;
    int start = 0, end = 0;

    for (int i = 0; i < n; i++) {
        // Extend current partition to include last occurrence of s[i]
        end = max(end, last[s[i] - 'a']);

        if (i == end) {
            // Current partition is complete
            result.push_back(end - start + 1);
            start = end + 1;
        }
    }
    return result;
}

int main() {
    string s; cin >> s;
    auto parts = partitionLabels(s);
    for (int x : parts) cout << x << " ";
    cout << "\n";

    /*
     * TC: O(N)
     * SC: O(1)
     */
}
