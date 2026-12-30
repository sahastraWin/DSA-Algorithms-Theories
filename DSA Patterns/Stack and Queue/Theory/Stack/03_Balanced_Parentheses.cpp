/*
 * Balanced Parentheses - The Canonical Stack Problem
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isValid(string s) {
    stack<char> st;

    for (char c : s) {
        // Opening bracket — push onto stack
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        }
        // Closing bracket — must match top of stack
        else {
            if (st.empty()) return false;  // nothing to match

            char top = st.top();
            st.pop();

            if (c == ')' && top != '(') return false;
            if (c == ']' && top != '[') return false;
            if (c == '}' && top != '{') return false;
        }
    }

    return st.empty();  // stack must be empty — all opened brackets closed
}

int main() {
    assert(isValid("()[]{}") && isValid("{[()]}") && !isValid("(]") && !isValid("((") && !isValid("]"));
    cout << "Balanced Parentheses: all checks passed\n";
    return 0;
}
