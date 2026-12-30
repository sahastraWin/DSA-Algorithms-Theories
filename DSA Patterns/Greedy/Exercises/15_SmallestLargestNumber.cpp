/*
=============================================================================
        GREEDY PATTERN 15: SMALLEST/LARGEST NUMBER WITH GIVEN DIGIT COUNT AND SUM
=============================================================================
INTUITION:
  Find the SMALLEST or LARGEST number with exactly 'n' digits and digit sum = 's'.

  FEASIBILITY: Impossible if s > 9*n (sum too large) or s < n (each digit >= 1).

  SMALLEST — Greedy from LEFT to RIGHT:
    Minimize each digit from the most significant to least significant.
    For each position: place the smallest valid digit such that the
    remaining sum can be covered by the remaining positions (each covers 1 to 9).
    minDigit = max(1, s - 9 * remaining_positions)

  LARGEST — Greedy from LEFT to RIGHT:
    Maximize each digit from most significant to least significant.
    maxDigit = min(9, s - remaining_positions)  (must leave at least 1 for each remaining)

  TC: O(n)
  SC: O(n) — output string
*/

#include <bits/stdc++.h>
using namespace std;

string smallestNumber(int n, int s) {
    if (s > 9 * n || s < n) return "-1";
    string result = "";
    for (int i = 0; i < n; i++) {
        int remaining = n - i - 1;
        int minDigit = max(1, s - 9 * remaining);
        result += (char)('0' + minDigit);
        s -= minDigit;
    }
    return result;
}

string largestNumber(int n, int s) {
    if (s > 9 * n || s < n) return "-1";
    string result = "";
    for (int i = 0; i < n; i++) {
        int digit = min(9, s - (n - i - 1));
        result += (char)('0' + digit);
        s -= digit;
    }
    return result;
}

int main() {
    cout << "Smallest (n=3, s=10): " << smallestNumber(3, 10) << "\n"; // Expected: 119
    cout << "Largest  (n=3, s=10): " << largestNumber(3, 10)  << "\n"; // Expected: 910
    cout << "Smallest (n=2, s=20): " << smallestNumber(2, 20) << "\n"; // Expected: -1 (impossible)
    cout << "Smallest (n=4, s=15): " << smallestNumber(4, 15) << "\n"; // Expected: 1239
    cout << "Largest  (n=4, s=15): " << largestNumber(4, 15)  << "\n"; // Expected: 9630

    return 0;
}
