/*
 * Stack Implementations in C++
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

namespace array_based {

struct Stack {
    int arr[100005];
    int topIdx = -1;

    void push(int x) {
        if (topIdx == 100004) return;  // stack overflow
        arr[++topIdx] = x;
    }

    void pop() {
        if (topIdx == -1) return;      // stack underflow
        topIdx--;
    }

    int top() {
        return arr[topIdx];
    }

    bool empty() {
        return topIdx == -1;
    }

    int size() {
        return topIdx + 1;
    }
};

}  // namespace array_based

namespace list_based {

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

struct Stack {
    Node* topNode = nullptr;
    int sz = 0;

    void push(int x) {
        Node* newNode = new Node(x);
        newNode->next = topNode;
        topNode = newNode;
        sz++;
    }

    void pop() {
        if (!topNode) return;
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
        sz--;
    }

    int top() {
        return topNode->data;
    }

    bool empty() {
        return topNode == nullptr;
    }

    int size() { return sz; }
};

}  // namespace list_based

int main() {
    {
        stack<int> st;

        // Push
        st.push(10);
        st.push(20);
        st.push(30);

        // Access top — does NOT remove
        int topVal = st.top();   // 30

        // Pop — removes top, returns void (NOT the value)
        st.pop();                // removes 30

        // Check if empty
        st.empty();              // false

        // Size
        st.size();               // 2

        // ⚠ NEVER call top() or pop() on empty stack — undefined behavior!
        if (!st.empty()) {
            cout << st.top();
            st.pop();
        }
        cout << "\n";
    }
    {
        vector<int> st;

        // Push
        st.push_back(10);
        st.push_back(20);
        st.push_back(30);

        // Top
        st.back();               // 30

        // Pop
        st.pop_back();           // removes 30

        // Empty
        st.empty();              // false

        // Size
        st.size();               // 2

        // Access bottom (unlike std::stack!)
        st[0];                   // 10 — first pushed element

        // Iterate (bottom to top)
        for (int x : st)
            cout << x << " ";    // 10 20
        cout << "\n";
    }
    array_based::Stack a;
    a.push(1); a.push(2);
    assert(a.top() == 2 && a.size() == 2);
    a.pop();
    assert(a.top() == 1);
    list_based::Stack l;
    l.push(1); l.push(2); l.pop();
    assert(l.top() == 1 && l.size() == 1);
    cout << "Stack Implementations in C++: all checks passed\n";
    return 0;
}
