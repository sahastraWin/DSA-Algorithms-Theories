/*
=============================================================================
  REVERSE A LINKED LIST (Iterative + Recursive)
=============================================================================
  INTUITION:
  We need to reverse the direction of all next pointers.

  Before: 1 → 2 → 3 → 4 → null
  After:  null ← 1 ← 2 ← 3 ← 4  (head becomes 4)

  Iterative — use THREE pointers: prev, cur, nextNode.
  At each step:
    1. Save next: nextNode = cur->next
    2. Reverse link: cur->next = prev
    3. Advance: prev = cur, cur = nextNode
  After the loop, prev points to the new head.

  Recursive — trust the recursion to reverse the tail first,
  then make head->next->next = head, head->next = nullptr.

  Iterative: TC: O(n), SC: O(1)
  Recursive: TC: O(n), SC: O(n) — call stack depth
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

// Helper to build a list from a vector
Node* buildList(vector<int> vals) {
    Node dummy(0);
    Node* cur = &dummy;
    for (int v : vals) { cur->next = new Node(v); cur = cur->next; }
    return dummy.next;
}

// Helper to print a list
void printList(Node* head) {
    while (head) {
        cout << head->data;
        if (head->next) cout << " -> ";
        head = head->next;
    }
    cout << " -> null\n";
}

// ---- Iterative Reverse ----
Node* reverseIterative(Node* head) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur) {
        Node* nextNode = cur->next;  // 1. save next
        cur->next = prev;            // 2. reverse link
        prev = cur;                  // 3. advance prev
        cur = nextNode;              // 4. advance cur
    }
    return prev;  // new head
}

// ---- Recursive Reverse ----
Node* reverseRecursive(Node* head) {
    if (!head || !head->next) return head;  // base case
    Node* newHead = reverseRecursive(head->next);
    head->next->next = head;  // make next node point back to head
    head->next = nullptr;     // head is now the tail
    return newHead;
}

// ---- Reverse between positions [left, right] (1-indexed) ----
Node* reverseBetween(Node* head, int left, int right) {
    if (!head || left == right) return head;
    Node dummy(0);
    dummy.next = head;
    Node* pre = &dummy;
    for (int i = 1; i < left; i++) pre = pre->next;

    Node* cur = pre->next;
    for (int i = 0; i < right - left; i++) {
        Node* next = cur->next;
        cur->next = next->next;
        next->next = pre->next;
        pre->next = next;
    }
    return dummy.next;
}

// ---- Reverse in groups of k ----
Node* reverseKGroup(Node* head, int k) {
    Node* cur = head;
    int count = 0;
    while (cur && count < k) { cur = cur->next; count++; }
    if (count < k) return head;  // fewer than k nodes left, don't reverse

    Node* prev = nullptr;
    cur = head;
    for (int i = 0; i < k; i++) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    head->next = reverseKGroup(cur, k);  // recursively reverse the rest
    return prev;
}

int main() {
    cout << "===== Iterative Reverse =====\n";
    Node* list1 = buildList({1, 2, 3, 4, 5});
    printList(list1);
    list1 = reverseIterative(list1);
    printList(list1);  // 5 -> 4 -> 3 -> 2 -> 1 -> null

    cout << "\n===== Recursive Reverse =====\n";
    Node* list2 = buildList({1, 2, 3, 4, 5});
    printList(list2);
    list2 = reverseRecursive(list2);
    printList(list2);  // 5 -> 4 -> 3 -> 2 -> 1 -> null

    cout << "\n===== Reverse Between Positions [2, 4] =====\n";
    Node* list3 = buildList({1, 2, 3, 4, 5});
    printList(list3);
    list3 = reverseBetween(list3, 2, 4);
    printList(list3);  // 1 -> 4 -> 3 -> 2 -> 5 -> null

    cout << "\n===== Reverse in Groups of K=2 =====\n";
    Node* list4 = buildList({1, 2, 3, 4, 5, 6});
    printList(list4);
    list4 = reverseKGroup(list4, 2);
    printList(list4);  // 2 -> 1 -> 4 -> 3 -> 6 -> 5 -> null

    cout << "\n===== Reverse in Groups of K=3 =====\n";
    Node* list5 = buildList({1, 2, 3, 4, 5, 6, 7});
    printList(list5);
    list5 = reverseKGroup(list5, 3);
    printList(list5);  // 3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 7 -> null

    return 0;
}
