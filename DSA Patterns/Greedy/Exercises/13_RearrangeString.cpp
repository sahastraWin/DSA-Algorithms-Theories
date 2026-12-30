/*
=============================================================================
        GREEDY PATTERN 13: REARRANGE STRING — No Two Adjacent Same
=============================================================================
INTUITION:
  Given a string, rearrange it so no two ADJACENT characters are identical.
  If impossible, return "".

  GREEDY CHOICE: always place the CHARACTER with the HIGHEST REMAINING
  FREQUENCY that is different from the previous character placed.

  WHY HIGHEST FREQUENCY FIRST?
    The most frequent character is the "hardest to place" — it risks being
    forced adjacent to itself. By always using it first, we consume its
    count as fast as possible.

  FEASIBILITY: possible iff max_frequency <= (n+1)/2.

  ALGORITHM (using max-heap):
    Push all (freq, char) into a max-heap.
    Each step: pop the most frequent char (say charA).
    If charA == prev, pop the SECOND most frequent (charB).
    Place the chosen char, decrement freq, push back if freq > 0.

  TC: O(n log k) where k = distinct chars (<= 26)
  SC: O(k) for heap
*/

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

string rearrangeString(string& s) {
    vector<int> freq(26, 0);
    for (char c : s) freq[c - 'a']++;

    int maxFreq = *max_element(freq.begin(), freq.end());
    if (maxFreq > ((int)s.size() + 1) / 2) return "";

    priority_queue<pii> pq; // max-heap: (frequency, character index)
    for (int i = 0; i < 26; i++)
        if (freq[i]) pq.push({freq[i], i});

    string result = "";
    while (!pq.empty()) {
        auto [f1, c1] = pq.top(); pq.pop();

        if (result.empty() || result.back() != 'a' + c1) {
            result += ('a' + c1);
            if (f1 - 1 > 0) pq.push({f1 - 1, c1});
        } else {
            if (pq.empty()) return ""; // impossible
            auto [f2, c2] = pq.top(); pq.pop();
            result += ('a' + c2);
            if (f2 - 1 > 0) pq.push({f2 - 1, c2});
            pq.push({f1, c1}); // put c1 back
        }
    }
    return result;
}

int main() {
    string s1 = "aab";
    cout << "Rearrange 'aab':  '" << rearrangeString(s1) << "'\n"; // Expected: "aba"

    string s2 = "aaab";
    cout << "Rearrange 'aaab': '" << rearrangeString(s2) << "'\n"; // Expected: "" (impossible)

    string s3 = "aabbcc";
    cout << "Rearrange 'aabbcc': '" << rearrangeString(s3) << "'\n"; // A valid rearrangement

    return 0;
}
