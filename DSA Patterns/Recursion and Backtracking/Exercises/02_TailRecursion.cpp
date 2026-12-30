/*
=============================================================================
    RECURSION PATTERN 2: TAIL RECURSION
    Category: Recursion Basics
    Type: Optimization
=============================================================================
INTUITION:
  A recursive call is "tail recursive" when it is the VERY LAST operation
  in the function — no computation happens after the recursive call returns.

  WHY IT MATTERS:
    In tail-recursive functions, the current stack frame can be REUSED for
    the recursive call (Tail Call Optimization, TCO). The compiler replaces
    recursion with a loop, giving O(1) stack space instead of O(n).

  NON-TAIL vs TAIL:
    Non-tail: return n * factorial(n-1)  // multiplication happens AFTER return
    Tail:     return factTail(n-1, n*acc)  // accumulator carries the result

  KEY TECHNIQUE: Use an ACCUMULATOR parameter to carry partial results
  forward, so nothing needs to happen after the recursive call returns.

  C++ does not guarantee TCO, but GCC/Clang often optimize it.
  The pattern is still important for conceptual clarity and for languages
  (like Haskell, Scheme) that mandate TCO.

  TC: O(n)   SC: O(1) with TCO, O(n) without
*/

#include <bits/stdc++.h>
using namespace std;

// ---- NON-TAIL factorial (work done after call) ----
long long factNonTail(int n) {
    if (n <= 1) return 1;
    return n * factNonTail(n - 1); // multiplication after return → NOT tail
}

// ---- TAIL factorial (accumulator carries result) ----
long long factTail(int n, long long acc = 1) {
    if (n <= 1) return acc;        // base: return accumulated result
    return factTail(n - 1, n * acc); // multiply NOW, pass forward → TAIL
}

// ---- NON-TAIL Fibonacci ----
long long fibNonTail(int n) {
    if (n <= 1) return n;
    return fibNonTail(n - 1) + fibNonTail(n - 2); // addition after two calls
}

// ---- TAIL Fibonacci (two accumulators) ----
long long fibTail(int n, long long a = 0, long long b = 1) {
    if (n == 0) return a;
    if (n == 1) return b;
    return fibTail(n - 1, b, a + b); // shift accumulators → TAIL
}

// ---- TAIL sum of array ----
int sumArray(vector<int>& arr, int idx = 0, int acc = 0) {
    if (idx == (int)arr.size()) return acc;
    return sumArray(arr, idx + 1, acc + arr[idx]); // TAIL
}

// ---- TAIL string reversal ----
string reverseStr(const string& s, int lo, int hi, string res = "") {
    if (lo > hi) return res;
    return reverseStr(s, lo, hi - 1, res + s[hi]); // TAIL
}

// ---- TAIL GCD (Euclidean algorithm) ----
int gcdTail(int a, int b) {
    if (b == 0) return a;
    return gcdTail(b, a % b); // classic tail recursion — compiler always optimizes this
}

// ---- TAIL linear search ----
int linearSearch(vector<int>& arr, int target, int idx = 0) {
    if (idx == (int)arr.size()) return -1;
    if (arr[idx] == target) return idx;
    return linearSearch(arr, target, idx + 1); // TAIL
}

int main() {
    cout << "=== TAIL vs NON-TAIL FACTORIAL ===\n";
    for (int i = 0; i <= 10; i++)
        cout << "  " << i << "! non-tail=" << factNonTail(i)
             << "  tail=" << factTail(i) << "\n";

    cout << "\n=== TAIL FIBONACCI (first 12) ===\n";
    cout << "  ";
    for (int i = 0; i <= 11; i++) cout << fibTail(i) << " ";
    cout << "\n";

    cout << "\n=== TAIL SUM OF ARRAY ===\n";
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    cout << "  sum([1..10]) = " << sumArray(arr) << "\n"; // 55

    cout << "\n=== TAIL STRING REVERSE ===\n";
    string s = "hello";
    cout << "  reverse(\"hello\") = \"" << reverseStr(s, 0, s.size()-1) << "\"\n";

    cout << "\n=== TAIL GCD ===\n";
    cout << "  gcd(48, 18) = " << gcdTail(48, 18) << "\n"; // 6
    cout << "  gcd(100, 75) = " << gcdTail(100, 75) << "\n"; // 25

    cout << "\n=== TAIL LINEAR SEARCH ===\n";
    vector<int> data = {5, 3, 8, 1, 9, 2};
    cout << "  search(8) at index: " << linearSearch(data, 8) << "\n";  // 2
    cout << "  search(7) at index: " << linearSearch(data, 7) << "\n";  // -1

    return 0;
}
