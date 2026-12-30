/*
 * Problem: Given a list of non-negative integers,
 * arrange them to form the largest possible number.
 *
 * Input:
 * N = 4
 * nums = [3, 30, 34, 5, 9]
 *
 * Output: "9534330"
 *
 * Intuition:
 * - EXCHANGE ARGUMENT (core of greedy correctness proof):
 *   For any two numbers A and B, which should come first?
 *   Compare AB vs BA (concatenation as strings)
 *   If AB > BA → A should come before B
 * - This comparison defines a TOTAL ORDERING
 * - Sorting by this custom comparator gives the optimal arrangement
 *
 * PROOF by exchange argument:
 *   Suppose in optimal solution, B comes before A but AB > BA
 *   Swap A and B → number increases → contradiction
 *   So A must come before B → our comparator is correct
 *
 * EDGE CASE: All zeros → output "0" not "000...0"
 *
 * TC: O(N log N * K) where K = average digits (comparator cost)
 * SC: O(N * K) for string conversion
 */

#include <bits/stdc++.h>
using namespace std;

string largestNumber(vector<int>& nums) {
    vector<string> strs;
    for (int x : nums) strs.push_back(to_string(x));

    // EXCHANGE ARGUMENT: compare AB vs BA
    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;  // prefer arrangement that gives larger number
    });

    // Edge case: all zeros
    if (strs[0] == "0") return "0";

    string result = "";
    for (auto& s : strs) result += s;
    return result;
}

int main() {
    int n; cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << largestNumber(nums) << "\n";

    /*
     * TC: O(N log N * K) where K = max digits in a number
     * SC: O(N * K)
     */
}
