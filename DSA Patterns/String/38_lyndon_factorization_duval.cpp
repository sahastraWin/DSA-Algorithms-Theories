/*
 * QUESTION:
 * Lyndon Factorization — Duval's Algorithm
 * Decompose a string s into lexicographically non-increasing Lyndon words in O(n).
 * A Lyndon word is a string that is strictly smaller than all of its proper rotations.
 * Input: String s
 * Output: List of Lyndon words in the factorization
 *
 * INTUITION:
 * A Lyndon word w has the property: w < all proper suffixes of w.
 * The Lyndon factorization s = w1 w2 ... wk is unique where w1 >= w2 >= ... >= wk
 * lexicographically.
 *
 * Duval's Algorithm:
 * Maintain pointer i (start of current Lyndon candidate), j (one ahead of i),
 * and k (comparison pointer).
 * Compare s[k] with s[j]:
 *   - If s[k] < s[j]: character at j extends the Lyndon word → j++, k = i.
 *   - If s[k] == s[j]: still potentially good → j++, k++.
 *   - If s[k] > s[j]: mismatch — output one or more Lyndon words of length (j-k),
 *     advance i by (j-k), reset k = i.
 * Continue until i reaches end of string.
 *
 * Why it works: the algorithm exploits the repetition structure of near-Lyndon
 * strings. When s[k] > s[j], the current window repeats the Lyndon word (j-k) times.
 *
 * Applications: string sorting, suffix array construction (SA-IS uses it),
 *               finding the lexicographically smallest rotation (Booth's Algorithm).
 *
 * TC: O(n) — i only moves forward; total work is O(n) amortized
 * SC: O(1) — only index variables (output excluded)
 */

#include <bits/stdc++.h>
using namespace std;

vector<string> lyndonFactorization(const string &s)
{
    int n = s.size();
    vector<string> result;
    int i = 0;
    while (i < n)
    {
        int j = i, k = i + 1;
        while (k < n && s[j] <= s[k])
        {
            if (s[j] < s[k])
                j = i;
            else
                j++;
            k++;
        }
        // s[i..i+(k-j)-1] is a Lyndon word, repeated (k-j) times
        while (i <= j)
        {
            result.push_back(s.substr(i, k - j));
            i += k - j;
        }
    }
    return result;
}

int main()
{
    string s = "abcabcdabcde";
    vector<string> factors = lyndonFactorization(s);
    cout << "Lyndon factorization of \"" << s << "\":\n";
    for (int i = 0; i < (int)factors.size(); i++)
        cout << "\"" << factors[i] << "\"\n";
    // "abcabcdabcde" → "abcabcd" "abcde"
    cout << "\n";
    s = "banana";
    factors = lyndonFactorization(s);
    for (int i = 0; i < (int)factors.size(); i++)
        cout << "\"" << factors[i] << "\"\n";
    return 0;
}
