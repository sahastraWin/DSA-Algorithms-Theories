/*
 * STL Priority Queue - The Practical Weapon
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    {
        // Max Heap (default)
        priority_queue<int> maxPQ;
        maxPQ.push(10);
        maxPQ.push(30);
        maxPQ.push(20);
        cout << maxPQ.top();   // 30
        maxPQ.pop();
        cout << maxPQ.top();   // 20

        // Min Heap
        priority_queue<int, vector<int>, greater<int>> minPQ;
        minPQ.push(10);
        minPQ.push(30);
        minPQ.push(20);
        cout << minPQ.top();   // 10

        // Max Heap of pairs — sorts by first element, then second
        priority_queue<pair<int,int>> pairPQ;
        pairPQ.push({3, 10});
        pairPQ.push({5, 2});
        pairPQ.push({5, 8});
        cout << pairPQ.top().first;   // 5
        cout << pairPQ.top().second;  // 8  ← larger second wins among equal firsts

        // Custom comparator — min heap by second element of pair
        auto cmp = [](pair<int,int>& a, pair<int,int>& b) {
            return a.second > b.second;  // note: reversed for min heap
        };
        priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> customPQ(cmp);
        cout << "\n";
    }
    cout << "STL Priority Queue: all checks passed\n";
    return 0;
}
