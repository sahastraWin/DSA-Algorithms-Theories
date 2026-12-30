/*
=============================================================================
    RECURSION PATTERN 1: FACTORIAL / FIBONACCI
    Category: Recursion Basics
    Type: Fundamental
=============================================================================
INTUITION:
  These are the two simplest recursive patterns used to understand:
  - BASE CASE: the condition that stops recursion (no more recursive call).
  - RECURSIVE STEP: reducing the problem to a smaller version of itself.

  FACTORIAL:
    n! = n * (n-1)!
    Base: 0! = 1, 1! = 1
    Each call solves a strictly smaller problem until it hits the base case.

  FIBONACCI:
    F(n) = F(n-1) + F(n-2)
    Base: F(0) = 0, F(1) = 1
    Two recursive branches — demonstrates tree recursion and exponential calls.

  CALL STACK:
    fact(4) → fact(3) → fact(2) → fact(1) → returns 1
    then unwinds: 2*1=2, 3*2=6, 4*6=24

  TC (Factorial): O(n)    SC: O(n) stack frames
  TC (Fibonacci naive): O(2^n)  SC: O(n)
  TC (Fibonacci memo):  O(n)    SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

// ---- FACTORIAL ----
long long factorial(int n) {
    if (n <= 1) return 1;           // base case
    return n * factorial(n - 1);   // recursive step
}

// Iterative equivalent (for comparison)
long long factorialIterative(int n) {
    long long result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

// ---- FIBONACCI (naive - exponential) ----
long long fibNaive(int n) {
    if (n <= 1) return n;           // base cases: F(0)=0, F(1)=1
    return fibNaive(n - 1) + fibNaive(n - 2);
}

// ---- FIBONACCI (memoized - linear) ----
map<int, long long> memo;
long long fibMemo(int n) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];
    return memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
}

// ---- FIBONACCI (iterative - O(1) space) ----
long long fibIterative(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        long long c = a + b;
        a = b; b = c;
    }
    return b;
}

// ---- Power function (another classic recursion) ----
// Fast exponentiation: O(log n)
long long power(long long base, int exp) {
    if (exp == 0) return 1;
    if (exp % 2 == 0) {
        long long half = power(base, exp / 2);
        return half * half;
    }
    return base * power(base, exp - 1);
}

// ---- Sum of digits (recursion on digit structure) ----
int sumOfDigits(int n) {
    if (n < 10) return n;
    return (n % 10) + sumOfDigits(n / 10);
}

int main() {
    cout << "=== FACTORIAL ===\n";
    for (int i = 0; i <= 10; i++)
        cout << "  " << i << "! = " << factorial(i) << "\n";

    cout << "\n=== FIBONACCI (first 12) ===\n";
    cout << "  Naive:     ";
    for (int i = 0; i <= 11; i++) cout << fibNaive(i) << " ";
    cout << "\n";

    cout << "  Memoized:  ";
    for (int i = 0; i <= 11; i++) cout << fibMemo(i) << " ";
    cout << "\n";

    cout << "  Iterative: ";
    for (int i = 0; i <= 11; i++) cout << fibIterative(i) << " ";
    cout << "\n";

    cout << "\n=== FAST POWER ===\n";
    cout << "  2^10 = " << power(2, 10) << "\n"; // 1024
    cout << "  3^5  = " << power(3, 5)  << "\n"; // 243

    cout << "\n=== SUM OF DIGITS ===\n";
    cout << "  sum_digits(1234) = " << sumOfDigits(1234) << "\n"; // 10
    cout << "  sum_digits(9999) = " << sumOfDigits(9999) << "\n"; // 36

    return 0;
}
