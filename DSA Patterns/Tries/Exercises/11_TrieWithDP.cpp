/*
 * QUESTION:
 * PROBLEM 1 (Word Break using Trie + DP):
 *   Given a string s and a dictionary of words, determine if s can be segmented
 *   into a space-separated sequence of one or more dictionary words.
 *
 *   Input : s = "leetcode", dictionary = {"leet", "code"}
 *   Output: true   ("leet" + "code")
 *
 *   Input : s = "applepenapple", dictionary = {"apple", "pen"}
 *   Output: true   ("apple" + "pen" + "apple")
 *
 *   Input : s = "catsandog", dictionary = {"cats", "dog", "sand", "and", "cat"}
 *   Output: false
 *
 * PROBLEM 2 (Count distinct substrings using Trie):
 *   Given a string s, count the number of distinct non-empty substrings.
 *
 *   Input : s = "abc"
 *   Output: 6  ("a","b","c","ab","bc","abc")
 *
 *   Input : s = "aab"
 *   Output: 5  ("a","b","aa","ab","aab")
 *
 * TIME COMPLEXITY:
 *   Word Break DP  : O(N^2) where N = length of s
 *   Distinct Substr: O(N^2) for building suffix trie, O(N^2) nodes
 *
 * SPACE COMPLEXITY:
 *   Word Break     : O(N) for dp array + O(dict_size * word_len) for trie
 *   Distinct Substr: O(N^2) for trie nodes
 *
 * INTUITION (How to think about this):
 *   WORD BREAK:
 *   - Build a trie from the dictionary for O(L) word lookup.
 *   - dp[i] = true if s[0..i-1] can be segmented using dictionary words.
 *   - For each position i, try all starting points j < i.
 *     If dp[j] is true AND s[j..i-1] is a dictionary word, set dp[i] = true.
 *   - Using the trie, checking s[j..i-1] is O(i-j) total for a fixed j,
 *     and we can walk the trie forward as i increases for each fixed j.
 *
 *   DISTINCT SUBSTRINGS:
 *   - Every distinct substring corresponds to a UNIQUE path in a suffix trie.
 *   - Insert every suffix of s into the trie. Each new character added to the
 *     trie that creates a NEW node = one new distinct substring.
 *   - Count of distinct substrings = total number of new nodes created
 *     (excluding the root) across all suffix insertions.
 */

#include <bits/stdc++.h>
using namespace std;

// ==================== PROBLEM 1: Word Break ====================

struct TrieNode {
    TrieNode* children[26];
    bool isEnd;
    TrieNode() {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
        isEnd = false;
    }
};

TrieNode* buildDictTrie(vector<string>& dict) {
    TrieNode* root = new TrieNode();
    for (int i = 0; i < (int)dict.size(); i++) {
        TrieNode* node = root;
        for (int j = 0; j < (int)dict[i].size(); j++) {
            int idx = dict[i][j] - 'a';
            if (node->children[idx] == nullptr)
                node->children[idx] = new TrieNode();
            node = node->children[idx];
        }
        node->isEnd = true;
    }
    return root;
}

bool wordBreak(string& s, vector<string>& dict) {
    int n = s.size();
    TrieNode* root = buildDictTrie(dict);

    // dp[i] = true if s[0..i-1] can be segmented
    vector<bool> dp(n + 1, false);
    dp[0] = true; // empty prefix is always valid

    for (int i = 0; i < n; i++) {
        if (!dp[i]) continue; // s[0..i-1] not valid, skip

        // Walk trie starting from s[i], checking all words starting at i
        TrieNode* node = root;
        for (int j = i; j < n; j++) {
            int idx = s[j] - 'a';
            if (node->children[idx] == nullptr) break; // no word with this prefix
            node = node->children[idx];
            if (node->isEnd) {
                dp[j + 1] = true; // s[i..j] is a valid word
            }
        }
    }

    return dp[n];
}

// ==================== PROBLEM 2: Count Distinct Substrings ====================

// Count new nodes = new distinct substrings
int countDistinctSubstrings(const string& s) {
    int n = s.size();
    TrieNode* root = new TrieNode();
    int distinctCount = 0;

    for (int i = 0; i < n; i++) {
        // Insert suffix s[i..n-1]
        TrieNode* node = root;
        for (int j = i; j < n; j++) {
            int idx = s[j] - 'a';
            if (node->children[idx] == nullptr) {
                node->children[idx] = new TrieNode();
                distinctCount++; // new node = new distinct substring
            }
            node = node->children[idx];
        }
    }

    return distinctCount;
}

int main() {
    // --- Word Break ---
    cout << "=== Word Break (Trie + DP) ===\n";

    vector<string> dict1 = {"leet", "code"};
    string s1 = "leetcode";
    cout << "s = \"" << s1 << "\", dict = {leet, code}\n";
    cout << "Can segment: " << (wordBreak(s1, dict1) ? "true" : "false") << "\n\n";

    vector<string> dict2 = {"apple", "pen"};
    string s2 = "applepenapple";
    cout << "s = \"" << s2 << "\", dict = {apple, pen}\n";
    cout << "Can segment: " << (wordBreak(s2, dict2) ? "true" : "false") << "\n\n";

    vector<string> dict3 = {"cats", "dog", "sand", "and", "cat"};
    string s3 = "catsandog";
    cout << "s = \"" << s3 << "\", dict = {cats, dog, sand, and, cat}\n";
    cout << "Can segment: " << (wordBreak(s3, dict3) ? "true" : "false") << "\n\n";

    // --- Distinct Substrings ---
    cout << "=== Count Distinct Substrings ===\n";
    string t1 = "abc";
    cout << "s = \"" << t1 << "\"\n";
    cout << "Distinct substrings: " << countDistinctSubstrings(t1) << "\n\n"; // 6

    string t2 = "aab";
    cout << "s = \"" << t2 << "\"\n";
    cout << "Distinct substrings: " << countDistinctSubstrings(t2) << "\n"; // 5

    return 0;
}
