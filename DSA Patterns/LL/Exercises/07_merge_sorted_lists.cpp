/*
=============================================================================
  MERGE TWO SORTED LINKED LISTS
=============================================================================
  INTUITION:
  Given two sorted lists, merge them into one sorted list.

  Use a dummy head to simplify edge cases.
  Use a pointer 'tail' to build the result list.
  At each step, pick the SMALLER head from the two lists and attach it.
  When one list is exhausted, attach the rest of the other.

  This is the merge step of Merge Sort, but for linked lists.
  Think: merging two sorted stacks of papers by always taking the top
  (smallest) page from whichever stack has the smaller top.

  TC: O(n + m)  — n and m are lengths of l1 and l2
  SC: O(1)      — no new nodes, just re-linking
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

// Merge two sorted lists (iterative)
Node* mergeSortedLists(Node* l1, Node* l2) {
    Node dummy(0);
    Node* tail = &dummy;
    while (l1 && l2) {
        if (l1->data <= l2->data) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }
    tail->next = l1 ? l1 : l2;  // attach remaining
    return dummy.next;
}

// Merge two sorted lists (recursive)
Node* mergeSortedRecursive(Node* l1, Node* l2) {
    if (!l1) return l2;
    if (!l2) return l1;
    if (l1->data <= l2->data) {
        l1->next = mergeSortedRecursive(l1->next, l2);
        return l1;
    } else {
        l2->next = mergeSortedRecursive(l1, l2->next);
        return l2;
    }
}

// Merge K sorted lists using priority queue
Node* mergeKSortedLists(vector<Node*>& lists) {
    // Min-heap: (value, node*)
    auto cmp = [](Node* a, Node* b) { return a->data > b->data; };
    priority_queue<Node*, vector<Node*>, decltype(cmp)> pq(cmp);

    for (Node* head : lists)
        if (head) pq.push(head);

    Node dummy(0);
    Node* tail = &dummy;
    while (!pq.empty()) {
        Node* cur = pq.top(); pq.pop();
        tail->next = cur;
        tail = tail->next;
        if (cur->next) pq.push(cur->next);
    }
    return dummy.next;
}

int main() {
    cout << "===== Merge Two Sorted Lists (Iterative) =====\n";
    Node* l1 = buildList({1, 3, 5, 7});
    Node* l2 = buildList({2, 4, 6, 8});
    cout << "L1: "; printList(l1);
    cout << "L2: "; printList(l2);
    Node* merged = mergeSortedLists(l1, l2);
    cout << "Merged: "; printList(merged);

    cout << "\n===== Merge Two Sorted Lists (Recursive) =====\n";
    Node* l3 = buildList({1, 3, 5});
    Node* l4 = buildList({2, 4, 6});
    cout << "L1: "; printList(l3);
    cout << "L2: "; printList(l4);
    Node* merged2 = mergeSortedRecursive(l3, l4);
    cout << "Merged: "; printList(merged2);

    cout << "\n===== Edge Cases =====\n";
    Node* empty = nullptr;
    Node* l5 = buildList({1, 2, 3});
    cout << "Merge with empty: "; printList(mergeSortedLists(empty, l5));

    cout << "\n===== Merge K Sorted Lists =====\n";
    vector<Node*> lists = {
        buildList({1, 4, 7}),
        buildList({2, 5, 8}),
        buildList({3, 6, 9})
    };
    for (int i = 0; i < (int)lists.size(); i++) {
        cout << "List " << i << ": "; printList(lists[i]);
    }
    Node* kMerged = mergeKSortedLists(lists);
    cout << "K-Merged: "; printList(kMerged);
    // Expected: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9

    return 0;
}
