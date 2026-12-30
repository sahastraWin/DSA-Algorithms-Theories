/*
 * Remove K Digits - Monotonic Stack Greedy
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

string removeKdigits(string num, int k) {
    vector<char> st;  // acts as stack

    for (char c : num) {
        // Remove digits from stack that are larger than current digit
        while (k > 0 && !st.empty() && st.back() > c) {
            st.pop_back();
            k--;
        }
        st.push_back(c);
    }

    // If k removals still remain, remove from end (largest at end of monotonic stack)
    while (k > 0) {
        st.pop_back();
        k--;
    }

    // Remove leading zeros
    string result = "";
    bool leadingZero = true;
    for (char c : st) {
        if (leadingZero && c == '0') continue;
        leadingZero = false;
        result += c;
    }

    return result.empty() ? "0" : result;
}
// num="1432219", k=3 → "1219"
// num="10200", k=1 → "200" → "200" (after removing leading zeros → "200")
// num="10", k=2 → "0"

int main() {
    assert(removeKdigits("1432219", 3) == "1219");
    assert(removeKdigits("10200", 1) == "200" && removeKdigits("10", 2) == "0");
    cout << "Remove K Digits: all checks passed\n";
    return 0;
}
