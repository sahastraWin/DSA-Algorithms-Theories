/*
=============================================================================
QUESTION:
    Design a stack that supports push, pop, top, and:
    1. Min-Stack: getMin() returns the minimum element in O(1)
    2. Max-Stack: getMax() returns the maximum element in O(1)
    3. Both Min and Max simultaneously in O(1)
    All without sorting or scanning.

INTUITION:
    NAIVE: scan all elements for min/max → O(n). Too slow.

    MIN-STACK TRICK:
      Maintain a PARALLEL AUXILIARY STACK that tracks the running minimum.
      When pushing x:
        aux.push(min(x, aux.top()))   ← current min if we include x
      When popping:
        aux.pop() in sync with main stack.
      getMin() → aux.top()

      WHY IT WORKS:
        aux[i] = minimum of all elements main[0..i].
        When we pop the main stack, aux also loses the record for that element.
        aux.top() always reflects the min of the CURRENT stack.

    SPACE OPTIMIZATION (store only when min changes):
      Instead of storing a full parallel stack, only push to aux
      when the new element is <= current minimum.
      When popping: if main.top() == aux.top(), also pop aux.
      This uses O(1) extra space in the best case.

    MAX-STACK:
      Exact same idea but track maximum instead of minimum.

    COMBINED MIN-MAX STACK:
      Use two auxiliary stacks: one for running min, one for running max.

    ALTERNATE APPROACH (store offset):
      If x is new min: push (x - prevMin) [negative] and set min = x.
      On pop: if top < 0, the popped element was a min, restore prev min.

TC: push/pop/top/getMin/getMax → O(1)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Min-Stack (standard — parallel auxiliary stack)
struct MinStack {
    stack<int> main_st;
    stack<int> min_st;   // min_st.top() = current minimum

    void push(int x) {
        main_st.push(x);
        if (min_st.empty()) min_st.push(x);
        else min_st.push(min(x, min_st.top()));
    }

    void pop() {
        main_st.pop();
        min_st.pop();
    }

    int top()    { return main_st.top(); }
    int getMin() { return min_st.top(); }
    bool empty() { return main_st.empty(); }
};

// Min-Stack (space-optimized — only push to aux on new min)
struct MinStackOpt {
    stack<int> st;
    stack<int> minSt;   // only pushed when new min seen

    void push(int x) {
        st.push(x);
        if (minSt.empty() || x <= minSt.top())
            minSt.push(x);
    }

    void pop() {
        if (st.top() == minSt.top()) minSt.pop();
        st.pop();
    }

    int top()    { return st.top(); }
    int getMin() { return minSt.top(); }
    bool empty() { return st.empty(); }
};

// Max-Stack
struct MaxStack {
    stack<int> st;
    stack<int> maxSt;

    void push(int x) {
        st.push(x);
        if (maxSt.empty()) maxSt.push(x);
        else maxSt.push(max(x, maxSt.top()));
    }

    void pop() {
        st.pop();
        maxSt.pop();
    }

    int top()    { return st.top(); }
    int getMax() { return maxSt.top(); }
    bool empty() { return st.empty(); }
};

// Combined Min-Max Stack
struct MinMaxStack {
    stack<int> st;
    stack<int> minSt, maxSt;

    void push(int x) {
        st.push(x);
        minSt.push(minSt.empty() ? x : min(x, minSt.top()));
        maxSt.push(maxSt.empty() ? x : max(x, maxSt.top()));
    }

    void pop() {
        st.pop(); minSt.pop(); maxSt.pop();
    }

    int top()    { return st.top(); }
    int getMin() { return minSt.top(); }
    int getMax() { return maxSt.top(); }
    bool empty() { return st.empty(); }
};

// Min-Stack with O(1) extra space (using difference trick)
struct MinStackDiff {
    stack<long long> st;   // stores x - currentMin
    long long curMin = 0;

    void push(int x) {
        if (st.empty()) { st.push(0); curMin = x; return; }
        st.push((long long)x - curMin);
        if (x < curMin) curMin = x;
    }

    void pop() {
        long long diff = st.top(); st.pop();
        if (diff < 0) curMin = curMin - diff;  // restore previous min
    }

    int top() {
        long long diff = st.top();
        return (diff < 0) ? (int)curMin : (int)(curMin + diff);
    }

    int getMin() { return (int)curMin; }
    bool empty() { return st.empty(); }
};

int main() {
    cout << "=== Min-Stack ===\n";
    MinStack ms;
    vector<int> ops = {5, 3, 7, 2, 8, 1};
    for (int x : ops) {
        ms.push(x);
        cout << "  push(" << x << ") → min = " << ms.getMin() << "\n";
    }
    cout << "After pops:\n";
    while (!ms.empty()) {
        cout << "  top=" << ms.top() << " min=" << ms.getMin() << " → pop\n";
        ms.pop();
    }

    cout << "\n=== Min-Stack (Space-Optimized) ===\n";
    MinStackOpt mso;
    for (int x : ops) { mso.push(x); cout << "  push(" << x << ") min=" << mso.getMin() << "\n"; }

    cout << "\n=== Max-Stack ===\n";
    MaxStack mx;
    for (int x : ops) {
        mx.push(x);
        cout << "  push(" << x << ") → max = " << mx.getMax() << "\n";
    }

    cout << "\n=== Combined Min-Max Stack ===\n";
    MinMaxStack mm;
    for (int x : ops) {
        mm.push(x);
        cout << "  push(" << x << ") min=" << mm.getMin() << " max=" << mm.getMax() << "\n";
    }

    cout << "\n=== Min-Stack (O(1) space diff trick) ===\n";
    MinStackDiff msd;
    for (int x : ops) { msd.push(x); cout << "  push(" << x << ") top=" << msd.top() << " min=" << msd.getMin() << "\n"; }
    msd.pop(); msd.pop();
    cout << "After 2 pops: top=" << msd.top() << " min=" << msd.getMin() << "\n";

    return 0;
}
