/*
 * QUESTION:
 * Anagram Check
 * Determine if two strings contain identical character frequencies.
 * Two strings are anagrams if one is a rearrangement of the other.
 * Input: Two strings s and t
 * Output: true if anagram, false otherwise
 *
 * INTUITION:
 * If two strings are anagrams, every character appears the same number
 * of times in both. Use a frequency array of size 26 (for lowercase letters).
 * Increment count for each character in s, decrement for each in t.
 * If all counts are 0 at the end → anagram.
 * Early exit: if lengths differ, they cannot be anagrams.
 * This avoids sorting (O(n log n)) and uses O(1) extra space.
 *
 * TC: O(n) — two linear passes over the strings
 * SC: O(1) — fixed-size array of 26 characters
 */

#include <bits/stdc++.h>
using namespace std;

bool isAnagram(const string &s, const string &t)
{
    if (s.size() != t.size())
        return false;
    int freq[26] = {};
    int n = s.size();
    for (int i = 0; i < n; i++)
    {
        freq[s[i] - 'a']++;
        freq[t[i] - 'a']--;
    }
    for (int i = 0; i < 26; i++)
    {
        if (freq[i] != 0)
            return false;
    }
    return true;
}

int main()
{
    cout << isAnagram("anagram", "nagaram") << "\n"; // 1
    cout << isAnagram("rat", "car") << "\n";         // 0
    return 0;
}
