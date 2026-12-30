/*
 * The head Pointer - Why It's Sacred
 * Theory code from the "LL" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

namespace wrong_by_value {
void insertAtBeginning(Node* head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    head = newNode;  // local copy changed, original head unchanged!
}
}

namespace by_reference {
void insertAtBeginning(Node*& head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    head = newNode;  // actual head modified!
}
}

namespace by_return {
Node* insertAtBeginning(Node* head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    return newNode;
}
}



int main() {
    Node* head = nullptr;
    wrong_by_value::insertAtBeginning(head, 1);
    assert(head == nullptr);                    // only a copy of the pointer changed
    by_reference::insertAtBeginning(head, 1);
    head = by_return::insertAtBeginning(head, 2);
    assert(head->data == 2 && head->next->data == 1);
    cout << "The head Pointer: all checks passed\n";
    return 0;
}
