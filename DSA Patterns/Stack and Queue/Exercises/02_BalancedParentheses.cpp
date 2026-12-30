/*
=============================================================================
QUESTION:
    Given a string containing characters '(', ')', '{', '}', '[', ']',
    determine if the brackets are balanced (every open bracket has a
    corresponding close bracket in the correct order).
    Also solve:
    1. Minimum additions to make parentheses valid
    2. Minimum removals to make parentheses valid
    3. Score of parentheses (LeetCode 856)

INTUITION:
    BALANCED PARENTHESES:
      Use a stack. For every character:
        Open bracket ('(', '{', '[') → PUSH it.
        Close bracket (')', '}', ']') → CHECK if stack top is the matching open.
          If yes: POP (matched pair).
          If no or stack empty: INVALID.
      After scanning: valid only if stack is EMPTY (all matched).

    WHY STACK WORKS:
      The most recently opened bracket must be closed first (LIFO!).
      Stack naturally enforces this nesting order.

    MINIMUM ADDITIONS TO MAKE VALID:
      At the end, stack holds all unmatched open brackets.
      We need `stack.size()` closing brackets for them.
      During scan, if a close bracket has no matching open: we need 1 open added.
      Answer = unmatched_opens + unmatched_closes.

    MINIMUM REMOVALS:
      Same as additions — the count of unmatched brackets is what we remove.

    SCORE OF PARENTHESES:
      "()" scores 1. "AB" scores A+B. "(A)" scores 2*A.
      Use a stack of integers to accumulate scores:
        '(' → push 0 (placeholder)
        ')' → pop top:
          If top == 0: this is "()" → score = 1, add to new top (or result)
          Else: score = 2 * top, add to new top (or result)

TC: All operations → O(n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 1. Check if brackets are balanced
bool isBalanced(const string& s) {
    stack<char> st;
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if (c == ')' && top != '(') return false;
            if (c == '}' && top != '{') return false;
            if (c == ']' && top != '[') return false;
        }
    }
    return st.empty();
}

// 2. Minimum number of characters to add to make valid
// Only for '(' and ')' strings
int minAddToMakeValid(const string& s) {
    int open = 0, close = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            open++;
        } else {
            if (open > 0) open--;   // matched a '('
            else close++;           // unmatched ')': need a '(' added
        }
    }
    return open + close;   // open = unmatched '(', close = unmatched ')'
}

// 3. Minimum removals to make valid (same count as additions)
int minRemoveToMakeValid(string s) {
    stack<int> st;  // stores indices of unmatched '('
    vector<bool> remove(s.size(), false);

    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            st.push(i);
        } else if (s[i] == ')') {
            if (!st.empty()) st.pop();  // matched
            else remove[i] = true;       // unmatched ')'
        }
    }
    // Remaining in stack = unmatched '('
    while (!st.empty()) { remove[st.top()] = true; st.pop(); }

    string result = "";
    for (int i = 0; i < (int)s.size(); i++)
        if (!remove[i]) result += s[i];
    return (int)s.size() - (int)result.size();
}

// 4. Score of parentheses
// "()" = 1, "(A)" = 2*A, "AB" = A+B
int scoreOfParentheses(const string& s) {
    stack<int> st;
    st.push(0);   // base score at bottom

    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            st.push(0);           // new scope
        } else {
            int top = st.top(); st.pop();
            int val = (top == 0) ? 1 : 2 * top;   // "()" = 1, "(A)" = 2*A
            st.top() += val;      // add to enclosing scope
        }
    }
    return st.top();
}

// 5. Longest valid parentheses substring
int longestValidParentheses(const string& s) {
    stack<int> st;
    st.push(-1);   // boundary sentinel
    int maxLen = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            st.push(i);
        } else {
            st.pop();
            if (st.empty()) st.push(i);   // new boundary
            else maxLen = max(maxLen, i - st.top());
        }
    }
    return maxLen;
}

int main() {
    cout << "=== Balanced Parentheses ===\n";
    vector<string> tests = {"()", "()[]{}", "(]", "([)]", "{[]}", "", "((("};
    for (const string& t : tests)
        cout << "  \"" << t << "\" → " << (isBalanced(t) ? "VALID" : "INVALID") << "\n";

    cout << "\n=== Min Additions to Make Valid ===\n";
    vector<string> add_tests = {"())", "((("};
    for (const string& t : add_tests)
        cout << "  \"" << t << "\" → " << minAddToMakeValid(t) << " additions\n";

    cout << "\n=== Min Removals to Make Valid ===\n";
    vector<string> rem_tests = {"lee(t(c)o)de)", "a)b(c)d", "))(("};
    for (const string& t : rem_tests)
        cout << "  \"" << t << "\" → " << minRemoveToMakeValid(t) << " removals\n";

    cout << "\n=== Score of Parentheses ===\n";
    vector<string> score_tests = {"()", "(())", "(()(()))"};
    for (const string& t : score_tests)
        cout << "  \"" << t << "\" → score = " << scoreOfParentheses(t) << "\n";
    // Expected: 1, 2, 6

    cout << "\n=== Longest Valid Parentheses ===\n";
    vector<string> lv_tests = {"(()", ")()())", ""};
    for (const string& t : lv_tests)
        cout << "  \"" << t << "\" → length = " << longestValidParentheses(t) << "\n";
    // Expected: 2, 4, 0

    return 0;
}
