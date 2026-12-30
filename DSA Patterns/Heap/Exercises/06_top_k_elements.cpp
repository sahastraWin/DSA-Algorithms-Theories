/*
=============================================================================
  TOP K ELEMENTS — Heap of Size K to Track Largest/Smallest Items
=============================================================================
  Category      : Classic Algorithms
  Function      : Use a heap of size K to track the largest/smallest K items.
  Algorithm Type: Optimization

  INTUITION:
  To find the K LARGEST elements:
    Maintain a MIN-HEAP of size K.
    For each new element x:
      If heap.size() < K    → push x
      Else if x > heap.top() → pop min, push x  (x is better than the weakest)
    Result: everything in the heap is a top-K element.

  To find the K SMALLEST elements:
    Maintain a MAX-HEAP of size K. Same logic reversed.

  WHY THIS WORKS:
    The heap's top = weakest of the current K best.
    We only keep x if it beats the weakest → heap always holds top-K.

  APPLICATIONS:
    - K closest points to origin
    - K most frequent elements
    - K largest/smallest in a stream
    - K-th largest/smallest (top = answer after processing all)

  TC: O(n log K)
  SC: O(K)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// K largest elements (returns them unsorted)
vector<int> topKLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap; // min-heap of size k
    for (int x : nums) {
        minHeap.push(x);
        if ((int)minHeap.size() > k) minHeap.pop(); // drop smallest
    }
    vector<int> result;
    while (!minHeap.empty()) { result.push_back(minHeap.top()); minHeap.pop(); }
    return result;
}

// K smallest elements
vector<int> topKSmallest(vector<int>& nums, int k) {
    priority_queue<int> maxHeap; // max-heap of size k
    for (int x : nums) {
        maxHeap.push(x);
        if ((int)maxHeap.size() > k) maxHeap.pop(); // drop largest
    }
    vector<int> result;
    while (!maxHeap.empty()) { result.push_back(maxHeap.top()); maxHeap.pop(); }
    return result;
}

// K-th largest element
int kthLargest(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for (int x : nums) {
        minHeap.push(x);
        if ((int)minHeap.size() > k) minHeap.pop();
    }
    return minHeap.top(); // top of min-heap = k-th largest
}

// K-th smallest element
int kthSmallest(vector<int>& nums, int k) {
    priority_queue<int> maxHeap;
    for (int x : nums) {
        maxHeap.push(x);
        if ((int)maxHeap.size() > k) maxHeap.pop();
    }
    return maxHeap.top(); // top of max-heap = k-th smallest
}

// K closest points to origin
vector<pair<int,int>> kClosestPoints(vector<pair<int,int>>& points, int k) {
    // Max-heap by distance (keep k smallest distances)
    auto dist2 = [](pair<int,int>& p) { return p.first*p.first + p.second*p.second; };
    auto cmp = [&](pair<int,int>& a, pair<int,int>& b) { return dist2(a) < dist2(b); };
    priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> maxHeap(cmp);
    for (auto& p : points) {
        maxHeap.push(p);
        if ((int)maxHeap.size() > k) maxHeap.pop();
    }
    vector<pair<int,int>> result;
    while (!maxHeap.empty()) { result.push_back(maxHeap.top()); maxHeap.pop(); }
    return result;
}

// K most frequent elements
vector<int> topKFrequent(vector<int>& nums, int k) {
    unordered_map<int,int> freq;
    for (int x : nums) freq[x]++;
    // Min-heap by frequency
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> minHeap;
    for (auto& [val, cnt] : freq) {
        minHeap.push({cnt, val});
        if ((int)minHeap.size() > k) minHeap.pop();
    }
    vector<int> result;
    while (!minHeap.empty()) { result.push_back(minHeap.top().second); minHeap.pop(); }
    return result;
}

int main() {
    cout << "===== Top K Largest =====\n";
    vector<int> nums = {3,2,1,5,6,4,8,7,9};
    int k = 4;
    auto largest = topKLargest(nums, k);
    sort(largest.rbegin(), largest.rend());
    cout << "nums: "; for (int x : nums) cout << x << " "; cout << "\n";
    cout << "Top " << k << " largest: "; for (int x : largest) cout << x << " "; cout << "\n";

    cout << "\n===== Top K Smallest =====\n";
    auto smallest = topKSmallest(nums, k);
    sort(smallest.begin(), smallest.end());
    cout << "Top " << k << " smallest: "; for (int x : smallest) cout << x << " "; cout << "\n";

    cout << "\n===== K-th Largest / Smallest =====\n";
    for (int ki = 1; ki <= 5; ki++) {
        cout << ki << "-th largest=" << kthLargest(nums, ki)
             << "  " << ki << "-th smallest=" << kthSmallest(nums, ki) << "\n";
    }

    cout << "\n===== K Closest Points to Origin =====\n";
    vector<pair<int,int>> points = {{1,3},{-2,2},{5,8},{0,1},{3,3}};
    cout << "Points: "; for (auto& [x,y] : points) cout << "(" << x << "," << y << ") "; cout << "\n";
    auto closest = kClosestPoints(points, 2);
    cout << "2 closest to origin: ";
    for (auto& [x,y] : closest) cout << "(" << x << "," << y << ") dist²=" << x*x+y*y << " ";
    cout << "\n";

    cout << "\n===== K Most Frequent Elements =====\n";
    vector<int> stream = {1,1,1,2,2,3,4,4,4,4,5};
    auto freq = topKFrequent(stream, 2);
    sort(freq.begin(), freq.end());
    cout << "nums: "; for (int x : stream) cout << x << " "; cout << "\n";
    cout << "Top 2 frequent: "; for (int x : freq) cout << x << " "; cout << "(expect 1 and 4)\n";

    cout << "\n===== Online Stream (K=3 largest seen so far) =====\n";
    vector<int> onlineStream = {5, 10, 3, 8, 2, 15, 7, 20, 1, 12};
    priority_queue<int, vector<int>, greater<int>> live;
    cout << "Stream: ";
    for (int x : onlineStream) {
        live.push(x);
        if ((int)live.size() > 3) live.pop();
        cout << x << " → K-th largest so far: " << live.top() << "\n";
    }

    return 0;
}
