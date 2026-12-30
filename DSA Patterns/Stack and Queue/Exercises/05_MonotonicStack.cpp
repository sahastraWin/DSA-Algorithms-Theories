/*
=============================================================================
QUESTION:
    Using a Monotonic Stack, solve:
    1. Next Greater Element (NGE) for each element
    2. Next Smaller Element (NSE) for each element
    3. Previous Greater Element (PGE) for each element
    4. Previous Smaller Element (PSE) for each element
    5. Sum of subarray minimums (LeetCode 907)
    All in O(n).

INTUITION:
    A MONOTONIC STACK maintains elements in sorted order (increasing or decreasing).
    When a new element breaks the order, we POP until order is restored.
    Each popped element gets its answer from the element that caused the pop.

    NEXT GREATER ELEMENT (decreasing stack):
      Maintain a stack of indices with DECREASING values.
      For element at index i:
        While stack is not empty AND arr[stack.top()] < arr[i]:
          Pop index j → arr[i] is the NEXT GREATER for arr[j].
        Push i.
      Remaining in stack have NO next greater → answer = -1.

    NEXT SMALLER ELEMENT (increasing stack):
      Same idea but pop when arr[stack.top()] > arr[i].

    PREVIOUS GREATER / SMALLER:
      Process same way but find answer when PUSHING (the current stack top
      is the previous greater/smaller for the element being pushed).

    KEY INSIGHT:
      Each element is pushed and popped at most ONCE → O(n) total.
      The "trigger" element (that caused the pop) is the answer for the popped element.

    SUM OF SUBARRAY MINIMUMS:
      For each element A[i], find how many subarrays have A[i] as minimum.
      Use PSE (previous smaller) and NSE (next smaller) arrays.
      left[i]  = i - PSE[i]   (elements to the left where A[i] is minimum)
      right[i] = NSE[i] - i   (elements to the right)
      contribution = A[i] * left[i] * right[i]
      Use strict inequality on one side to avoid double-counting duplicates.

TC: All operations → O(n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 1e9 + 7;

// 1. Next Greater Element (to the right)
vector<int> nextGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> nge(n, -1);
    stack<int> st;   // stores indices, arr values are DECREASING

    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] < arr[i]) {
            nge[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }
    return nge;
}

// 2. Next Smaller Element (to the right)
vector<int> nextSmaller(vector<int>& arr) {
    int n = arr.size();
    vector<int> nse(n, -1);
    stack<int> st;   // stores indices, arr values are INCREASING

    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] > arr[i]) {
            nse[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }
    return nse;
}

// 3. Previous Greater Element (to the left)
vector<int> prevGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> pge(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] <= arr[i])
            st.pop();
        if (!st.empty()) pge[i] = arr[st.top()];
        st.push(i);
    }
    return pge;
}

// 4. Previous Smaller Element (to the left)
vector<int> prevSmaller(vector<int>& arr) {
    int n = arr.size();
    vector<int> pse(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] >= arr[i])
            st.pop();
        if (!st.empty()) pse[i] = arr[st.top()];
        st.push(i);
    }
    return pse;
}

// 5. Sum of subarray minimums
int sumSubarrayMins(vector<int>& arr) {
    int n = arr.size();
    // left[i] = distance to previous smaller (strict)
    // right[i] = distance to next smaller or equal (to avoid duplicates)
    vector<ll> left(n), right(n);
    stack<int> st;

    // Previous smaller (strict <)
    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] >= arr[i])
            st.pop();
        left[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    while (!st.empty()) st.pop();

    // Next smaller or equal (<=)
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && arr[st.top()] > arr[i])
            st.pop();
        right[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }

    ll ans = 0;
    for (int i = 0; i < n; i++)
        ans = (ans + (ll)arr[i] % MOD * left[i] % MOD * right[i] % MOD) % MOD;
    return (int)ans;
}

// 6. Daily Temperatures (days until warmer)
vector<int> dailyTemperatures(vector<int>& T) {
    int n = T.size();
    vector<int> res(n, 0);
    stack<int> st;  // decreasing stack of indices

    for (int i = 0; i < n; i++) {
        while (!st.empty() && T[st.top()] < T[i]) {
            res[st.top()] = i - st.top();
            st.pop();
        }
        st.push(i);
    }
    return res;
}

void printVec(const string& name, vector<int>& v) {
    cout << "  " << name << ": ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

int main() {
    vector<int> arr = {4, 5, 2, 10, 8, 3, 6};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n\n";

    auto nge = nextGreater(arr);   printVec("Next Greater  ", nge);
    auto nse = nextSmaller(arr);   printVec("Next Smaller  ", nse);
    auto pge = prevGreater(arr);   printVec("Prev Greater  ", pge);
    auto pse = prevSmaller(arr);   printVec("Prev Smaller  ", pse);

    cout << "\n=== Sum of Subarray Minimums ===\n";
    vector<int> a1 = {3, 1, 2, 4};
    cout << "  {3,1,2,4}: " << sumSubarrayMins(a1) << "\n"; // 17
    vector<int> a2 = {11, 81, 94, 43, 3};
    cout << "  {11,81,94,43,3}: " << sumSubarrayMins(a2) << "\n"; // 444

    cout << "\n=== Daily Temperatures ===\n";
    vector<int> temps = {73, 74, 75, 71, 69, 72, 76, 73};
    auto days = dailyTemperatures(temps);
    printVec("Days to warmer", days); // 1 1 4 2 1 1 0 0

    return 0;
}
