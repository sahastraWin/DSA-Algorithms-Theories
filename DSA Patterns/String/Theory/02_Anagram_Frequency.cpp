/*
 * Character Frequency - The Most Fundamental String Technique
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isAnagram(string s, string t) {
    if (s.size() != t.size()) return false;
    int freq[26] = {0};
    for (char c : s) freq[c - 'a']++;
    for (char c : t) freq[c - 'a']--;
    for (int i = 0; i < 26; i++)
        if (freq[i] != 0) return false;
    return true;
}

int main() {
    assert(isAnagram("anagram", "nagaram") && !isAnagram("rat", "car"));
    cout << "Character Frequency: all checks passed\n";
    return 0;
}
