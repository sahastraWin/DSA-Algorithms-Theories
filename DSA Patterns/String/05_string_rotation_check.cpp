/*
 * QUESTION:
 * String Rotation Check
 * Check if string t is a rotation of string s.
 * e.g., "abcde" rotated by 2 → "cdeab"
 * Input: Two strings s and t
 * Output: true if t is a rotation of s
 *
 * INTUITION:
 * Key insight: if t is a rotation of s, then t must appear as a substring
 * of s+s (s concatenated with itself).
 * Example: s = "abcde", s+s = "abcdeabcde"
 *          t = "cdeab" → found inside "abcdeabcde" ✓
 * Why? Any rotation of s cuts s at some point and rearranges.
 * Concatenating s with itself contains ALL possible rotations as substrings.
 * Use std::string::find to search for t in s+s.
 * First check: lengths must match (necessary for rotation).
 *
 * TC: O(n) — string search using KMP internally in find()
 * SC: O(n) — for the concatenated string s+s
 */

#include <bits/stdc++.h>
using namespace std;

bool isRotation(const string &s, const string &t)
{
    if (s.size() != t.size())
        return false;
    string doubled = s + s;
    return doubled.find(t) != string::npos;
}

int main()
{
    cout << isRotation("abcde", "cdeab") << "\n"; // 1
    cout << isRotation("abcde", "abced") << "\n"; // 0
    return 0;
}
