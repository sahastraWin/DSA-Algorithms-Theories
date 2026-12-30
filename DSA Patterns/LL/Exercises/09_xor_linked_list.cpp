/*
=============================================================================
  XOR LINKED LIST
=============================================================================
  INTUITION:
  In a normal doubly linked list, each node stores BOTH prev AND next pointers,
  costing 2 pointer spaces.

  XOR trick: store only ONE value = XOR(prev_address, next_address).
    npx[i] = addr(prev) XOR addr(next)

  To get next from node i given you came from prev:
    next = npx[i] XOR addr(prev)    (XOR cancels out prev, leaves next)

  To get prev from node i given you came from next:
    prev = npx[i] XOR addr(next)    (XOR cancels out next, leaves prev)

  Memory saving: 1 pointer per node instead of 2.
  Think: XOR is its own inverse. a XOR b XOR b = a. So if you know one end,
  you can always recover the other.

  NOTE: Uses raw pointer arithmetic. Cannot use smart pointers here.

  Insert: TC: O(1), SC: O(1) per node (saves one pointer vs doubly LL)
  Traverse: TC: O(n), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct XORNode {
    int data;
    uintptr_t npx;  // XOR of prev and next addresses
    XORNode(int val) : data(val), npx(0) {}
};

// XOR two node pointers
XORNode* xorPtr(XORNode* a, XORNode* b) {
    return (XORNode*)((uintptr_t)a ^ (uintptr_t)b);
}

struct XORLinkedList {
    XORNode* head;
    XORNode* tail;
    XORLinkedList() : head(nullptr), tail(nullptr) {}

    // Insert at head: O(1)
    void insertHead(int val) {
        XORNode* newNode = new XORNode(val);
        newNode->npx = (uintptr_t)nullptr ^ (uintptr_t)head;
        if (head) {
            // old head's prev was null; now prev = newNode
            XORNode* oldHeadNext = xorPtr(nullptr, (XORNode*)head->npx);
            head->npx = (uintptr_t)newNode ^ (uintptr_t)oldHeadNext;
        }
        head = newNode;
        if (!tail) tail = newNode;
    }

    // Insert at tail: O(1)
    void insertTail(int val) {
        XORNode* newNode = new XORNode(val);
        newNode->npx = (uintptr_t)tail ^ (uintptr_t)nullptr;
        if (tail) {
            // old tail's next was null; now next = newNode
            XORNode* oldTailPrev = xorPtr(nullptr, (XORNode*)tail->npx);
            tail->npx = (uintptr_t)oldTailPrev ^ (uintptr_t)newNode;
        }
        tail = newNode;
        if (!head) head = newNode;
    }

    // Traverse forward
    void printForward() {
        XORNode* cur = head;
        XORNode* prev = nullptr;
        cout << "Forward: ";
        while (cur) {
            cout << cur->data << " ";
            XORNode* next = xorPtr(prev, (XORNode*)cur->npx);
            prev = cur;
            cur = next;
        }
        cout << "\n";
    }

    // Traverse backward
    void printBackward() {
        XORNode* cur = tail;
        XORNode* next = nullptr;
        cout << "Backward: ";
        while (cur) {
            cout << cur->data << " ";
            XORNode* prev = xorPtr(next, (XORNode*)cur->npx);
            next = cur;
            cur = prev;
        }
        cout << "\n";
    }

    // Get value at index k: O(k)
    int get(int k) {
        XORNode* cur = head;
        XORNode* prev = nullptr;
        for (int i = 0; i < k && cur; i++) {
            XORNode* next = xorPtr(prev, (XORNode*)cur->npx);
            prev = cur;
            cur = next;
        }
        return cur ? cur->data : -1;
    }
};

int main() {
    XORLinkedList xorList;

    cout << "===== Insert at Tail =====\n";
    xorList.insertTail(10);
    xorList.insertTail(20);
    xorList.insertTail(30);
    xorList.insertTail(40);
    xorList.printForward();   // Forward: 10 20 30 40
    xorList.printBackward();  // Backward: 40 30 20 10

    cout << "\n===== Insert at Head =====\n";
    xorList.insertHead(5);
    xorList.printForward();   // Forward: 5 10 20 30 40
    xorList.printBackward();  // Backward: 40 30 20 10 5

    cout << "\n===== Random Access =====\n";
    cout << "get(0) = " << xorList.get(0) << "\n"; // 5
    cout << "get(2) = " << xorList.get(2) << "\n"; // 20
    cout << "get(4) = " << xorList.get(4) << "\n"; // 40

    cout << "\n===== Memory Efficiency =====\n";
    cout << "Each XOR node uses 1 pointer (npx) instead of 2 (prev + next)\n";
    cout << "Savings per node: " << sizeof(uintptr_t) << " bytes\n";

    return 0;
}
