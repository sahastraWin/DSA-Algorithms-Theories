/*
 * Problem: Given string s and a dictionary of words,
 * determine if s can be segmented into a space-separated
 * sequence of dictionary words.
 *
 * Input:
 * s = "leetcode"
 * dict = ["leet", "code"]
 * Output: true  ("leet" + "code")
 *
 * Input:
 * s = "applepenapple"
 * dict = ["apple", "pen"]
 * Output: true  ("apple" + "pen" + "apple")
 *
 * Intuition:
 * - dp[i] = true if s[0..i-1] can be segmented using dictionary
 * - dp[0] = true (empty string is always valid)
 * - Transition: for each position i, try all possible last words:
 *   for each j from 0 to i-1:
 *     if dp[j] == true AND s[j..i-1] is in dictionary:
 *       dp[i] = true, break
 * - Think of it as: "can I reach position i by jumping from some
 *   valid position j where s[j..i-1] is a valid word?"
 * - Answer: dp[n]
 *
 * OPTIMIZATION: Use unordered_set for O(1) word lookup
 * OPTIMIZATION: Track max word length to limit inner loop
 *
 * TC: O(N^2) with set lookup O(L) per check → O(N^2 * L)
 *     where L = average word length
 * SC: O(N + dict size)
 */

#include <bits/stdc++.h>
using namespace std;

bool wordBreak(string& s, vector<string>& words) {
    int n = s.size();
    unordered_set<string> dict(words.begin(), words.end());

    int maxLen = 0;
    for (auto& w : words) maxLen = max(maxLen, (int)w.size());

    vector<bool> dp(n+1, false);
    dp[0] = true;  // empty prefix always valid

    for (int i = 1; i <= n; i++) {
        // Try all possible last words ending at position i
        for (int j = max(0, i - maxLen); j < i; j++) {
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;  // found one valid split, no need to check more
            }
        }
    }
    return dp[n];
}

// Extension: Return ALL valid segmentations
vector<string> wordBreakAll(string& s, vector<string>& words) {
    int n = s.size();
    unordered_set<string> dict(words.begin(), words.end());

    // dp[i] = list of start positions that can reach i validly
    vector<vector<int>> dp(n+1);
    dp[0] = {-1};  // sentinel: position 0 is reachable from "nothing"

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (!dp[j].empty() && dict.count(s.substr(j, i-j)))
                dp[i].push_back(j);
        }
    }

    // Reconstruct all paths
    vector<string> result;
    if (dp[n].empty()) return result;

    function<void(int, string)> reconstruct = [&](int pos, string cur) {
        if (pos == 0) {
            string r = cur;
            if (!r.empty() && r.back() == ' ') r.pop_back();
            reverse(r.begin(), r.end());
            result.push_back(r);
            return;
        }
        for (int prev : dp[pos]) {
            string word = s.substr(prev == -1 ? 0 : prev, pos - (prev == -1 ? 0 : prev));
            reconstruct(prev == -1 ? 0 : prev, cur + " " + string(word.rbegin(), word.rend()));
        }
    };

    reconstruct(n, "");
    return result;
}

int main() {
    string s; cin >> s;
    int k; cin >> k;
    vector<string> words(k);
    for (int i = 0; i < k; i++) cin >> words[i];

    cout << (wordBreak(s, words) ? "true" : "false") << "\n";

    /*
     * TC: O(N^2 * L) where L = avg word length
     * SC: O(N + dict_size)
     */
}
