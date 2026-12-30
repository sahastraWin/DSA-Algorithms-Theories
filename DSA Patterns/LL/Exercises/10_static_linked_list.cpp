/*
=============================================================================
  STATIC LINKED LIST (Array-Based)
=============================================================================
  INTUITION:
  Instead of dynamic memory (new/delete), simulate a linked list using arrays.
  Each "node" is an index into the array.
  data[i] = value at node i
  next[i] = index of next node (-1 means null)

  A "free list" tracks available slots for reuse.

  Advantages:
    - No heap allocation overhead (cache-friendly).
    - Useful in embedded systems or competitive programming where
      dynamic allocation is slow/unavailable.

  Think: instead of pointers (memory addresses), use array indices as
  "virtual pointers".

  Insert Head: TC: O(1), SC: O(1)
  Traverse:    TC: O(n), SC: O(1)
  Space:       O(STATIC_SIZE) — fixed allocation
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int STATIC_SIZE = 20;

struct StaticLinkedList {
    int data[STATIC_SIZE];
    int next[STATIC_SIZE]; // next[i] = index of next node, -1 = null
    int head;              // index of head node (-1 = empty)
    int freeHead;          // index of first free slot

    StaticLinkedList() {
        head = -1;
        // Build the free list: 0 → 1 → 2 → ... → STATIC_SIZE-1 → -1
        for (int i = 0; i < STATIC_SIZE - 1; i++)
            next[i] = i + 1;
        next[STATIC_SIZE - 1] = -1;
        freeHead = 0;
    }

    // Allocate a free slot: O(1)
    int allocate() {
        if (freeHead == -1) return -1;  // out of space
        int idx = freeHead;
        freeHead = next[freeHead];
        return idx;
    }

    // Return slot to free list: O(1)
    void freeSlot(int idx) {
        next[idx] = freeHead;
        freeHead = idx;
    }

    // Insert at head: O(1)
    void insertHead(int val) {
        int idx = allocate();
        if (idx == -1) { cout << "List is full!\n"; return; }
        data[idx] = val;
        next[idx] = head;
        head = idx;
    }

    // Insert at tail: O(n)
    void insertTail(int val) {
        int idx = allocate();
        if (idx == -1) { cout << "List is full!\n"; return; }
        data[idx] = val;
        next[idx] = -1;
        if (head == -1) { head = idx; return; }
        int cur = head;
        while (next[cur] != -1) cur = next[cur];
        next[cur] = idx;
    }

    // Delete by value: O(n)
    void deleteVal(int val) {
        if (head == -1) return;
        if (data[head] == val) {
            int old = head;
            head = next[head];
            freeSlot(old);
            return;
        }
        int cur = head;
        while (next[cur] != -1 && data[next[cur]] != val)
            cur = next[cur];
        if (next[cur] != -1) {
            int old = next[cur];
            next[cur] = next[old];
            freeSlot(old);
        }
    }

    // Search: O(n)
    bool search(int val) {
        int cur = head;
        while (cur != -1) {
            if (data[cur] == val) return true;
            cur = next[cur];
        }
        return false;
    }

    // Print list: O(n)
    void print() {
        int cur = head;
        while (cur != -1) {
            cout << data[cur];
            if (next[cur] != -1) cout << " -> ";
            cur = next[cur];
        }
        cout << " -> null\n";
    }

    // Print internal array state for visualization
    void printArrayState() {
        cout << "Index: ";
        for (int i = 0; i < 8; i++) cout << i << "  ";
        cout << "\nData:  ";
        for (int i = 0; i < 8; i++) cout << data[i] << "  ";
        cout << "\nNext:  ";
        for (int i = 0; i < 8; i++) cout << next[i] << "  ";
        cout << "\nHead=" << head << ", FreeHead=" << freeHead << "\n";
    }
};

int main() {
    StaticLinkedList sl;

    cout << "===== Insert at Head =====\n";
    sl.insertHead(30);
    sl.insertHead(20);
    sl.insertHead(10);
    sl.print();          // 10 -> 20 -> 30 -> null

    cout << "\n===== Insert at Tail =====\n";
    sl.insertTail(40);
    sl.insertTail(50);
    sl.print();          // 10 -> 20 -> 30 -> 40 -> 50 -> null

    cout << "\n===== Internal Array State =====\n";
    sl.printArrayState();

    cout << "\n===== Search =====\n";
    cout << "Search 30: " << (sl.search(30) ? "Found" : "Not found") << "\n";
    cout << "Search 99: " << (sl.search(99) ? "Found" : "Not found") << "\n";

    cout << "\n===== Delete =====\n";
    sl.deleteVal(20);  // delete from middle
    sl.print();        // 10 -> 30 -> 40 -> 50 -> null

    sl.deleteVal(10);  // delete head
    sl.print();        // 30 -> 40 -> 50 -> null

    sl.deleteVal(50);  // delete tail
    sl.print();        // 30 -> 40 -> null

    cout << "\n===== Array State After Deletions (slots reused) =====\n";
    sl.printArrayState();

    return 0;
}
