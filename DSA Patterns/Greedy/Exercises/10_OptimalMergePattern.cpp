/*
=============================================================================
        GREEDY PATTERN 10: OPTIMAL MERGE PATTERN
=============================================================================
INTUITION:
  Merging two sorted files of sizes a and b costs a+b comparisons.
  Given k files, find the optimal order to merge all into one file
  minimizing total merge cost.

  GREEDY CHOICE: always merge the TWO SMALLEST files.

  WHY? Smaller merges are cheaper. Files merged early are "paid for" again
  in subsequent merges. By merging smallest first, large files are involved
  in fewer total merges.

  This is structurally identical to Huffman Coding!

  ALGORITHM:
    Use a min-heap of file sizes.
    While heap has > 1 element:
      Pop two smallest (a, b).
      Add cost a+b to total.
      Push merged size (a+b) back.

  TC: O(n log n) — n heap operations
  SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll optimalMergePattern(vector<int>& files) {
    priority_queue<int, vector<int>, greater<int>> pq(files.begin(), files.end());
    ll totalCost = 0;
    while (pq.size() > 1) {
        int a = pq.top(); pq.pop();
        int b = pq.top(); pq.pop();
        totalCost += a + b;
        pq.push(a + b);
    }
    return totalCost;
}

int main() {
    vector<int> files = {2, 3, 4, 5, 6, 7};
    cout << "Min merge cost: " << optimalMergePattern(files) << "\n"; // Expected: 68

    vector<int> files2 = {4, 8, 6, 12};
    cout << "Min merge cost: " << optimalMergePattern(files2) << "\n"; // Expected: 58

    return 0;
}
