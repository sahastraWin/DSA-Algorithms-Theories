/*
=============================================================================
QUESTION:
    Implement a Stack from scratch demonstrating the LIFO (Last-In-First-Out)
    principle. Support: push(x), pop(), top(), isEmpty(), size().
    Apply it to:
    1. Reverse a string using stack
    2. Check if sequence of pushes and pops is valid
    3. Decode a run-length encoded string like "3[ab]" → "ababab"

INTUITION:
    LIFO means the LAST element pushed is the FIRST to come out.
    Think of a stack of plates — you always take the top plate first.

    IMPLEMENTATION:
      Use a vector as the underlying container.
      push(x)  → vector.push_back(x)     append to end (top)
      pop()    → vector.pop_back()        remove from end (top)
      top()    → vector.back()            peek at end

    REVERSE STRING:
      Push every character onto the stack.
      Pop them off one by one → they come out in reverse order.
      This works because LIFO reverses the insertion order.

    VALID PUSH-POP SEQUENCE:
      Simulate with a stack. Push numbers 1..n in order.
      For each value in the pop sequence: pop it when it reaches top.
      If stack is empty before popping the required value → invalid.

    DECODE STRING (e.g., "3[ab]"):
      When we see a digit: accumulate the repeat count.
      When we see '[': push current string and count onto stack, reset.
      When we see ']': pop count and prefix, append current string * count.
      When we see a letter: append to current string.
      Stack holds (prefix_string, repeat_count) pairs.

TC: push/pop/top → O(1) | Reverse → O(n) | Decode → O(n * max_k)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Custom stack using vector (0-indexed internally)
template<typename T>
struct Stack {
    vector<T> data;

    void push(T x)    { data.push_back(x); }
    void pop()        { data.pop_back(); }
    T    top()        { return data.back(); }
    bool isEmpty()    { return data.empty(); }
    int  size()       { return (int)data.size(); }
};

// 1. Reverse a string using stack
string reverseString(const string& s) {
    Stack<char> st;
    for (int i = 0; i < (int)s.size(); i++)
        st.push(s[i]);
    string result = "";
    while (!st.isEmpty()) {
        result += st.top();
        st.pop();
    }
    return result;
}

// 2. Check if a push-pop sequence is valid
// pushed = push order, popped = expected pop order
bool validateStackSequence(vector<int>& pushed, vector<int>& popped) {
    Stack<int> st;
    int j = 0;
    for (int i = 0; i < (int)pushed.size(); i++) {
        st.push(pushed[i]);
        // Pop as long as the top matches the next expected pop
        while (!st.isEmpty() && st.top() == popped[j]) {
            st.pop();
            j++;
        }
    }
    return st.isEmpty();
}

// 3. Decode run-length encoded string "3[ab]2[cd]" → "ababababcdcd"
string decodeString(const string& s) {
    Stack<string> strStack;
    Stack<int>    cntStack;
    string cur = "";
    int    num = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (isdigit(c)) {
            num = num * 10 + (c - '0');
        } else if (c == '[') {
            strStack.push(cur);
            cntStack.push(num);
            cur = "";
            num = 0;
        } else if (c == ']') {
            int    k      = cntStack.top(); cntStack.pop();
            string prefix = strStack.top(); strStack.pop();
            string repeated = "";
            for (int j = 0; j < k; j++) repeated += cur;
            cur = prefix + repeated;
        } else {
            cur += c;
        }
    }
    return cur;
}

int main() {
    // Basic LIFO demo
    cout << "=== LIFO Stack Demo ===\n";
    Stack<int> st;
    for (int i = 1; i <= 5; i++) { st.push(i); cout << "push(" << i << ")\n"; }
    cout << "top = " << st.top() << "\n";
    while (!st.isEmpty()) { cout << "pop → " << st.top() << "\n"; st.pop(); }

    // Reverse string
    cout << "\n=== Reverse String ===\n";
    string s = "Hello, World!";
    cout << "  Original : " << s << "\n";
    cout << "  Reversed : " << reverseString(s) << "\n";

    // Validate push-pop sequence
    cout << "\n=== Validate Push-Pop Sequence ===\n";
    vector<int> pushed = {1, 2, 3, 4, 5};
    vector<int> popped1 = {4, 5, 3, 2, 1};
    vector<int> popped2 = {4, 3, 5, 1, 2};
    cout << "  Popped [4,5,3,2,1]: " << (validateStackSequence(pushed, popped1) ? "VALID" : "INVALID") << "\n";
    cout << "  Popped [4,3,5,1,2]: " << (validateStackSequence(pushed, popped2) ? "VALID" : "INVALID") << "\n";

    // Decode string
    cout << "\n=== Decode Encoded String ===\n";
    cout << "  \"3[ab]\"         → " << decodeString("3[ab]") << "\n";
    cout << "  \"2[bc3[de]]\"    → " << decodeString("2[bc3[de]]") << "\n";
    cout << "  \"3[a]2[bc]\"     → " << decodeString("3[a]2[bc]") << "\n";

    return 0;
}
