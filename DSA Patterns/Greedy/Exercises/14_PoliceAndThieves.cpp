/*
=============================================================================
        GREEDY PATTERN 14: POLICE AND THIEVES
=============================================================================
INTUITION:
  Given positions of police officers and thieves on a number line,
  and a capture distance k: each officer can catch at most one thief
  within distance k. Maximize the number of captures.

  GREEDY CHOICE: use TWO POINTERS on sorted arrays.
  For each officer (left to right), try to catch the EARLIEST (leftmost)
  uncaught thief within distance k.

  WHY LEFTMOST THIEF FIRST?
    If officer O can catch thief T (first available), we should use O for T.
    Skipping T wastes it — it might be out of range for all remaining officers.

  ALGORITHM:
    Sort both arrays.
    Two pointers i (police), j (thieves):
      If |police[i] - thief[j]| <= k -> match! Advance both.
      If thief too far left -> advance j.
      If thief too far right -> advance i.

  TC: O(n log n) — sort; O(n) two-pointer scan
  SC: O(1) extra
*/

#include <bits/stdc++.h>
using namespace std;

int policeAndThieves(vector<int>& police, vector<int>& thieves, int k) {
    sort(police.begin(), police.end());
    sort(thieves.begin(), thieves.end());

    int i = 0, j = 0, captures = 0;
    while (i < (int)police.size() && j < (int)thieves.size()) {
        if (abs(police[i] - thieves[j]) <= k) {
            captures++;
            i++; j++;
        } else if (police[i] < thieves[j]) {
            i++; // officer too far left
        } else {
            j++; // thief too far left
        }
    }
    return captures;
}

int main() {
    vector<int> police  = {1, 4, 10};
    vector<int> thieves = {2, 8, 11};
    cout << "Captures (k=2): " << policeAndThieves(police, thieves, 2) << "\n"; // Expected: 2

    vector<int> police2  = {1, 2, 4, 10};
    vector<int> thieves2 = {3, 5, 8, 11};
    cout << "Captures (k=2): " << policeAndThieves(police2, thieves2, 2) << "\n"; // Expected: 2

    return 0;
}
