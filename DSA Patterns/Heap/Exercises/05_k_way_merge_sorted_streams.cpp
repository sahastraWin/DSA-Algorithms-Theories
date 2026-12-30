/*
=============================================================================
  K-WAY MERGE — Merging K Sorted Streams Using a Heap
=============================================================================
  Category      : Classic Algorithms
  Function      : Efficiently merge K sorted arrays/streams using a min-heap.
  Algorithm Type: Multi-way Merge

  INTUITION:
  Maintain a MIN-HEAP of size K, one element from each stream.
  Repeatedly extract the minimum element, output it, then insert the
  next element from the same stream.

  HEAP ELEMENT: {value, stream_index, position_in_stream}
  This tells us WHICH stream to pull the next element from.

  WHY A HEAP?
  - Naively scanning K stream heads: O(K) per element → O(N*K) total
  - With a min-heap of K elements: O(log K) per element → O(N log K) total
  - N = total elements across all streams

  APPLICATIONS:
    - Merge K sorted files (external sort)
    - Merge K sorted linked lists
    - Find smallest range covering at least one element from each list

  TC: O(N log K) where N = total elements
  SC: O(K) for the heap
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Merge k sorted arrays into one sorted array
vector<int> kWayMerge(vector<vector<int>>& arrays) {
    // {value, array_index, element_index}
    using T = tuple<int, int, int>;
    priority_queue<T, vector<T>, greater<T>> minHeap;

    // Initialize: push first element from each array
    for (int i = 0; i < (int)arrays.size(); i++)
        if (!arrays[i].empty())
            minHeap.push({arrays[i][0], i, 0});

    vector<int> result;
    while (!minHeap.empty()) {
        auto [val, arrIdx, elemIdx] = minHeap.top();
        minHeap.pop();
        result.push_back(val);
        // Push next element from same array
        int next = elemIdx + 1;
        if (next < (int)arrays[arrIdx].size())
            minHeap.push({arrays[arrIdx][next], arrIdx, next});
    }
    return result;
}

// Merge k sorted linked lists (simulated with indices)
struct ListNode {
    int val;
    ListNode* next = nullptr;
    ListNode(int v) : val(v) {}
};

ListNode* kWayMergeLists(vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b){ return a->val > b->val; };
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> minHeap(cmp);

    for (ListNode* head : lists)
        if (head) minHeap.push(head);

    ListNode dummy(0), *tail = &dummy;
    while (!minHeap.empty()) {
        ListNode* node = minHeap.top(); minHeap.pop();
        tail->next = node;
        tail = tail->next;
        if (node->next) minHeap.push(node->next);
    }
    return dummy.next;
}

// Find smallest range covering at least one element from each list
pair<int,int> smallestRange(vector<vector<int>>& arrays) {
    using T = tuple<int,int,int>; // {val, list, idx}
    priority_queue<T, vector<T>, greater<T>> minH;
    int curMax = INT_MIN;

    for (int i = 0; i < (int)arrays.size(); i++) {
        minH.push({arrays[i][0], i, 0});
        curMax = max(curMax, arrays[i][0]);
    }

    int rangeL = 0, rangeR = INT_MAX;
    while (true) {
        auto [val, li, idx] = minH.top(); minH.pop();
        if (curMax - val < rangeR - rangeL) { rangeL = val; rangeR = curMax; }
        int next = idx + 1;
        if (next == (int)arrays[li].size()) break;
        minH.push({arrays[li][next], li, next});
        curMax = max(curMax, arrays[li][next]);
    }
    return {rangeL, rangeR};
}

int main() {
    cout << "===== K-Way Merge (0-based) =====\n";
    vector<vector<int>> arrays = {
        {1, 4, 7, 10},
        {2, 5, 8, 11},
        {3, 6, 9, 12}
    };
    cout << "Arrays:\n";
    for (int i = 0; i < (int)arrays.size(); i++) {
        cout << "  arr[" << i << "]: ";
        for (int x : arrays[i]) cout << x << " "; cout << "\n";
    }
    auto merged = kWayMerge(arrays);
    cout << "Merged: "; for (int x : merged) cout << x << " "; cout << "\n";
    cout << "Is sorted: " << (is_sorted(merged.begin(), merged.end()) ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== Unequal Arrays =====\n";
    vector<vector<int>> unequal = {{1,5,9}, {2,6}, {3,7,11,15}, {4,8,12}};
    auto m2 = kWayMerge(unequal);
    cout << "Merged: "; for (int x : m2) cout << x << " "; cout << "\n";
    cout << "Is sorted: " << (is_sorted(m2.begin(), m2.end()) ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== K-Way Merge Linked Lists =====\n";
    // Build lists: [1,4,5], [1,3,4], [2,6]
    ListNode n1(1), n2(4), n3(5), n4(1), n5(3), n6(4), n7(2), n8(6);
    n1.next=&n2; n2.next=&n3;
    n4.next=&n5; n5.next=&n6;
    n7.next=&n8;
    vector<ListNode*> lists = {&n1, &n4, &n7};
    ListNode* head = kWayMergeLists(lists);
    cout << "Merged list: ";
    for (ListNode* cur = head; cur; cur = cur->next) cout << cur->val << " ";
    cout << "\n";

    cout << "\n===== Smallest Range Covering All Lists =====\n";
    vector<vector<int>> rArrays = {{4,10,15,24,26},{0,9,12,20},{5,18,22,30}};
    auto [l, r] = smallestRange(rArrays);
    cout << "Lists:\n";
    for (auto& a : rArrays) { cout << "  "; for (int x:a) cout<<x<<" "; cout<<"\n"; }
    cout << "Smallest range = [" << l << ", " << r << "] (expect [20,24])\n";

    cout << "\n===== Single Array =====\n";
    vector<vector<int>> single = {{1,2,3,4,5}};
    auto ms = kWayMerge(single);
    cout << "Single array merged: "; for (int x : ms) cout << x << " "; cout << "\n";

    return 0;
}
