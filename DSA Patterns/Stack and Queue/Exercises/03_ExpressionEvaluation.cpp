/*
=============================================================================
QUESTION:
    Evaluate mathematical expressions:
    1. Postfix (RPN) expression: "3 4 + 2 *" → 14
    2. Prefix expression: "* + 3 4 2" → 14
    3. Basic calculator with +, -, * operators and parentheses

INTUITION:
    POSTFIX EVALUATION (easiest):
      Use a single OPERAND STACK.
      Scan left to right:
        Number  → PUSH onto stack.
        Operator → POP two operands (b = pop, a = pop), compute a op b, PUSH result.
      Final answer = stack.top().

      Why b then a? Because a was pushed before b, so a is below b.
      "3 4 -" means 3 - 4, not 4 - 3. So: b = pop() = 4, a = pop() = 3 → a - b = -1.

    PREFIX EVALUATION:
      Scan RIGHT TO LEFT.
      Number  → PUSH.
      Operator → POP two operands (a = pop, b = pop), compute a op b, PUSH.
      Here the first pop is the left operand (correct order for prefix).

    BASIC CALCULATOR with parentheses:
      Maintain: result (running sum), sign (current sign), and a STACK.
      '('  → push current result and sign onto stack, reset result = 0, sign = 1.
      ')'  → result = stack.pop() * result + stack.pop() (apply outer sign and prefix).
      digit → accumulate number.
      '+'/'-' → add current number with sign to result, update sign.
      Key insight: parentheses reset the scope; the stack remembers what was outside.

TC: Postfix/Prefix → O(n) | Basic Calculator → O(n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 1. Evaluate Postfix (RPN) expression
// Tokens separated by spaces, e.g., "3 4 + 2 * 7 -"
long long evalPostfix(const string& expr) {
    stack<long long> st;
    stringstream ss(expr);
    string token;

    while (ss >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            long long b = st.top(); st.pop();
            long long a = st.top(); st.pop();
            if      (token == "+") st.push(a + b);
            else if (token == "-") st.push(a - b);
            else if (token == "*") st.push(a * b);
            else                   st.push(a / b);
        } else {
            st.push(stoll(token));
        }
    }
    return st.top();
}

// 2. Evaluate Prefix expression
// e.g., "* + 3 4 2" → (3+4)*2 = 14
long long evalPrefix(const string& expr) {
    stack<long long> st;
    vector<string> tokens;
    stringstream ss(expr);
    string token;
    while (ss >> token) tokens.push_back(token);

    // Scan right to left
    for (int i = (int)tokens.size() - 1; i >= 0; i--) {
        const string& t = tokens[i];
        if (t == "+" || t == "-" || t == "*" || t == "/") {
            long long a = st.top(); st.pop();
            long long b = st.top(); st.pop();
            if      (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else               st.push(a / b);
        } else {
            st.push(stoll(t));
        }
    }
    return st.top();
}

// 3. Basic Calculator I (+ - and parentheses, no *)
// e.g., "(1+(4+5+2)-3)+(6+8)" → 23
int basicCalc(const string& s) {
    stack<int> st;
    int result = 0, sign = 1, num = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (isdigit(c)) {
            num = num * 10 + (c - '0');
        } else if (c == '+') {
            result += sign * num;
            num = 0; sign = 1;
        } else if (c == '-') {
            result += sign * num;
            num = 0; sign = -1;
        } else if (c == '(') {
            st.push(result);   // save current result
            st.push(sign);     // save sign before '('
            result = 0;
            sign = 1;
        } else if (c == ')') {
            result += sign * num;
            num = 0;
            result *= st.top(); st.pop();   // apply sign before '('
            result += st.top(); st.pop();   // add outer result
        }
    }
    result += sign * num;
    return result;
}

// 4. Basic Calculator II (+ - * / no parentheses)
int basicCalcII(const string& s) {
    stack<int> st;
    int num = 0;
    char op = '+';

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (isdigit(c)) {
            num = num * 10 + (c - '0');
        }
        if ((!isdigit(c) && c != ' ') || i == (int)s.size() - 1) {
            if      (op == '+') st.push(num);
            else if (op == '-') st.push(-num);
            else if (op == '*') { int t = st.top(); st.pop(); st.push(t * num); }
            else                { int t = st.top(); st.pop(); st.push(t / num); }
            op = c;
            num = 0;
        }
    }

    int result = 0;
    while (!st.empty()) { result += st.top(); st.pop(); }
    return result;
}

int main() {
    cout << "=== Postfix (RPN) Evaluation ===\n";
    cout << "  \"3 4 +\" = " << evalPostfix("3 4 +") << "\n";           // 7
    cout << "  \"3 4 + 2 *\" = " << evalPostfix("3 4 + 2 *") << "\n";   // 14
    cout << "  \"5 1 2 + 4 * + 3 -\" = " << evalPostfix("5 1 2 + 4 * + 3 -") << "\n"; // 14

    cout << "\n=== Prefix Evaluation ===\n";
    cout << "  \"+ 3 4\" = " << evalPrefix("+ 3 4") << "\n";            // 7
    cout << "  \"* + 3 4 2\" = " << evalPrefix("* + 3 4 2") << "\n";    // 14
    cout << "  \"- + 5 * 1 2 4 3\" = " << evalPrefix("- + 5 * 1 2 4 3") << "\n"; // wait: 5+1*2=7, 7-4=... let's trace

    cout << "\n=== Basic Calculator I (with parentheses) ===\n";
    cout << "  \"1 + 1\" = " << basicCalc("1 + 1") << "\n";                     // 2
    cout << "  \" 2-1 + 2 \" = " << basicCalc(" 2-1 + 2 ") << "\n";           // 3
    cout << "  \"(1+(4+5+2)-3)+(6+8)\" = " << basicCalc("(1+(4+5+2)-3)+(6+8)") << "\n"; // 23

    cout << "\n=== Basic Calculator II (no parentheses) ===\n";
    cout << "  \"3+2*2\" = " << basicCalcII("3+2*2") << "\n";           // 7
    cout << "  \" 3/2 \" = " << basicCalcII(" 3/2 ") << "\n";          // 1
    cout << "  \" 3+5 / 2 \" = " << basicCalcII(" 3+5 / 2 ") << "\n"; // 5

    return 0;
}
