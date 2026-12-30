/*
 * Boat Problem - Two Pointers Greedy
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int numRescueBoats(vector<int>& people, int limit) {
    sort(people.begin(), people.end());
    int lo = 0, hi = (int)people.size() - 1;
    int boats = 0;

    while (lo <= hi) {
        if (people[lo] + people[hi] <= limit)
            lo++;   // lightest person can pair with heaviest
        hi--;       // heaviest person always takes a boat
        boats++;
    }

    return boats;
}
// people=[1,2,2,3], limit=3 → 3 boats
// Sorted: [1,2,2,3]
// lo=0(1), hi=3(3). 1+3=4>3 → the 3 goes alone, hi-- → boats=1. hi=2.
// lo=0(1), hi=2(2). 1+2=3≤3 → lo++, hi-- → boats=2. lo=1, hi=1.
// lo=1(2), hi=1(2). same element → hi-- → boats=3. lo=1>hi=0.
// Answer: 3 ✅

int main() {
    vector<int> p = {3, 2, 2, 1}, q = {3, 5, 3, 4};
    assert(numRescueBoats(p, 3) == 3 && numRescueBoats(q, 5) == 4);
    cout << "Boat Problem: all checks passed\n";
    return 0;
}
