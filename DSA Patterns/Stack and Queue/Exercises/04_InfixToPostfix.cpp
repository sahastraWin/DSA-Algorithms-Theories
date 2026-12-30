/*
=============================================================================
QUESTION:
    Convert an infix mathematical expression (standard notation with brackets)
    to postfix (Reverse Polish Notation) using the Shunting-Yard algorithm.
    Also implement infix → prefix conversion.
    e.g., "a+b*c" → "abc*+"
          "a*(b+c)-d/e" → "abc+*de/-"

INTUITION:
    SHUNTING-YARD ALGORITHM (by Dijkstra):
      Use an OPERATOR STACK and an OUTPUT queue.
      Process tokens left to right:

      OPERAND (letter/number):
        → Add directly to OUTPUT.

      OPERATOR (+, -, *, /, ^):
        → Pop operators from stack to output WHILE:
            stack top is an operator AND
            (top has higher precedence than current, OR
             same precedence AND current is left-associative)
        → Then PUSH current operator onto stack.

      LEFT PARENTHESIS '(':
        → PUSH onto stack (acts as a barrier).

      RIGHT PARENTHESIS ')':
        → Pop operators to output UNTIL '(' is found.
        → DISCARD the '(' (don't send to output).

      END of input:
        → Pop ALL remaining operators from stack to output.

    WHY THIS WORKS:
      Operator stack holds operators not yet placed (waiting for their
      right operand). When a higher-precedence operator arrives, the current
      operator must wait. When lower-precedence arrives, the current can go.
      Parentheses create a "fence" that blocks early pops.

    PRECEDENCE:
      + - : 1   * / : 2   ^ : 3 (right-associative)

    INFIX → PREFIX:
      Reverse the infix, swap '(' ↔ ')', convert to postfix, reverse output.

TC: O(n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^')              return 3;
    return 0;
}

bool isRightAssoc(char op) { return op == '^'; }

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

// Infix → Postfix (Shunting-Yard)
// Handles multi-char tokens via space-separated input for clarity
// Works char-by-char for single-char operands
string infixToPostfix(const string& expr) {
    stack<char> ops;
    string output = "";

    for (int i = 0; i < (int)expr.size(); i++) {
        char c = expr[i];
        if (c == ' ') continue;

        if (isalnum(c)) {
            // Operand: goes straight to output
            output += c;
            output += ' ';
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            // Pop until matching '('
            while (!ops.empty() && ops.top() != '(') {
                output += ops.top(); output += ' ';
                ops.pop();
            }
            if (!ops.empty()) ops.pop();   // discard '('
        } else if (isOperator(c)) {
            // Pop higher/equal-precedence (except for right-assoc '^')
            while (!ops.empty() && ops.top() != '(' &&
                   (precedence(ops.top()) > precedence(c) ||
                    (precedence(ops.top()) == precedence(c) && !isRightAssoc(c)))) {
                output += ops.top(); output += ' ';
                ops.pop();
            }
            ops.push(c);
        }
    }

    // Remaining operators
    while (!ops.empty()) {
        output += ops.top(); output += ' ';
        ops.pop();
    }

    // Remove trailing space
    if (!output.empty() && output.back() == ' ')
        output.pop_back();
    return output;
}

// Infix → Prefix
// Strategy: reverse input, swap ( and ), apply shunting-yard, reverse output
string infixToPrefix(const string& expr) {
    string rev = expr;
    reverse(rev.begin(), rev.end());

    // Swap parentheses
    for (int i = 0; i < (int)rev.size(); i++) {
        if      (rev[i] == '(') rev[i] = ')';
        else if (rev[i] == ')') rev[i] = '(';
    }

    // Treat ^ as right-assoc → swap to left-assoc for reversed expression
    string postfixOfReversed = infixToPostfix(rev);

    // Reverse the postfix result to get prefix
    // Reverse token-by-token (not character-by-character)
    vector<string> tokens;
    stringstream ss(postfixOfReversed);
    string tok;
    while (ss >> tok) tokens.push_back(tok);
    reverse(tokens.begin(), tokens.end());

    string prefix = "";
    for (int i = 0; i < (int)tokens.size(); i++) {
        if (i) prefix += ' ';
        prefix += tokens[i];
    }
    return prefix;
}

// Evaluate postfix to verify correctness (single-digit operands)
int evalPostfixChar(const string& pf) {
    stack<int> st;
    stringstream ss(pf);
    string tok;
    while (ss >> tok) {
        if (isOperator(tok[0]) && tok.size() == 1) {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            if      (tok[0] == '+') st.push(a + b);
            else if (tok[0] == '-') st.push(a - b);
            else if (tok[0] == '*') st.push(a * b);
            else if (tok[0] == '/') st.push(a / b);
            else st.push((int)pow(a, b));
        } else {
            st.push(tok[0] - '0');
        }
    }
    return st.top();
}

int main() {
    cout << "=== Infix to Postfix (Shunting-Yard) ===\n";
    vector<pair<string,string>> cases = {
        {"a+b*c",              "abc*+"},
        {"a*(b+c)-d/e",       "abc+*de/-"},
        {"a+b*(c^d-e)^(f+g)", "abcd^e-fg+^*+"},
        {"3+4*2",             "342*+"},
        {"2^3^2",             "232^^"}   // right-assoc: 2^(3^2)=2^9=512
    };
    for (auto& [expr, expected] : cases) {
        string pf = infixToPostfix(expr);
        cout << "  \"" << expr << "\"\n";
        cout << "    Postfix  : " << pf << "\n";
        cout << "    Expected : " << expected << "\n";
    }

    cout << "\n=== Infix to Prefix ===\n";
    vector<string> exprs = {"a+b*c", "a*(b+c)-d/e", "3+4*2"};
    for (const string& e : exprs) {
        cout << "  \"" << e << "\" → prefix: " << infixToPrefix(e) << "\n";
    }

    cout << "\n=== Verify with Numeric Evaluation ===\n";
    string infix = "3+4*2";
    string pf    = infixToPostfix(infix);
    cout << "  \"" << infix << "\" → postfix: " << pf << " → " << evalPostfixChar(pf) << "\n"; // 11

    return 0;
}
