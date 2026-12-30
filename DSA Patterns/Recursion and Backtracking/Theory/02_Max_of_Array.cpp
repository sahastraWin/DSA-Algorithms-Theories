/*
 * Recursion Design - The Three-Step Framework
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Example: Find maximum in array using recursion

// Step 1: Base case — single element, it's the max
// Step 2: maxArr(arr, n-1) gives max of first n-1 elements
// Step 3: max(arr[n-1], maxArr(arr, n-1)) gives max of all n

int maxArr(vector<int>& arr, int n) {
    if (n == 1) return arr[0];                         // Step 1
    int subMax = maxArr(arr, n - 1);                   // Step 2
    return max(arr[n - 1], subMax);                    // Step 3
}

int main() {
    vector<int> a = {3, 9, 2, 7};
    assert(maxArr(a, 4) == 9);
    cout << "Recursion Design: all checks passed\n";
    return 0;
}
