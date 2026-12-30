/*
 * Priority Queue - When Order Matters More Than Arrival
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src, int n) {
    vector<int> dist(n, INT_MAX);
    // min-heap: {distance, node}
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, node] = pq.top(); pq.pop();

        if (d > dist[node]) continue;  // stale entry

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                pq.push({newDist, neighbor});
            }
        }
    }

    return dist;
}

vector<int> kLargest(vector<int>& arr, int k) {
    // Use min-heap of size k
    // Maintain invariant: heap contains the k largest elements seen so far
    priority_queue<int, vector<int>, greater<int>> minPQ;

    for (int x : arr) {
        minPQ.push(x);
        if ((int)minPQ.size() > k)
            minPQ.pop();   // remove smallest — keep only k largest
    }

    vector<int> result;
    while (!minPQ.empty()) {
        result.push_back(minPQ.top());
        minPQ.pop();
    }
    return result;
}

struct KthLargest {
    priority_queue<int, vector<int>, greater<int>> minPQ;
    int k;

    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }

    int add(int val) {
        minPQ.push(val);
        if ((int)minPQ.size() > k)
            minPQ.pop();
        return minPQ.top();  // kth largest = smallest in heap
    }
};

int main() {
    {
        // Max-heap (default) — largest element at top
        priority_queue<int> maxPQ;
        maxPQ.push(3);
        maxPQ.push(1);
        maxPQ.push(4);
        maxPQ.push(1);
        maxPQ.push(5);
        maxPQ.top();   // 5 (largest)
        maxPQ.pop();   // removes 5

        // Min-heap — smallest element at top
        priority_queue<int, vector<int>, greater<int>> minPQ;
        minPQ.push(3);
        minPQ.push(1);
        minPQ.push(4);
        minPQ.top();   // 1 (smallest)

        // Priority queue of pairs (sorted by first element by default)
        priority_queue<pair<int,int>> pqPairs;
        pqPairs.push({2, 'a'});
        pqPairs.push({1, 'b'});
        pqPairs.top();  // {2, 'a'} — larger first element wins

        // Custom comparator
        auto cmp = [](pair<int,int> a, pair<int,int> b) {
            return a.first > b.first;  // min-heap by first element
        };
        priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> customPQ(cmp);
        cout << "\n";
    }
    vector<vector<pair<int,int>>> adj(4);
    adj[0] = {{1, 1}, {2, 4}}; adj[1] = {{2, 2}}; adj[2] = {{3, 3}};
    assert((dijkstra(adj, 0, 4) == vector<int>{0, 1, 3, 6}));
    vector<int> a = {3, 2, 1, 5, 6, 4};
    assert((kLargest(a, 2) == vector<int>{5, 6}));
    vector<int> s = {4, 5, 8, 2};
    KthLargest kl(3, s);
    assert(kl.add(3) == 4 && kl.add(5) == 5 && kl.add(10) == 5);
    cout << "Priority Queue: all checks passed\n";
    return 0;
}
