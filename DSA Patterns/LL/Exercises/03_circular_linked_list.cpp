/*
=============================================================================
  CIRCULAR LINKED LIST
=============================================================================
  INTUITION:
  Just like a singly linked list, but the LAST node's next pointer points
  back to the HEAD (instead of nullptr).

  HEAD → [1|•] → [2|•] → [3|•] → [4|•] ─┐
           ↑_________________________________│

  Use cases: Round-robin scheduling, circular buffer, Josephus problem.
  Think of kids passing a ball in a circle — it never "ends".

  Traversal: stop when we reach head again (not nullptr).

  Insert Tail: TC: O(n), SC: O(1)
  Traverse:    TC: O(n), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

struct CircularLinkedList {
    Node* head;
    CircularLinkedList() : head(nullptr) {}

    // Insert at tail: O(n)
    void insertTail(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            head->next = head;  // point to itself
            return;
        }
        Node* cur = head;
        while (cur->next != head) cur = cur->next;
        cur->next = newNode;
        newNode->next = head;  // new tail points back to head
    }

    // Insert at head: O(n) — need to find tail to update its next
    void insertHead(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            head->next = head;
            return;
        }
        Node* cur = head;
        while (cur->next != head) cur = cur->next;
        newNode->next = head;
        cur->next = newNode;  // old tail now points to new head
        head = newNode;
    }

    // Delete by value: O(n)
    void deleteVal(int val) {
        if (!head) return;
        // Only one node
        if (head->data == val && head->next == head) {
            delete head;
            head = nullptr;
            return;
        }
        // Find tail and the node before the target
        Node* cur = head;
        Node* prev = nullptr;
        do {
            if (cur->data == val) {
                if (prev) prev->next = cur->next;
                else {
                    // deleting head: find tail first
                    Node* tail = head;
                    while (tail->next != head) tail = tail->next;
                    head = head->next;
                    tail->next = head;
                }
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != head);
    }

    // Josephus simulation: n people in circle, every k-th is eliminated
    int josephus(int k) {
        if (!head) return -1;
        Node* cur = head;
        while (cur->next != cur) {
            // Move k-1 steps ahead
            for (int i = 0; i < k - 1; i++) cur = cur->next;
            Node* toDelete = cur->next;
            cur->next = toDelete->next;
            cout << "Eliminated: " << toDelete->data << "\n";
            delete toDelete;
            cur = cur->next;
        }
        int survivor = cur->data;
        delete cur;
        head = nullptr;
        return survivor;
    }

    void print() {
        if (!head) { cout << "(empty)\n"; return; }
        Node* cur = head;
        do {
            cout << cur->data << " -> ";
            cur = cur->next;
        } while (cur != head);
        cout << "(back to head)\n";
    }

    int length() {
        if (!head) return 0;
        int len = 0;
        Node* cur = head;
        do { len++; cur = cur->next; } while (cur != head);
        return len;
    }
};

int main() {
    CircularLinkedList cll;

    cout << "===== Insert at Tail =====\n";
    cll.insertTail(1);
    cll.insertTail(2);
    cll.insertTail(3);
    cll.insertTail(4);
    cll.print();   // 1 -> 2 -> 3 -> 4 -> (back to head)

    cout << "\n===== Insert at Head =====\n";
    cll.insertHead(0);
    cll.print();   // 0 -> 1 -> 2 -> 3 -> 4 -> (back to head)

    cout << "\nLength: " << cll.length() << "\n";  // 5

    cout << "\n===== Delete Value =====\n";
    cll.deleteVal(2);
    cll.print();   // 0 -> 1 -> 3 -> 4 -> (back to head)

    cout << "\n===== Josephus Problem (n=5, k=2) =====\n";
    CircularLinkedList josLL;
    for (int i = 1; i <= 5; i++) josLL.insertTail(i);
    josLL.print();
    int survivor = josLL.josephus(2);
    cout << "Survivor: " << survivor << "\n";  // 3

    return 0;
}
