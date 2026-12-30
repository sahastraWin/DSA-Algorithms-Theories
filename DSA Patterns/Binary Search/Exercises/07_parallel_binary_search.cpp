/*
=============================================================================
  PARALLEL BINARY SEARCH
=============================================================================
  INTUITION:
  Suppose you have Q queries, each doing binary search on the SAME sorted
  structure (e.g., "what is the k-th distinct element that appears?").
  Naively: Q * O(n log n) = too slow.

  Parallel Binary Search processes ALL queries simultaneously:
    Each query q has its own [lo[q], hi[q]] range.
    In each "round":
      - Compute mid[q] for every query.
      - Group queries by their mid (batch process with one pass over data).
      - For each query, check "is the answer <= mid[q]?" → update lo or hi.
    After O(log n) rounds, all queries converge.

  Total: O((n + Q) * log n) instead of O(Q * n * log n).

  Classic use: offline range queries + binary search on time or threshold.

  Example: For each query (value v), find the FIRST position in arr
  where prefix sum >= v. Answered for all queries in parallel.

  TC: O((n + Q) * log n)
  SC: O(n + Q)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void parallelBinarySearch(vector<int>& arr, vector<int>& queries,
                          vector<int>& answers) {
    int n = arr.size(), q = queries.size();
    vector<int> lo(q, 0), hi(q, n), mid(q);

    for (int iter = 0; iter < 30; iter++) { // 30 rounds → 2^30 precision
        // Build prefix sums (one pass over array)
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];

        for (int j = 0; j < q; j++) {
            if (lo[j] >= hi[j]) continue;
            mid[j] = lo[j] + (hi[j] - lo[j]) / 2;
            if (prefix[mid[j] + 1] >= queries[j]) hi[j] = mid[j];
            else                                   lo[j] = mid[j] + 1;
        }
    }
    for (int j = 0; j < q; j++) answers[j] = lo[j];
}

int main() {
    vector<int> arr = {1, 3, 5, 7, 9, 11, 13};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // prefix sums: [0, 1, 4, 9, 16, 25, 36, 49]
    cout << "Prefix sums: 0 ";
    long long sum = 0;
    for (int x : arr) { sum += x; cout << sum << " "; }
    cout << "\n\n";

    vector<int> queries = {6, 20, 1, 49, 50};
    vector<int> answers(queries.size());
    parallelBinarySearch(arr, queries, answers);

    cout << "Query results (first index where prefix_sum >= query):\n";
    for (int i = 0; i < (int)queries.size(); i++) {
        cout << "  prefix_sum >= " << queries[i]
             << " → first at index " << answers[i] << "\n";
    }
    // prefix_sum >= 6  → index 2 (prefix[3] = 9 >= 6)
    // prefix_sum >= 20 → index 4 (prefix[5] = 25 >= 20)
    // prefix_sum >= 1  → index 0 (prefix[1] = 1 >= 1)
    // prefix_sum >= 49 → index 6 (prefix[7] = 49 >= 49)
    // prefix_sum >= 50 → index 7 (beyond array, no valid index)

    return 0;
}
