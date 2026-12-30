/*
=============================================================================
  SINGLY LINKED LIST
=============================================================================
  INTUITION:
  A singly linked list is a chain of nodes where each node holds data
  and a pointer to the NEXT node. The last node points to nullptr.

  HEAD → [1|•] → [2|•] → [3|•] → [4|null]

  You can only traverse in ONE direction (forward).
  Common operations: insert at head (O(1)), insert at tail (O(n)),
  delete a node, traverse.

  Think of it like a treasure hunt: each clue (node) tells you where the
  next clue is, but you cannot go back.

  Insert Head:  TC: O(1),  SC: O(1)
  Insert Tail:  TC: O(n),  SC: O(1)
  Delete:       TC: O(n),  SC: O(1)
  Traverse:     TC: O(n),  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

struct SinglyLinkedList {
    Node* head;
    SinglyLinkedList() : head(nullptr) {}

    // Insert at head: O(1)
    void insertHead(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    // Insert at tail: O(n)
    void insertTail(int val) {
        Node* newNode = new Node(val);
        if (!head) { head = newNode; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = newNode;
    }

    // Delete by value: O(n)
    void deleteVal(int val) {
        if (!head) return;
        if (head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }
        Node* cur = head;
        while (cur->next && cur->next->data != val)
            cur = cur->next;
        if (cur->next) {
            Node* temp = cur->next;
            cur->next = temp->next;
            delete temp;
        }
    }

    // Get length: O(n)
    int length() {
        int len = 0;
        Node* cur = head;
        while (cur) { len++; cur = cur->next; }
        return len;
    }

    // Search by value: O(n)
    bool search(int val) {
        Node* cur = head;
        while (cur) {
            if (cur->data == val) return true;
            cur = cur->next;
        }
        return false;
    }

    // Traverse and print: O(n)
    void print() {
        Node* cur = head;
        while (cur) {
            cout << cur->data;
            if (cur->next) cout << " -> ";
            cur = cur->next;
        }
        cout << " -> null\n";
    }
};

int main() {
    SinglyLinkedList sll;

    cout << "===== Insert at Tail =====\n";
    sll.insertTail(1);
    sll.insertTail(2);
    sll.insertTail(3);
    sll.print();  // 1 -> 2 -> 3 -> null

    cout << "\n===== Insert at Head =====\n";
    sll.insertHead(0);
    sll.print();  // 0 -> 1 -> 2 -> 3 -> null

    cout << "\n===== Delete Value =====\n";
    sll.deleteVal(2);
    sll.print();  // 0 -> 1 -> 3 -> null

    cout << "\n===== Search =====\n";
    cout << "Search 1: " << (sll.search(1) ? "Found" : "Not found") << "\n";
    cout << "Search 5: " << (sll.search(5) ? "Found" : "Not found") << "\n";

    cout << "\n===== Length =====\n";
    cout << "Length: " << sll.length() << "\n";  // 3

    cout << "\n===== Delete Head and Tail =====\n";
    sll.deleteVal(0);  // delete head
    sll.deleteVal(3);  // delete tail
    sll.print();       // 1 -> null

    return 0;
}
