/*
 * Stack Problems - Classic Catalog
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> dailyTemperatures(vector<int>& temp) {
    int n = temp.size();
    vector<int> result(n, 0);
    stack<int> st;  // indices

    for (int i = 0; i < n; i++) {
        while (!st.empty() && temp[i] > temp[st.top()]) {
            int idx = st.top(); st.pop();
            result[idx] = i - idx;  // days until warmer
        }
        st.push(i);
    }

    return result;
}
// temp = [73, 74, 75, 71, 69, 72, 76, 73]
// res  = [1,   1,  4,  2,  1,  1,  0,  0]

string removeKdigits(string num, int k) {
    stack<char> st;

    for (char c : num) {
        // If current digit is smaller than top, pop (remove larger digit)
        while (k > 0 && !st.empty() && st.top() > c) {
            st.pop();
            k--;
        }
        st.push(c);
    }

    // If still have removals left, remove from end (largest remaining)
    while (k > 0) {
        st.pop();
        k--;
    }

    // Build result from stack (bottom to top)
    string result = "";
    while (!st.empty()) {
        result += st.top();
        st.pop();
    }
    reverse(result.begin(), result.end());

    // Remove leading zeros
    int start = 0;
    while (start < (int)result.size() - 1 && result[start] == '0')
        start++;

    return result.substr(start);
}
// "1432219", k=3 → "1219"

vector<int> asteroidCollision(vector<int>& asteroids) {
    stack<int> st;

    for (int a : asteroids) {
        bool destroyed = false;

        // Collision: positive asteroid on stack, negative incoming
        while (!st.empty() && a < 0 && st.top() > 0) {
            if (st.top() < -a) {
                st.pop();   // stack asteroid destroyed, continue
                continue;
            } else if (st.top() == -a) {
                st.pop();   // both destroyed
            }
            // st.top() > -a → incoming asteroid destroyed
            destroyed = true;
            break;
        }

        if (!destroyed) st.push(a);
    }

    vector<int> result;
    while (!st.empty()) {
        result.push_back(st.top());
        st.pop();
    }
    reverse(result.begin(), result.end());
    return result;
}
// [5, 10, -5] → [5, 10]  (10 survives, destroys -5)
// [8, -8]     → []        (both destroy each other)
// [-2, -1, 1, 2] → [-2,-1,1,2] (no collision — left-moving never hit right-moving)

int scoreOfParentheses(string s) {
    stack<int> st;
    st.push(0);  // current score at this level

    for (char c : s) {
        if (c == '(') {
            st.push(0);  // start new level
        } else {
            int inner = st.top(); st.pop();
            int outer = st.top(); st.pop();
            st.push(outer + max(2 * inner, 1));
            // "()" → max(2*0, 1) = 1
            // "(X)" → max(2*X, 1) = 2*X  (for non-empty X)
        }
    }

    return st.top();
}
// "()" → 1
// "(())" → 2
// "()()" → 2
// "(()(()))" → 6

vector<int> stockSpan(vector<int>& prices) {
    int n = prices.size();
    vector<int> span(n);
    stack<int> st;  // indices

    for (int i = 0; i < n; i++) {
        // Pop all days with price ≤ prices[i]
        while (!st.empty() && prices[st.top()] <= prices[i])
            st.pop();

        // Span = distance from previous greater price day (or beginning)
        span[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    return span;
}
// prices = [100, 80, 60, 70, 60, 75, 85]
// span   = [1,   1,  1,  2,  1,  4,  6]

string decodeString(string s) {
    stack<int> countSt;
    stack<string> strSt;
    string curr = "";
    int k = 0;

    for (char c : s) {
        if (isdigit(c)) {
            k = k * 10 + (c - '0');  // multi-digit numbers
        } else if (c == '[') {
            countSt.push(k);   // save current count
            strSt.push(curr);  // save current string
            k = 0;
            curr = "";
        } else if (c == ']') {
            int times = countSt.top(); countSt.pop();
            string prev = strSt.top(); strSt.pop();
            string repeated = "";
            for (int i = 0; i < times; i++) repeated += curr;
            curr = prev + repeated;
        } else {
            curr += c;
        }
    }

    return curr;
}
// "3[a2[c]]" → "accaccacc"
// "2[abc]3[cd]ef" → "abcabccdcdcdef"

int main() {
    vector<int> t = {73, 74, 75, 71, 69, 72, 76, 73}, as = {5, 10, -5}, as2 = {8, -8}, p = {100, 80, 60, 70, 60, 75, 85};
    assert((dailyTemperatures(t) == vector<int>{1, 1, 4, 2, 1, 1, 0, 0}));
    assert(removeKdigits("1432219", 3) == "1219");
    assert((asteroidCollision(as) == vector<int>{5, 10}) && asteroidCollision(as2).empty());
    assert(scoreOfParentheses("(()(()))") == 6);
    assert((stockSpan(p) == vector<int>{1, 1, 1, 2, 1, 4, 6}));
    assert(decodeString("3[a2[c]]") == "accaccacc");
    cout << "Stack Problems: all checks passed\n";
    return 0;
}
