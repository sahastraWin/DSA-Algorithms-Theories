/*
=============================================================================
  DOUBLY LINKED LIST
=============================================================================
  INTUITION:
  Every node stores TWO pointers: next (forward) and prev (backward).
  null ← [1|•|•] ↔ [2|•|•] ↔ [3|•|•] → null

  Advantages over singly:
    - Can traverse in BOTH directions.
    - Delete a node in O(1) if you have a pointer to it (no need to find prev).
    - Efficient insertion before a given node.

  Think of a subway line where you can go both east and west from any station.

  Insert Head/Tail: TC: O(1), SC: O(1)
  Delete Node:      TC: O(1), SC: O(1)  (given pointer to node)
  Traverse:         TC: O(n), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

struct DoublyLinkedList {
    DNode* head;
    DNode* tail;
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    // Insert at tail: O(1) with tail pointer
    void insertTail(int val) {
        DNode* newNode = new DNode(val);
        if (!tail) { head = tail = newNode; return; }
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }

    // Insert at head: O(1)
    void insertHead(int val) {
        DNode* newNode = new DNode(val);
        if (!head) { head = tail = newNode; return; }
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    // Delete a given node in O(1) — no need to traverse to find prev!
    void deleteNode(DNode* node) {
        if (!node) return;
        if (node->prev) node->prev->next = node->next;
        else            head = node->next;   // node was head
        if (node->next) node->next->prev = node->prev;
        else            tail = node->prev;   // node was tail
        delete node;
    }

    // Delete by value: O(n) to find + O(1) to delete
    void deleteVal(int val) {
        DNode* cur = head;
        while (cur) {
            if (cur->data == val) {
                deleteNode(cur);
                return;
            }
            cur = cur->next;
        }
    }

    // Find node by value: O(n)
    DNode* find(int val) {
        DNode* cur = head;
        while (cur) {
            if (cur->data == val) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    void printForward() {
        DNode* cur = head;
        cout << "null <-> ";
        while (cur) {
            cout << cur->data;
            if (cur->next) cout << " <-> ";
            cur = cur->next;
        }
        cout << " <-> null\n";
    }

    void printBackward() {
        DNode* cur = tail;
        cout << "null <-> ";
        while (cur) {
            cout << cur->data;
            if (cur->prev) cout << " <-> ";
            cur = cur->prev;
        }
        cout << " <-> null\n";
    }
};

int main() {
    DoublyLinkedList dll;

    cout << "===== Insert at Tail =====\n";
    dll.insertTail(10);
    dll.insertTail(20);
    dll.insertTail(30);
    dll.printForward();   // null <-> 10 <-> 20 <-> 30 <-> null

    cout << "\n===== Insert at Head =====\n";
    dll.insertHead(5);
    dll.printForward();   // null <-> 5 <-> 10 <-> 20 <-> 30 <-> null

    cout << "\n===== Print Backward =====\n";
    dll.printBackward();  // null <-> 30 <-> 20 <-> 10 <-> 5 <-> null

    cout << "\n===== Delete by Pointer (O(1)) =====\n";
    DNode* node20 = dll.find(20);
    if (node20) dll.deleteNode(node20);
    dll.printForward();   // null <-> 5 <-> 10 <-> 30 <-> null

    cout << "\n===== Delete by Value =====\n";
    dll.deleteVal(5);   // delete head
    dll.printForward(); // null <-> 10 <-> 30 <-> null
    dll.deleteVal(30);  // delete tail
    dll.printForward(); // null <-> 10 <-> null

    return 0;
}
