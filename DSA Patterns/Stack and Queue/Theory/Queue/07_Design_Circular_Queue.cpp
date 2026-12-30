/*
 * Circular Queue - Design Problem
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct MyCircularQueue {
    vector<int> data;
    int head = 0;
    int tail = 0;    // points to next empty slot
    int sz = 0;
    int cap;

    MyCircularQueue(int k) : data(k), cap(k) {}

    bool enQueue(int val) {
        if (isFull()) return false;
        data[tail] = val;
        tail = (tail + 1) % cap;
        sz++;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;
        head = (head + 1) % cap;
        sz--;
        return true;
    }

    int Front() {
        if (isEmpty()) return -1;
        return data[head];
    }

    int Rear() {
        if (isEmpty()) return -1;
        return data[(tail - 1 + cap) % cap];
    }

    bool isEmpty() { return sz == 0; }
    bool isFull()  { return sz == cap; }
};

int main() {
    MyCircularQueue q(3);
    assert(q.enQueue(1) && q.enQueue(2) && q.enQueue(3) && !q.enQueue(4));
    assert(q.Rear() == 3 && q.isFull());
    assert(q.deQueue() && q.enQueue(4) && q.Rear() == 4 && q.Front() == 2);
    cout << "Circular Queue: all checks passed\n";
    return 0;
}
