/*
 * Two-Heap Trick - Median of Data Stream
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct MedianFinder {
    priority_queue<int> lower;                          // max heap
    priority_queue<int, vector<int>, greater<int>> upper; // min heap

    void addNum(int num) {
        // Always push to lower first
        lower.push(num);

        // Balance: ensure lower.top() <= upper.top()
        if (!upper.empty() && lower.top() > upper.top()) {
            upper.push(lower.top());
            lower.pop();
        }

        // Balance sizes: lower can have at most 1 more than upper
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        }
        if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

    double findMedian() {
        if (lower.size() > upper.size())
            return lower.top();
        return (lower.top() + upper.top()) / 2.0;
    }
};

int main() {
    MedianFinder m;
    m.addNum(1); m.addNum(2);
    assert(m.findMedian() == 1.5);
    m.addNum(3);
    assert(m.findMedian() == 2.0);
    cout << "Two-Heap Trick: all checks passed\n";
    return 0;
}
