/*
 * The K-Way Merge - Classic Heap Pattern
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> kWayMerge(vector<vector<int>>& arrays) {
    // {value, array_index, element_index}
    priority_queue<tuple<int,int,int>,
                   vector<tuple<int,int,int>>,
                   greater<>> minPQ;

    // Push first element of each array
    for (int i = 0; i < (int)arrays.size(); i++) {
        if (!arrays[i].empty())
            minPQ.push({arrays[i][0], i, 0});
    }

    vector<int> result;
    while (!minPQ.empty()) {
        auto [val, arrIdx, elemIdx] = minPQ.top();
        minPQ.pop();
        result.push_back(val);

        // Push next element from the same array
        if (elemIdx + 1 < (int)arrays[arrIdx].size())
            minPQ.push({arrays[arrIdx][elemIdx + 1], arrIdx, elemIdx + 1});
    }
    return result;
}

int main() {
    vector<vector<int>> a = {{1, 4, 7}, {2, 5}, {3, 6, 8}};
    assert((kWayMerge(a) == vector<int>{1, 2, 3, 4, 5, 6, 7, 8}));
    cout << "The K-Way Merge: all checks passed\n";
    return 0;
}
