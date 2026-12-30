/*
 * Letter Combinations of Phone Number
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(string& digits, int idx, string& current,
               vector<string>& result, vector<string>& phoneMap) {
    if (idx == (int)digits.size()) {
        result.push_back(current);
        return;
    }

    string letters = phoneMap[digits[idx] - '0'];
    for (char c : letters) {
        current += c;                                    // MAKE
        backtrack(digits, idx + 1, current, result, phoneMap);
// RECURSE
        current.pop_back();                              // UNDO
    }
}

vector<string> letterCombinations(string digits) {
    if (digits.empty()) return {};

    vector<string> phoneMap = {
        "", "", "abc", "def", "ghi", "jkl",
        "mno", "pqrs", "tuv", "wxyz"
    };

    vector<string> result;
    string current = "";
    backtrack(digits, 0, current, result, phoneMap);
    return result;
}
// digits="23" → ["ad","ae","af","bd","be","bf","cd","ce","cf"]

int main() {
    assert(letterCombinations("23").size() == 9 && letterCombinations("").empty());
    cout << "Letter Combinations of Phone Number: all checks passed\n";
    return 0;
}
