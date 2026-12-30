/*
 * String Sorting
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Given [3, 30, 34, 5, 9], form largest number: "9534330"
string largestNumber(vector<int>& nums) {
    vector<string> strs;
    for (int n : nums) strs.push_back(to_string(n));

    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;  // "9" + "30" = "930" > "30" + "9" = "309"
    });

    if (strs[0] == "0") return "0";  // edge case: all zeros

    string result;
    for (string& s : strs) result += s;
    return result;
}

int main() {
    {
        vector<string> words = {"banana", "apple", "cherry"};
        sort(words.begin(), words.end());
        // Result: {"apple", "banana", "cherry"}

        // Custom sort: by length, then lexicographic
        sort(words.begin(), words.end(), [](const string& a, const string& b) {
            if (a.size() != b.size()) return a.size() < b.size();
            return a < b;
        });
        cout << "\n";
    }
    vector<int> a = {3, 30, 34, 5, 9};
    assert(largestNumber(a) == "9534330");
    cout << "String Sorting: all checks passed\n";
    return 0;
}
