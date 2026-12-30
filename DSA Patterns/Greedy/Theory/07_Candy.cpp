/*
 * Candy Problem - Two-Pass Greedy
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int candy(vector<int>& ratings) {
    int n = ratings.size();
    vector<int> candies(n, 1);  // everyone gets at least 1

    // Left pass: if rating[i] > rating[i-1], give one more than left neighbor
    for (int i = 1; i < n; i++)
        if (ratings[i] > ratings[i - 1])
            candies[i] = candies[i - 1] + 1;

    // Right pass: if rating[i] > rating[i+1], ensure more than right neighbor
    for (int i = n - 2; i >= 0; i--)
        if (ratings[i] > ratings[i + 1])
            candies[i] = max(candies[i], candies[i + 1] + 1);

    return accumulate(candies.begin(), candies.end(), 0);
}
// ratings = [1,0,2] → [2,1,2] → total = 5
// ratings = [1,2,2] → [1,2,1] → total = 4

int main() {
    vector<int> a = {1, 0, 2}, b = {1, 2, 2};
    assert(candy(a) == 5 && candy(b) == 4);
    cout << "Candy Problem: all checks passed\n";
    return 0;
}
