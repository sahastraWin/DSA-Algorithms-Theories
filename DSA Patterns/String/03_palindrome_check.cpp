/*
 * QUESTION:
 * Palindrome Check
 * Verify if a string reads the same forwards and backwards.
 * Input: A string s
 * Output: true if palindrome, false otherwise
 *
 * INTUITION:
 * Use two pointers: i starts at 0 (left), j starts at n-1 (right).
 * At each step compare s[i] and s[j]. If they differ → not a palindrome.
 * If they match, move i forward and j backward.
 * If the pointers meet without a mismatch → it IS a palindrome.
 * This works because a palindrome is symmetric about its center.
 * We're essentially verifying that mirror positions hold equal characters.
 *
 * TC: O(n) — at most n/2 comparisons
 * SC: O(1) — only two pointer variables
 */

#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(const string &s)
{
    int i = 0, j = s.size() - 1;
    while (i < j)
    {
        if (s[i] != s[j])
            return false;
        i++;
        j--;
    }
    return true;
}

int main()
{
    cout << isPalindrome("racecar") << "\n"; // 1 (true)
    cout << isPalindrome("hello") << "\n";   // 0 (false)
    return 0;
}
