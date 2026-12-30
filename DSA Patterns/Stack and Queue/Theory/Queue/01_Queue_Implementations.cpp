/*
 * Queue Implementations in C++
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct CircularQueue {
    int arr[100005];
    int frontIdx = 0;
    int backIdx = 0;   // points to next empty slot
    int sz = 0;
    int capacity = 100005;

    void push(int x) {
        if (sz == capacity) return;   // queue full
        arr[backIdx] = x;
        backIdx = (backIdx + 1) % capacity;  // wrap around
        sz++;
    }

    void pop() {
        if (sz == 0) return;          // queue empty
        frontIdx = (frontIdx + 1) % capacity;  // wrap around
        sz--;
    }

    int front() {
        return arr[frontIdx];
    }

    int back() {
        return arr[(backIdx - 1 + capacity) % capacity];
    }

    bool empty() { return sz == 0; }
    int size()   { return sz; }
};

struct QueueFromStacks {
    stack<int> inbox;   // for pushing
    stack<int> outbox;  // for popping

    void push(int x) {
        inbox.push(x);  // always push to inbox
    }

    int pop() {
        refill();
        int val = outbox.top();
        outbox.pop();
        return val;
    }

    int front() {
        refill();
        return outbox.top();
    }

    bool empty() {
        return inbox.empty() && outbox.empty();
    }

private:
    void refill() {
        // Only move when outbox is empty — amortized O(1) per operation
        if (outbox.empty()) {
            while (!inbox.empty()) {
                outbox.push(inbox.top());
                inbox.pop();
            }
        }
    }
};

struct StackFromQueues {
    queue<int> q1, q2;

    void push(int x) {
        q2.push(x);                     // put new element in empty q2
        while (!q1.empty()) {           // move all of q1 to q2
            q2.push(q1.front());
            q1.pop();
        }
        swap(q1, q2);                   // q1 now has new element at front
    }

    int pop() {
        int val = q1.front();
        q1.pop();
        return val;
    }

    int top() { return q1.front(); }

    bool empty() { return q1.empty(); }
};
// push is O(n), pop/top are O(1)
// Alternative: make pop O(n) and push O(1)

int main() {
    {
        queue<int> q;

        // Enqueue (add to back)
        q.push(10);
        q.push(20);
        q.push(30);

        // Access front — does NOT remove
        int frontVal = q.front();   // 10

        // Access back — does NOT remove
        int backVal = q.back();     // 30

        // Dequeue (remove from front)
        q.pop();                    // removes 10

        // Check if empty
        q.empty();                  // false

        // Size
        q.size();                   // 2

        // ⚠ NEVER call front(), back(), or pop() on empty queue
        // — undefined behavior!
        if (!q.empty()) {
            cout << q.front();
            q.pop();
        }
        cout << "\n";
    }
    {
        deque<int> dq;

        // Add to back
        dq.push_back(10);
        dq.push_back(20);

        // Add to front
        dq.push_front(5);   // [5, 10, 20]

        // Remove from front
        dq.pop_front();     // [10, 20]

        // Remove from back
        dq.pop_back();      // [10]

        // Access by index (like vector!)
        dq[0];              // 10
        dq.front();         // 10
        dq.back();          // 10

        // Size and empty
        dq.size();          // 1
        dq.empty();         // false
        cout << "\n";
    }
    CircularQueue cq;
    for (int x : {1, 2, 3}) cq.push(x);
    cq.pop();
    assert(cq.front() == 2 && cq.back() == 3 && cq.size() == 2);
    QueueFromStacks qs;
    qs.push(1); qs.push(2);
    assert(qs.pop() == 1); qs.push(3);
    assert(qs.front() == 2 && !qs.empty());
    StackFromQueues sq;
    sq.push(1); sq.push(2);
    assert(sq.pop() == 2 && sq.top() == 1);
    cout << "Queue Implementations in C++: all checks passed\n";
    return 0;
}
