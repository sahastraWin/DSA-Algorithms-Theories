/*
 * QUESTION:
 * String Traversal
 * Iterate over each character of a string and print it along with its index.
 * This is the foundation of all string problems.
 * Input: A string s
 * Output: Each character with its 0-based index
 *
 * INTUITION:
 * The simplest building block: a linear scan from index 0 to s.size()-1.
 * Every string algorithm starts here — knowing how to access s[i] safely.
 * Use a normal for loop with index i. For each position, s[i] gives the char.
 * This pattern extends to: counting, searching, comparing, transforming.
 *
 * TC: O(n) — visit every character exactly once
 * SC: O(1) — no extra space used
 */

#include <bits/stdc++.h>
using namespace std;

void stringTraversal(const string &s)
{
    int n = s.size();
    for (int i = 0; i < n; i++)
    {
        cout << "Index " << i << " : " << s[i] << "\n";
    }
}

int main()
{
    string s = "hello";
    stringTraversal(s);
    return 0;
}
