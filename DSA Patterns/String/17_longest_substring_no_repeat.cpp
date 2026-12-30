/*
 * QUESTION:
 * Longest Substring Without Repeating Characters
 * Find the longest substring of s where all characters are unique.
 * Input: String s
 * Output: Length of the longest substring with no repeated characters
 *
 * INTUITION:
 * Sliding Window: maintain a window [i, j] where all chars are unique.
 * Expand j to the right one char at a time.
 * If s[j] is already in the window, shrink from i until s[j] is removed.
 * Track the maximum window size.
 *
 * Use a hash map (or array for ASCII) to store the LAST SEEN index of each char.
 * When s[j] was last seen at position k:
 *   If k >= i (still in window), jump i to k+1 directly (O(1) skip).
 *   This avoids sliding i one-by-one.
 *
 * Example: s = "abcabcbb"
 *   j=0: a→window[a]=0
 *   j=1: b→window[b]=1
 *   j=2: c→window[c]=2
 *   j=3: a seen at 0 >=i=0 → i=1, window[a]=3
 *   j=4: b seen at 1 >=i=1 → i=2, window[b]=4
 *   max = 3 ("abc")
 *
 * TC: O(n) — j moves from 0 to n-1, i only moves forward
 * SC: O(1) — fixed-size array of 128 ASCII characters
 */

#include <bits/stdc++.h>
using namespace std;

int lengthOfLongestSubstring(const string &s) {
    int last[128];
    fill(last, last + 128, -1);
    int ans = 0, i = 0;
    int n = s.size();
    for (int j = 0; j < n; j++) {
        if (last[(int)s[j]] >= i) i = last[(int)s[j]] + 1;
        last[(int)s[j]] = j;
        ans = max(ans, j - i + 1);
    }
    return ans;
}

int main() {
    cout << lengthOfLongestSubstring("abcabcbb") << "\n"; // 3
    cout << lengthOfLongestSubstring("bbbbb")    << "\n"; // 1
    cout << lengthOfLongestSubstring("pwwkew")   << "\n"; // 3
    return 0;
}
