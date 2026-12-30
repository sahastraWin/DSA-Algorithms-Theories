/*
=============================================================================
  FRACTIONAL CASCADING
=============================================================================
  INTUITION:
  Given k SORTED lists and q queries, each query asks "where is target in each list?"
  Naive: q * k * O(log n) = O(qk log n).

  Fractional Cascading: preprocess the lists so each binary search takes O(1)
  after the FIRST O(log n) search, giving O(q * (log n + k)) total.

  Idea:
    Merge every other element from list[i+1] into list[i], forming augmented lists.
    Each element in an augmented list stores a POINTER to its position in list[i+1].
    Once you find the position in list[0] (O(log n)), you follow pointers down
    to find the position in each subsequent list in O(1).

  Think: instead of re-searching each list from scratch, you "cascade" position
  information from one list to the next using precomputed bridges.

  Build:  TC: O(n log k)  SC: O(n log k)
  Query:  TC: O(log n + k) per query (vs O(k log n) naive)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct FCList
{
    vector<int> vals;      // augmented sorted list
    vector<int> posInNext; // for each element: its lower bound position in next list

    void build(vector<int> &original, vector<int> &nextList)
    {
        vals = original;
        // Merge every other element from nextList
        for (int i = 0; i < (int)nextList.size(); i += 2)
            vals.push_back(nextList[i]);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        // Precompute lower bound pointer into nextList
        posInNext.resize(vals.size());
        int j = 0;
        for (int i = 0; i < (int)vals.size(); i++)
        {
            while (j < (int)nextList.size() && nextList[j] < vals[i])
                j++;
            posInNext[i] = j;
        }
    }
};

// Query: lower bound of target in each original list using Fractional Cascading
vector<int> fractionalCascadingQuery(vector<vector<int>> &lists, int target)
{
    int k = lists.size();
    vector<int> results(k);

    // Build augmented lists
    vector<FCList> fc(k);
    for (int i = k - 1; i >= 0; i--)
    {
        vector<int> nextAug = (i + 1 < k) ? fc[i + 1].vals : vector<int>();
        fc[i].build(lists[i], nextAug);
    }

    // First search in list 0: O(log n)
    int pos = (int)(lower_bound(fc[0].vals.begin(), fc[0].vals.end(), target) - fc[0].vals.begin());
    results[0] = (int)(lower_bound(lists[0].begin(), lists[0].end(), target) - lists[0].begin());

    // Cascade to subsequent lists: O(1) each
    for (int i = 0; i < k - 1; i++)
    {
        if (pos < (int)fc[i].posInNext.size())
            pos = fc[i].posInNext[pos];
        results[i + 1] = pos;
    }
    return results;
}

int main()
{
    vector<vector<int>> lists = {
        {2, 4, 6, 8, 10},
        {1, 3, 5, 7, 9},
        {0, 2, 4, 6, 8}};

    cout << "Lists:\n";
    for (int i = 0; i < (int)lists.size(); i++)
    {
        cout << "  List " << i << ": ";
        for (int x : lists[i])
            cout << x << " ";
        cout << "\n";
    }

    for (int target : {0, 3, 5, 7, 11})
    {
        auto results = fractionalCascadingQuery(lists, target);
        cout << "\nLower bound of " << target << ":\n";
        for (int i = 0; i < (int)results.size(); i++)
        {
            int idx = results[i];
            cout << "  List " << i << ": index " << idx;
            if (idx < (int)lists[i].size())
                cout << " (value " << lists[i][idx] << ")";
            else
                cout << " (past end)";
            cout << "\n";
        }
    }

    return 0;
}
