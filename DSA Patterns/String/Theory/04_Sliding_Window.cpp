/*
 * Sliding Window on Strings
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int lengthOfLongestSubstring(string s) {
    unordered_map<char, int> lastSeen;
    int maxLen = 0, lo = 0;

    for (int hi = 0; hi < (int)s.size(); hi++) {
        char c = s[hi];

        // If c was seen inside current window, shrink from left
        if (lastSeen.count(c) && lastSeen[c] >= lo)
            lo = lastSeen[c] + 1;

        lastSeen[c] = hi;
        maxLen = max(maxLen, hi - lo + 1);
    }

    return maxLen;
}

string minWindow(string s, string t) {
    unordered_map<char, int> need, have;
    for (char c : t) need[c]++;

    int formed = 0, required = (int)need.size();
    int lo = 0, minLen = INT_MAX, minStart = 0;

    for (int hi = 0; hi < (int)s.size(); hi++) {
        char c = s[hi];
        have[c]++;

        // Check if current char's freq satisfies requirement
        if (need.count(c) && have[c] == need[c])
            formed++;

        // Shrink window from left while valid
        while (formed == required) {
            if (hi - lo + 1 < minLen) {
                minLen = hi - lo + 1;
                minStart = lo;
            }
            char leftChar = s[lo];
            have[leftChar]--;
            if (need.count(leftChar) && have[leftChar] < need[leftChar])
                formed--;
            lo++;
        }
    }

    return minLen == INT_MAX ? "" : s.substr(minStart, minLen);
}

int main() {
    assert(lengthOfLongestSubstring("abcabcbb") == 3 && lengthOfLongestSubstring("bbbb") == 1);
    assert(minWindow("ADOBECODEBANC", "ABC") == "BANC" && minWindow("a", "aa") == "");
    cout << "Sliding Window on Strings: all checks passed\n";
    return 0;
}
