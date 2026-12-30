/*
 * QUESTION:
 * Minimum Window Substring
 * Find the smallest window in string t that contains all characters of
 * pattern p (including duplicates).
 * Input: Text t, Pattern p
 * Output: The minimum window substring (or "" if none exists)
 *
 * INTUITION:
 * Sliding Window with two pointers i (left) and j (right).
 *
 * Expand j rightward to include characters until the window contains all of p.
 * Once valid (all chars covered), try to shrink i leftward to minimize window.
 * When shrinking causes window to become invalid, expand j again.
 * Track the minimum valid window seen.
 *
 * Key bookkeeping:
 * - need[c] = frequency of c in p (required)
 * - have[c] = frequency of c in current window
 * - formed = number of distinct chars in p whose requirement is satisfied
 * - required = distinct chars in p
 * Window is valid when formed == required.
 *
 * Why it's O(n): each character is added (j++) and removed (i++) at most once.
 *
 * TC: O(n + m) — each char processed at most twice (once in, once out)
 * SC: O(1) — fixed-size frequency arrays (size 128 for ASCII)
 */

#include <bits/stdc++.h>
using namespace std;

string minWindow(const string &t, const string &p) {
    int need[128] = {}, have[128] = {};
    for (int i = 0; i < (int)p.size(); i++) need[(int)p[i]]++;
    int required = 0;
    for (int i = 0; i < 128; i++) if (need[i] > 0) required++;

    int formed = 0, i = 0, minLen = INT_MAX, start = 0;
    for (int j = 0; j < (int)t.size(); j++) {
        have[(int)t[j]]++;
        if (need[(int)t[j]] > 0 && have[(int)t[j]] == need[(int)t[j]]) formed++;
        while (formed == required) {
            if (j - i + 1 < minLen) { minLen = j - i + 1; start = i; }
            have[(int)t[i]]--;
            if (need[(int)t[i]] > 0 && have[(int)t[i]] < need[(int)t[i]]) formed--;
            i++;
        }
    }
    return minLen == INT_MAX ? "" : t.substr(start, minLen);
}

int main() {
    cout << minWindow("ADOBECODEBANC", "ABC") << "\n"; // "BANC"
    cout << minWindow("a", "a")               << "\n"; // "a"
    cout << minWindow("a", "aa")              << "\n"; // ""
    return 0;
}
