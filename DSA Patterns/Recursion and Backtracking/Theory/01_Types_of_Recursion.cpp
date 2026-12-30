/*
 * Types of Recursion
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isOdd(int n);     // mutual recursion needs a forward declaration

int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);  // TWO recursive calls
}

// NOT tail recursive — multiplication happens AFTER the recursive call returns
int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);   // multiplication is the last op
}

// TAIL RECURSIVE — accumulator carries the result
int factTail(int n, int acc = 1) {
    if (n == 0) return acc;
    return factTail(n - 1, n * acc);   // recursive call IS the last op
}

bool isEven(int n) {
    if (n == 0) return true;
    return isOdd(n - 1);
}

bool isOdd(int n) {
    if (n == 0) return false;
    return isEven(n - 1);
}

// Generate all subsets — branches into "include" and "exclude"
void subsets(vector<int>& nums, int idx, vector<int>& current,
             vector<vector<int>>& result) {
    if (idx == (int)nums.size()) {
        result.push_back(current);
        return;
    }
    // Branch 1: exclude nums[idx]
    subsets(nums, idx + 1, current, result);

    // Branch 2: include nums[idx]
    current.push_back(nums[idx]);
    subsets(nums, idx + 1, current, result);
    current.pop_back();
}
// Time: O(2^n × n), Space: O(n) call stack + O(2^n × n) result

int main() {
    assert(fibonacci(10) == 55);
    assert(factorial(5) == 120 && factTail(5) == 120);
    assert(isEven(10) && isOdd(7));
    vector<int> a = {1, 2, 3}, cur;
    vector<vector<int>> res;
    subsets(a, 0, cur, res);
    assert(res.size() == 8);
    cout << "Types of Recursion: all checks passed\n";
    return 0;
}
