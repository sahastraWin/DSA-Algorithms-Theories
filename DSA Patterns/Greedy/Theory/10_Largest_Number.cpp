/*
 * Largest Number - Custom Comparator Greedy
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

string largestNumber(vector<int>& nums) {
    vector<string> strs;
    for (int n : nums) strs.push_back(to_string(n));

    // Greedy comparator: a before b if a+b > b+a (as strings)
    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;
    });

    // Edge case: all zeros
    if (strs[0] == "0") return "0";

    string result = "";
    for (string& s : strs) result += s;
    return result;
}
// [3,30,34,5,9] → "9534330"
// Why: "9">"5">"34">"3">"30" using the comparator
// Compare "3" vs "30": "330" > "303" → "3" goes first ✅

int main() {
    vector<int> a = {3, 30, 34, 5, 9}, z = {0, 0};
    assert(largestNumber(a) == "9534330" && largestNumber(z) == "0");
    cout << "Largest Number: all checks passed\n";
    return 0;
}
