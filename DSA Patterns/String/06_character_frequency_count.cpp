/*
 * QUESTION:
 * Character Frequency Count
 * Count occurrences of each character in a string using a hash map or array.
 * Input: A string s
 * Output: Frequency of each character that appears in s
 *
 * INTUITION:
 * Use an integer array of size 26 (for lowercase English letters) as a
 * direct-address hash table. Index = character - 'a'.
 * This is O(1) per lookup/update because array indexing is constant time.
 * After one pass, freq[i] holds how many times char ('a'+i) appears.
 * Alternative: use unordered_map<char,int> for arbitrary character sets.
 * The array approach is preferred for fixed alphabets (faster, no hashing).
 *
 * TC: O(n) — single pass through the string
 * SC: O(1) — array of fixed size 26 (constant w.r.t. input)
 */

#include <bits/stdc++.h>
using namespace std;

void charFrequency(const string &s) {
    int freq[26] = {};
    int n = s.size();
    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            cout << (char)('a' + i) << " : " << freq[i] << "\n";
        }
    }
}

int main() {
    charFrequency("aabbccd");
    return 0;
}
