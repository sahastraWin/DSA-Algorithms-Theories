/*
=============================================================================
QUESTION:
    Implement a Circular Queue using a fixed-size array that supports:
    enqueue(x), dequeue(), front(), rear(), isEmpty(), isFull()
    All in O(1) without shifting elements.

INTUITION:
    PROBLEM WITH LINEAR ARRAY QUEUE:
      If we dequeue from the front, the front pointer moves right.
      Eventually the array is "full" at the end, but there's space at the
      start (due to dequeued elements). We'd waste space or need to shift.

    CIRCULAR QUEUE SOLUTION:
      Treat the array as a RING using modular arithmetic.
      Maintain: front (index of first element), rear (index of last element).
      Both pointers wrap around when they reach the array end.

    OPERATIONS:
      enqueue(x):
        if full: reject
        rear = (rear + 1) % capacity
        arr[rear] = x
        count++

      dequeue():
        if empty: reject
        front = (front + 1) % capacity
        count--

      isFull:  count == capacity
      isEmpty: count == 0

    WHY MODULAR ARITHMETIC?
      (rear + 1) % capacity wraps back to 0 when rear reaches capacity-1.
      This creates the "circular" effect without any physical ring.

    REAL-WORLD APPLICATIONS:
      - CPU scheduling (round-robin)
      - Buffering (printer queue, audio buffers)
      - Network packet queues

TC: enqueue/dequeue/front/rear → O(1)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct CircularQueue {
    vector<int> arr;
    int front_idx, rear_idx, count, capacity;

    CircularQueue(int cap) : arr(cap), front_idx(0), rear_idx(-1), count(0), capacity(cap) {}

    bool isFull()  { return count == capacity; }
    bool isEmpty() { return count == 0; }

    bool enqueue(int x) {
        if (isFull()) return false;
        rear_idx = (rear_idx + 1) % capacity;
        arr[rear_idx] = x;
        count++;
        return true;
    }

    bool dequeue() {
        if (isEmpty()) return false;
        front_idx = (front_idx + 1) % capacity;
        count--;
        return true;
    }

    int front() {
        if (isEmpty()) return -1;
        return arr[front_idx];
    }

    int rear() {
        if (isEmpty()) return -1;
        return arr[rear_idx];
    }

    int size() { return count; }

    void print() {
        if (isEmpty()) { cout << "  [empty]\n"; return; }
        cout << "  Queue [front→rear]: ";
        for (int i = 0; i < count; i++) {
            cout << arr[(front_idx + i) % capacity] << " ";
        }
        cout << "(front=" << front() << " rear=" << rear() << " count=" << count << ")\n";
    }
};

// Circular Queue using STL deque (infinite size version)
struct InfiniteCircularQueue {
    deque<int> q;
    int cap;

    InfiniteCircularQueue(int cap) : cap(cap) {}

    bool enqueue(int x) {
        if ((int)q.size() == cap) return false;
        q.push_back(x);
        return true;
    }
    bool dequeue() {
        if (q.empty()) return false;
        q.pop_front();
        return true;
    }
    int front() { return q.empty() ? -1 : q.front(); }
    int rear()  { return q.empty() ? -1 : q.back(); }
};

// Application: Moving average using circular queue
struct MovingAverage {
    CircularQueue cq;
    long long sum;

    MovingAverage(int size) : cq(size), sum(0) {}

    double next(int val) {
        if (cq.isFull()) {
            sum -= cq.front();
            cq.dequeue();
        }
        cq.enqueue(val);
        sum += val;
        return (double)sum / cq.size();
    }
};

int main() {
    cout << "=== Circular Queue (capacity=5) ===\n";
    CircularQueue cq(5);

    cout << "Enqueue 1..5:\n";
    for (int i = 1; i <= 5; i++) {
        cq.enqueue(i);
        cq.print();
    }

    cout << "\nenqueue(6) when full: " << (cq.enqueue(6) ? "OK" : "FULL") << "\n";

    cout << "\nDequeue 3 elements:\n";
    for (int i = 0; i < 3; i++) {
        cout << "  dequeue " << cq.front() << " → ";
        cq.dequeue();
        cq.print();
    }

    cout << "\nEnqueue 6,7,8 (wrapping around):\n";
    for (int i = 6; i <= 8; i++) {
        cq.enqueue(i);
        cq.print();
    }

    cout << "\nFull: " << cq.isFull() << "\n";
    cout << "Rear: " << cq.rear() << " Front: " << cq.front() << "\n";

    cout << "\n=== Moving Average (window=3) ===\n";
    MovingAverage ma(3);
    vector<int> stream = {1, 10, 3, 5};
    for (int v : stream)
        cout << "  next(" << v << ") = " << ma.next(v) << "\n";
    // Expected: 1.0, 5.5, 4.67, 6.0

    return 0;
}
