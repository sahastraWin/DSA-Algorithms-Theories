/*
=============================================================================
QUESTION:
    Implement a Queue using TWO STACKS such that:
    enqueue(x): amortized O(1)
    dequeue():  amortized O(1)
    front():    amortized O(1)
    Also implement: Stack using Two Queues.

INTUITION:
    HOW CAN TWO STACKS SIMULATE A QUEUE?

    KEY INSIGHT:
      A stack reverses the order of elements.
      TWO reversals → original order restored.
      Stack1 → (reverse) → Stack2 → (reverse back) → FIFO order.

    TWO-STACK QUEUE:
      inbox  (stack1): receives new elements via enqueue.
      outbox (stack2): serves elements via dequeue.

      enqueue(x): push x onto inbox. O(1)

      dequeue():
        If outbox is EMPTY: transfer ALL elements from inbox to outbox.
          (This reverses inbox, giving FIFO order in outbox.)
        Pop from outbox. O(1) amortized.

      WHY AMORTIZED O(1)?
        Each element is pushed to inbox once, transferred to outbox once,
        and popped from outbox once → 3 operations per element total.
        Amortized cost = O(1) per enqueue/dequeue.

    STACK USING TWO QUEUES:
      Method 1 (costly push, O(1) pop):
        push(x): enqueue to q1, then rotate all q2 elements into q1, swap q1/q2.
        pop: dequeue from q1 (which has the most recent element at front).

      Method 2 (O(1) push, costly pop):
        push: enqueue to q1.
        pop: dequeue n-1 elements from q1 to q2, dequeue last = top.

TC: Two-Stack Queue: enqueue O(1), dequeue amortized O(1)
    Stack using Queue: push O(1), pop O(n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Queue using Two Stacks
struct TwoStackQueue {
    stack<int> inbox;    // receives new elements
    stack<int> outbox;   // serves elements in FIFO order

    void enqueue(int x) {
        inbox.push(x);
    }

    // Transfer inbox → outbox when outbox is empty
    void transfer() {
        if (outbox.empty()) {
            while (!inbox.empty()) {
                outbox.push(inbox.top());
                inbox.pop();
            }
        }
    }

    int dequeue() {
        transfer();
        int val = outbox.top();
        outbox.pop();
        return val;
    }

    int front() {
        transfer();
        return outbox.top();
    }

    bool isEmpty() { return inbox.empty() && outbox.empty(); }
    int  size()    { return (int)(inbox.size() + outbox.size()); }
};

// Stack using Two Queues (costly pop version)
struct TwoQueueStack {
    queue<int> q1, q2;

    void push(int x) {
        q1.push(x);   // O(1)
    }

    int pop() {
        // Move all but last element from q1 to q2
        while (q1.size() > 1) {
            q2.push(q1.front());
            q1.pop();
        }
        int val = q1.front(); q1.pop();
        swap(q1, q2);   // q2 becomes new q1
        return val;
    }

    int top() {
        while (q1.size() > 1) {
            q2.push(q1.front());
            q1.pop();
        }
        int val = q1.front();
        q2.push(q1.front()); q1.pop();
        swap(q1, q2);
        return val;
    }

    bool isEmpty() { return q1.empty(); }
    int  size()    { return (int)q1.size(); }
};

// Verify correctness by interleaving enqueue and dequeue
void testTwoStackQueue() {
    TwoStackQueue q;
    cout << "=== Two-Stack Queue ===\n";

    // Enqueue 1,2,3
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    cout << "  enqueue(1,2,3)\n";
    cout << "  dequeue() = " << q.dequeue() << "  (expect 1)\n";

    q.enqueue(4); q.enqueue(5);
    cout << "  enqueue(4,5)\n";
    cout << "  dequeue() = " << q.dequeue() << "  (expect 2)\n";
    cout << "  dequeue() = " << q.dequeue() << "  (expect 3)\n";
    cout << "  front()   = " << q.front()   << "  (expect 4)\n";
    cout << "  dequeue() = " << q.dequeue() << "  (expect 4)\n";
    cout << "  dequeue() = " << q.dequeue() << "  (expect 5)\n";
    cout << "  isEmpty() = " << q.isEmpty() << "\n";

    // Mixed pattern showing amortized O(1)
    for (int i = 1; i <= 5; i++) q.enqueue(i);
    q.dequeue(); q.dequeue();   // dequeue 1,2
    q.enqueue(6); q.enqueue(7);
    cout << "\n  After enqueue(1..5), dequeue x2, enqueue(6,7):\n";
    cout << "  Queue (front to back): ";
    while (!q.isEmpty()) cout << q.dequeue() << " ";
    cout << "\n  (expect: 3 4 5 6 7)\n";
}

void testTwoQueueStack() {
    TwoQueueStack st;
    cout << "\n=== Two-Queue Stack ===\n";

    st.push(1); st.push(2); st.push(3);
    cout << "  push(1,2,3)\n";
    cout << "  top() = " << st.top()  << "  (expect 3)\n";
    cout << "  pop() = " << st.pop()  << "  (expect 3)\n";
    cout << "  pop() = " << st.pop()  << "  (expect 2)\n";

    st.push(4);
    cout << "  push(4)\n";
    cout << "  top() = " << st.top()  << "  (expect 4)\n";
    cout << "  pop() = " << st.pop()  << "  (expect 4)\n";
    cout << "  pop() = " << st.pop()  << "  (expect 1)\n";
    cout << "  isEmpty = " << st.isEmpty() << "\n";
}

// Demonstrate amortized analysis with timing
void demonstrateAmortized() {
    cout << "\n=== Amortized O(1) Demonstration ===\n";
    TwoStackQueue q;
    int N = 10;

    for (int i = 0; i < N; i++) q.enqueue(i);
    cout << "  " << N << " enqueues done (each O(1))\n";
    cout << "  First dequeue triggers transfer of all " << N << " elements\n";
    cout << "  Subsequent dequeues are O(1)\n";

    int ops = 0;
    while (!q.isEmpty()) {
        cout << "  dequeue → " << q.dequeue() << "  (op " << ++ops << ")\n";
    }
    cout << "  Total: " << N << " dequeues, total work = " << N << " * 3 = O(n)\n";
    cout << "  Amortized per op = O(1)\n";
}

int main() {
    testTwoStackQueue();
    testTwoQueueStack();
    demonstrateAmortized();
    return 0;
}
