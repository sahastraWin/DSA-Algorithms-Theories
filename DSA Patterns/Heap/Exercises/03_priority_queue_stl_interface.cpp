/*
=============================================================================
  PRIORITY QUEUE — Standard Interface O(log n) Insert / Extract
=============================================================================
  Category      : Basics
  Function      : Standard interface for O(log n) insertion and extraction.
  Algorithm Type: Interface

  INTUITION:
  std::priority_queue is a max-heap by default.
  Key operations:
    push(val)  → insert in O(log n)
    top()      → view max in O(1)
    pop()      → remove max in O(log n)
    size()     → number of elements
    empty()    → check if empty

  CUSTOM COMPARATORS:
    Max-heap (default): priority_queue<int>
    Min-heap:           priority_queue<int, vector<int>, greater<int>>
    Custom struct:      provide operator< or a custom comparator

  CUSTOM OBJECTS: define operator< or use a lambda/struct comparator.

  TC: push/pop O(log n), top O(1)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

int main() {
    cout << "===== Max Priority Queue (default) =====\n";
    priority_queue<int> maxPQ;
    for (int v : {3, 1, 4, 1, 5, 9, 2, 6}) {
        maxPQ.push(v);
        cout << "push(" << v << ") → top=" << maxPQ.top() << "\n";
    }
    cout << "Extract-max: ";
    while (!maxPQ.empty()) { cout << maxPQ.top() << " "; maxPQ.pop(); }
    cout << "\n";

    cout << "\n===== Min Priority Queue =====\n";
    priority_queue<int, vector<int>, greater<int>> minPQ;
    for (int v : {5, 3, 8, 1, 9, 2, 7, 4}) minPQ.push(v);
    cout << "Extract-min: ";
    while (!minPQ.empty()) { cout << minPQ.top() << " "; minPQ.pop(); }
    cout << "\n";

    cout << "\n===== Priority Queue of Pairs (max by first) =====\n";
    // pair comparison: lexicographic → first element is primary key
    priority_queue<pii> pairPQ;
    pairPQ.push({3, 'c'});
    pairPQ.push({1, 'a'});
    pairPQ.push({4, 'd'});
    pairPQ.push({1, 'b'});
    pairPQ.push({5, 'e'});
    cout << "Extract (priority, value):\n";
    while (!pairPQ.empty()) {
        cout << "  (" << pairPQ.top().first << ", " << (char)pairPQ.top().second << ")\n";
        pairPQ.pop();
    }

    cout << "\n===== Min-Heap of Pairs (Dijkstra style: {dist, node}) =====\n";
    priority_queue<pii, vector<pii>, greater<pii>> dijkPQ;
    dijkPQ.push({7, 3});
    dijkPQ.push({2, 1});
    dijkPQ.push({5, 2});
    dijkPQ.push({1, 0});
    dijkPQ.push({4, 4});
    cout << "Extract {dist, node}:\n";
    while (!dijkPQ.empty()) {
        cout << "  {dist=" << dijkPQ.top().first << ", node=" << dijkPQ.top().second << "}\n";
        dijkPQ.pop();
    }

    cout << "\n===== Custom Struct with Comparator =====\n";
    struct Task {
        int priority, id;
        string name;
    };
    // Max-heap by priority
    auto cmp = [](const Task& a, const Task& b) { return a.priority < b.priority; };
    priority_queue<Task, vector<Task>, decltype(cmp)> taskPQ(cmp);
    taskPQ.push({3, 1, "low_task"});
    taskPQ.push({9, 2, "critical"});
    taskPQ.push({5, 3, "medium"});
    taskPQ.push({7, 4, "high"});
    cout << "Task schedule (highest priority first):\n";
    while (!taskPQ.empty()) {
        cout << "  priority=" << taskPQ.top().priority
             << " name=" << taskPQ.top().name << "\n";
        taskPQ.pop();
    }

    cout << "\n===== Build Priority Queue from Vector =====\n";
    vector<int> vec = {4, 7, 2, 9, 1, 5, 8, 3};
    // O(n) construction by passing iterators
    priority_queue<int> built(vec.begin(), vec.end());
    cout << "From vector {4,7,2,9,1,5,8,3}, top=" << built.top() << " (expect 9)\n";

    cout << "\n===== Key Properties =====\n";
    priority_queue<int> pq;
    pq.push(5); pq.push(3); pq.push(8);
    cout << "size()  = " << pq.size()  << "\n";
    cout << "empty() = " << pq.empty() << "\n";
    cout << "top()   = " << pq.top()   << " (doesn't remove)\n";
    pq.pop();
    cout << "After pop(), top() = " << pq.top() << "\n";
    // NOTE: no direct access by index, no iterator modification
    cout << "Note: STL PQ has NO decrease-key or find — use lazy deletion for that.\n";

    return 0;
}
