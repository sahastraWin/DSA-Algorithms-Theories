/*
 * Min Stack - Design Problem
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

namespace two_stacks {

struct MinStack {
    stack<int> main;   // regular stack
    stack<int> minSt;  // tracks minimum at each level

    void push(int val) {
        main.push(val);
        if (minSt.empty() || val <= minSt.top())
            minSt.push(val);  // new minimum (or tie)
        else
            minSt.push(minSt.top());  // current min persists
    }

    void pop() {
        main.pop();
        minSt.pop();
    }

    int top() { return main.top(); }

    int getMin() { return minSt.top(); }
};

}  // namespace two_stacks

namespace encoded {

struct MinStack {
    stack<long long> st;
    long long minVal;

    void push(int val) {
        if (st.empty()) {
            st.push(0LL);
            minVal = val;
        } else {
            // Store (val - minVal): if negative, val is new minimum
            st.push((long long)val - minVal);
            if (val < minVal) minVal = val;
        }
    }

    void pop() {
        long long top = st.top(); st.pop();
        // If top < 0, it means the popped element WAS the min
        // Restore previous min: minVal = minVal - top
        if (top < 0) minVal = minVal - top;
    }

    int top() {
        long long top = st.top();
        // If top < 0, current top IS the minVal
        return top < 0 ? (int)minVal : (int)(top + minVal);
    }

    int getMin() { return (int)minVal; }
};

}  // namespace encoded

int main() {
    two_stacks::MinStack a;
    encoded::MinStack b;
    for (int x : {5, 3, 7, 3}) { a.push(x); b.push(x); }
    assert(a.getMin() == 3 && b.getMin() == 3);
    a.pop(); b.pop(); a.pop(); b.pop(); a.pop(); b.pop();
    assert(a.getMin() == 5 && b.getMin() == 5 && b.top() == 5);
    cout << "Min Stack: all checks passed\n";
    return 0;
}
