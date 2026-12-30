/*
 * QUESTION:
 * String Reversal
 * Reverse a string in-place using two-pointer swap technique.
 * Input: A string s
 * Output: Reversed string
 *
 * INTUITION:
 * Place one pointer i at the start (0) and another j at the end (n-1).
 * Swap s[i] and s[j], then move i forward and j backward.
 * Stop when i >= j (they meet or cross at the middle).
 * No extra space needed — the string is modified in-place.
 * Think of it as "folding" the string onto itself from both ends.
 *
 * TC: O(n) — each character visited at most once
 * SC: O(1) — in-place, no auxiliary storage
 */

#include <bits/stdc++.h>
using namespace std;

string reverseString(string s)
{
    int i = 0, j = s.size() - 1;
    while (i < j)
    {
        swap(s[i], s[j]);
        i++;
        j--;
    }
    return s;
}

int main()
{
    string s = "abcdef";
    cout << reverseString(s) << "\n"; // fedcba
    return 0;
}
