/*
=============================================================================
QUESTION:
    Implement a Priority Queue using a Heap and apply it to:
    1. k-th Largest Element in an array
    2. Merge k Sorted Lists
    3. Top-k Frequent Elements
    4. Task Scheduler (CPU scheduling with cooldown)
    5. Find Median from Data Stream

INTUITION:
    PRIORITY QUEUE (MAX-HEAP by default in C++ STL):
      Always gives access to the HIGHEST PRIORITY element in O(1).
      Push: O(log n) — bubble up.
      Pop (top element): O(log n) — heapify down.
      Peek at top: O(1).

    MIN-HEAP: priority_queue<int, vector<int>, greater<int>>
    MAX-HEAP: priority_queue<int>  (default)

    K-TH LARGEST (min-heap of size k):
      Maintain a min-heap of the k largest elements seen so far.
      For each new element x:
        if heap.size() < k: push x.
        else if x > heap.top(): pop, push x.
      k-th largest = heap.top() (smallest of the k largest).

    MERGE K SORTED LISTS:
      Min-heap of (value, list_index, element_index).
      Initialize with first element from each list.
      Each pop gives the global minimum; push the next from that list.

    TOP-K FREQUENT:
      Count frequencies using a map.
      Use min-heap of (frequency, element) to keep top-k.

    TASK SCHEDULER:
      Use max-heap to always pick the most frequent remaining task.
      After using a task, it enters a cooldown period of n cycles.
      Use a queue to track (task, available_at_time).

    FIND MEDIAN:
      Two heaps: maxHeap (lower half), minHeap (upper half).
      Balance them so |maxHeap.size() - minHeap.size()| <= 1.
      Median = top of larger heap, or average of both tops.

TC: push/pop → O(log n) | k-th largest → O(n log k)
    Merge k lists → O(n log k) | Median insert → O(log n)
SC: O(k) or O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 1. k-th Largest Element using min-heap of size k
int kthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minH;  // min-heap
    for (int i = 0; i < (int)nums.size(); i++) {
        minH.push(nums[i]);
        if ((int)minH.size() > k) minH.pop();
    }
    return minH.top();
}

// 2. Merge k sorted arrays
vector<int> mergeKSorted(vector<vector<int>>& arrays) {
    // (value, array_index, element_index)
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> minH;
    for (int i = 0; i < (int)arrays.size(); i++)
        if (!arrays[i].empty())
            minH.push({arrays[i][0], i, 0});

    vector<int> result;
    while (!minH.empty()) {
        auto [val, i, j] = minH.top(); minH.pop();
        result.push_back(val);
        if (j + 1 < (int)arrays[i].size())
            minH.push({arrays[i][j + 1], i, j + 1});
    }
    return result;
}

// 3. Top-k Frequent Elements
vector<int> topKFrequent(vector<int>& nums, int k) {
    map<int, int> freq;
    for (int i = 0; i < (int)nums.size(); i++) freq[nums[i]]++;

    // min-heap: (frequency, element)
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> minH;
    for (auto& [val, cnt] : freq) {
        minH.push({cnt, val});
        if ((int)minH.size() > k) minH.pop();
    }

    vector<int> result;
    while (!minH.empty()) { result.push_back(minH.top().second); minH.pop(); }
    return result;
}

// 4. Task Scheduler with cooldown n
int taskScheduler(vector<char>& tasks, int n) {
    map<char, int> freq;
    for (char c : tasks) freq[c]++;

    priority_queue<int> maxH;  // max-heap of frequencies
    for (auto& [c, f] : freq) maxH.push(f);

    int time = 0;
    queue<pair<int,int>> cooldown;  // (freq_remaining, available_at_time)

    while (!maxH.empty() || !cooldown.empty()) {
        time++;
        // Release tasks from cooldown
        if (!cooldown.empty() && cooldown.front().second == time) {
            maxH.push(cooldown.front().first);
            cooldown.pop();
        }
        if (!maxH.empty()) {
            int f = maxH.top() - 1; maxH.pop();
            if (f > 0) cooldown.push({f, time + n + 1});
        }
        // else: idle cycle
    }
    return time;
}

// 5. Find Median from Data Stream
struct MedianFinder {
    priority_queue<int> maxH;                              // lower half (max-heap)
    priority_queue<int,vector<int>,greater<int>> minH;    // upper half (min-heap)

    void addNum(int num) {
        maxH.push(num);
        minH.push(maxH.top()); maxH.pop();   // balance: ensure maxH.top <= minH.top
        if (minH.size() > maxH.size()) {
            maxH.push(minH.top()); minH.pop();
        }
    }

    double findMedian() {
        if (maxH.size() > minH.size()) return maxH.top();
        return (maxH.top() + minH.top()) / 2.0;
    }
};

int main() {
    cout << "=== k-th Largest ===\n";
    vector<int> nums = {3, 2, 1, 5, 6, 4};
    cout << "  {3,2,1,5,6,4}: 2nd largest = " << kthLargest(nums, 2) << "\n"; // 5
    vector<int> nums2 = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    cout << "  {...}: 4th largest = " << kthLargest(nums2, 4) << "\n"; // 4

    cout << "\n=== Merge k Sorted Arrays ===\n";
    vector<vector<int>> arrs = {{1,4,7},{2,5,8},{3,6,9}};
    auto merged = mergeKSorted(arrs);
    cout << "  Merged: ";
    for (int x : merged) cout << x << " ";
    cout << "\n"; // 1 2 3 4 5 6 7 8 9

    cout << "\n=== Top-k Frequent Elements ===\n";
    vector<int> tf = {1,1,1,2,2,3};
    auto topk = topKFrequent(tf, 2);
    cout << "  {1,1,1,2,2,3} top-2: ";
    for (int x : topk) cout << x << " ";
    cout << "\n"; // 1 2

    cout << "\n=== Task Scheduler ===\n";
    vector<char> tasks = {'A','A','A','B','B','B'};
    cout << "  AAABBB, n=2: " << taskScheduler(tasks, 2) << " intervals\n"; // 8

    cout << "\n=== Median Finder ===\n";
    MedianFinder mf;
    vector<int> stream = {5, 15, 1, 3};
    for (int v : stream) {
        mf.addNum(v);
        cout << "  add(" << v << ") → median = " << mf.findMedian() << "\n";
    }
    // Expected: 5, 10, 5, 4

    return 0;
}
