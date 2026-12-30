/*
=============================================================================
  FIND MIDDLE NODE (Slow & Fast Pointers)
=============================================================================
  INTUITION:
  Use slow and fast pointers.
  Slow moves 1 step, fast moves 2 steps.
  When fast reaches the end (null or last node), slow is at the MIDDLE.

  Why? Fast covers twice the distance. So when fast has gone n steps,
  slow has gone n/2 steps → middle of the list.

  For even-length lists, slow lands on the SECOND middle node
  (which is the conventional choice for merge sort on lists).

  Think: if two people start walking, one at normal speed and one double speed,
  when the fast one finishes the track, the slow one is halfway.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

Node* buildList(vector<int> vals) {
    Node dummy(0); Node* cur = &dummy;
    for (int v : vals) { cur->next = new Node(v); cur = cur->next; }
    return dummy.next;
}

void printList(Node* head) {
    while (head) { cout << head->data; if (head->next) cout << " -> "; head = head->next; }
    cout << " -> null\n";
}

// Returns second middle for even-length (standard merge sort choice)
Node* findMiddle(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Returns FIRST middle for even-length
Node* findFirstMiddle(Node* head) {
    Node* slow = head;
    Node* fast = head->next; // start fast one ahead
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Merge Sort using find middle
Node* merge(Node* l1, Node* l2) {
    Node dummy(0); Node* tail = &dummy;
    while (l1 && l2) {
        if (l1->data <= l2->data) { tail->next = l1; l1 = l1->next; }
        else                      { tail->next = l2; l2 = l2->next; }
        tail = tail->next;
    }
    tail->next = l1 ? l1 : l2;
    return dummy.next;
}

Node* mergeSort(Node* head) {
    if (!head || !head->next) return head;
    Node* mid = findFirstMiddle(head);
    Node* right = mid->next;
    mid->next = nullptr;  // split the list
    Node* left = mergeSort(head);
    right = mergeSort(right);
    return merge(left, right);
}

// Check if palindrome using find middle
bool isPalindrome(Node* head) {
    if (!head || !head->next) return true;
    Node* mid = findMiddle(head);
    // Reverse second half
    Node* prev = nullptr, *cur = mid;
    while (cur) { Node* nxt = cur->next; cur->next = prev; prev = cur; cur = nxt; }
    // Compare
    Node* left = head, *right = prev;
    while (right) {
        if (left->data != right->data) return false;
        left = left->next; right = right->next;
    }
    return true;
}

int main() {
    cout << "===== Find Middle (Odd Length) =====\n";
    Node* odd = buildList({1, 2, 3, 4, 5});
    printList(odd);
    cout << "Middle: " << findMiddle(odd)->data << "\n";       // 3
    cout << "First middle: " << findFirstMiddle(odd)->data << "\n"; // 3

    cout << "\n===== Find Middle (Even Length) =====\n";
    Node* even = buildList({1, 2, 3, 4, 5, 6});
    printList(even);
    cout << "Second middle: " << findMiddle(even)->data << "\n";      // 4
    cout << "First middle: " << findFirstMiddle(even)->data << "\n";  // 3

    cout << "\n===== Merge Sort using Find Middle =====\n";
    Node* unsorted = buildList({5, 3, 1, 4, 2});
    printList(unsorted);
    unsorted = mergeSort(unsorted);
    printList(unsorted); // 1 -> 2 -> 3 -> 4 -> 5 -> null

    cout << "\n===== Palindrome Check =====\n";
    for (auto vals : vector<vector<int>>{{1,2,3,2,1}, {1,2,2,1}, {1,2,3}, {1}}) {
        Node* lst = buildList(vals);
        printList(lst);
        cout << "Palindrome: " << (isPalindrome(lst) ? "Yes" : "No") << "\n\n";
    }

    return 0;
}
