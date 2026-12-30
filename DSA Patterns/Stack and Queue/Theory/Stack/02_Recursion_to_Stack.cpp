/*
 * The Call Stack - How Computers Use Stacks
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// RECURSIVE — may stack overflow for large n
int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

// ITERATIVE with explicit stack — no overflow risk
int factorialIterative(int n) {
    stack<int> st;
    for (int i = 1; i <= n; i++) st.push(i);
    int result = 1;
    while (!st.empty()) {
        result *= st.top();
        st.pop();
    }
    return result;
}

int main() {
    assert(factorial(6) == 720 && factorialIterative(6) == 720);
    cout << "The Call Stack: all checks passed\n";
    return 0;
}
