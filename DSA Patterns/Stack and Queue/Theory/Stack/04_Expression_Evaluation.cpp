/*
 * Expression Evaluation
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int evalPostfix(string expr) {
    stack<int> st;

    // Assume tokens are space-separated
    // "3 4 2 * +" → 3 + (4 * 2) = 11
    istringstream iss(expr);
    string token;

    while (iss >> token) {
        if (isdigit(token[0]) || (token.size() > 1)) {
            st.push(stoi(token));       // operand — push
        } else {
            int b = st.top(); st.pop(); // second operand
            int a = st.top(); st.pop(); // first operand
            // ORDER MATTERS: a op b, not b op a
            if (token == "+") st.push(a + b);
            if (token == "-") st.push(a - b);
            if (token == "*") st.push(a * b);
            if (token == "/") st.push(a / b);
        }
    }

    return st.top();
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^')              return 3;
    return 0;
}

string infixToPostfix(string expr) {
    stack<char> ops;
    string output = "";

    for (char c : expr) {
        if (isalnum(c)) {
            output += c;           // operand — goes directly to output
        }
        else if (c == '(') {
            ops.push(c);           // push left paren
        }
        else if (c == ')') {
            // Pop until matching left paren
            while (!ops.empty() && ops.top() != '(') {
                output += ops.top();
                ops.pop();
            }
            ops.pop();             // discard the '('
        }
        else {
            // Operator — pop higher/equal precedence operators first
            while (!ops.empty()
                   && ops.top() != '('
                   && precedence(ops.top()) >= precedence(c)) {
                output += ops.top();
                ops.pop();
            }
            ops.push(c);
        }
    }

    // Pop remaining operators
    while (!ops.empty()) {
        output += ops.top();
        ops.pop();
    }

    return output;
}
// "A+B*C-D" → "ABC*+D-"

int main() {
    assert(evalPostfix("3 4 2 * +") == 11);
    assert(infixToPostfix("A+B*C-D") == "ABC*+D-");
    assert(infixToPostfix("(A+B)*C") == "AB+C*");
    cout << "Expression Evaluation: all checks passed\n";
    return 0;
}
