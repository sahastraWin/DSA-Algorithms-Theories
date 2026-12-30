/*
=============================================================================
  MO'S ALGORITHM — Offline Range Queries
=============================================================================
  INTUITION:
  Given Q offline range queries [l, r], Mo's Algorithm processes them in a
  smart order to minimize total pointer movement.
  Sort queries by block (l / sqrt(n)), then by r within same block.
  Maintain a sliding window [curL, curR] and add/remove elements as you
  move from one query to the next.

  Think: instead of answering each query independently, reuse work from
  adjacent queries by moving pointers efficiently.
  Total moves ≈ O((n + Q) * sqrt(n)).

  Example below counts distinct elements in each range.

  TC: O((n + Q) * sqrt(n))
  SC: O(n + Q)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Query
{
    int l, r, idx;
};

vector<int> moAlgorithm(vector<int> &arr, vector<Query> &queries)
{
    int n = arr.size();
    int block = max(1, (int)sqrt(n));

    sort(queries.begin(), queries.end(), [&](Query &a, Query &b)
    {
        int ba = a.l / block, bb = b.l / block;
        if (ba != bb)
            return ba < bb;
        return (ba & 1) ? (a.r > b.r) : (a.r < b.r); // alternating for fewer moves
    });

    vector<int> answers(queries.size());
    vector<int> freq(1000001, 0);
    int curL = 0, curR = -1, distinct = 0;

    auto add = [&](int pos)
    {
        if (freq[arr[pos]]++ == 0)
            distinct++;
    };
    auto rem = [&](int pos)
    {
        if (--freq[arr[pos]] == 0)
            distinct--;
    };

    for (int q = 0; q < (int)queries.size(); q++)
    {
        int l = queries[q].l, r = queries[q].r;
        while (curR < r) add(++curR);
        while (curL > l) add(--curL);
        while (curR > r) rem(curR--);
        while (curL < l) rem(curL++);
        answers[queries[q].idx] = distinct;
    }
    return answers;
}

int main()
{
    vector<int> arr = {1, 2, 1, 3, 2, 1, 4};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    vector<Query> queries = {
        {0, 4, 0}, // [1,2,1,3,2] → 3 distinct
        {1, 5, 1}, // [2,1,3,2,1] → 3 distinct
        {2, 6, 2}, // [1,3,2,1,4] → 4 distinct
        {0, 2, 3}  // [1,2,1]     → 2 distinct
    };

    auto answers = moAlgorithm(arr, queries);

    for (int i = 0; i < (int)queries.size(); i++)
    {
        // Retrieve original query info (before sorting)
    }

    cout << "Distinct elements in each query range:\n";
    vector<pair<int,int>> orig = {{0,4},{1,5},{2,6},{0,2}};
    for (int i = 0; i < (int)answers.size(); i++)
    {
        cout << "arr[" << orig[i].first << ".." << orig[i].second << "] → "
             << answers[i] << " distinct\n";
    }

    return 0;
}
