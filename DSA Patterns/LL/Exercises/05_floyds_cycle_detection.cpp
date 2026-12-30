/*
=============================================================================
  FLOYD'S CYCLE DETECTION (Slow & Fast Pointers)
=============================================================================
  INTUITION:
  Use two pointers: slow (moves 1 step) and fast (moves 2 steps).
  If there's a CYCLE, the fast pointer will eventually lap the slow pointer
  and they will MEET inside the cycle.
  If there's NO cycle, fast will reach nullptr.

  Think of two runners on a circular track: the faster one will eventually
  catch up and lap the slower one.

  To find the START of the cycle:
    After slow and fast meet inside the cycle,
    reset one pointer to head.
    Move both one step at a time — they meet at the cycle start.
    (Mathematical proof: distance from head to cycle start = distance from
    meeting point to cycle start, going forward in the cycle.)

  hasCycle:          TC: O(n), SC: O(1)
  detectCycleStart:  TC: O(n), SC: O(1)
  cycleLength:       TC: O(n), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

// Detect if cycle exists
bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

// Find start of cycle (nullptr if no cycle)
Node* detectCycleStart(Node* head) {
    Node* slow = head;
    Node* fast = head;
    bool found = false;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { found = true; break; }
    }
    if (!found) return nullptr;
    slow = head;  // reset slow to head
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    return slow;  // cycle start
}

// Find length of the cycle
int cycleLength(Node* head) {
    Node* slow = head;
    Node* fast = head;
    bool found = false;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { found = true; break; }
    }
    if (!found) return 0;
    int len = 1;
    fast = fast->next;
    while (slow != fast) { fast = fast->next; len++; }
    return len;
}

// Build a list and manually create a cycle at a given node index (0-based)
// Returns head. cyclePos = -1 means no cycle.
Node* buildListWithCycle(vector<int> vals, int cyclePos) {
    if (vals.empty()) return nullptr;
    vector<Node*> nodes;
    for (int v : vals) nodes.push_back(new Node(v));
    for (int i = 0; i < (int)nodes.size() - 1; i++)
        nodes[i]->next = nodes[i + 1];
    if (cyclePos >= 0 && cyclePos < (int)nodes.size())
        nodes.back()->next = nodes[cyclePos]; // create cycle
    return nodes[0];
}

int main() {
    cout << "===== No Cycle =====\n";
    Node* list1 = buildListWithCycle({1, 2, 3, 4, 5}, -1);
    cout << "Has cycle: " << (hasCycle(list1) ? "Yes" : "No") << "\n"; // No
    Node* start1 = detectCycleStart(list1);
    cout << "Cycle start: " << (start1 ? to_string(start1->data) : "None") << "\n";
    cout << "Cycle length: " << cycleLength(list1) << "\n"; // 0

    cout << "\n===== Cycle at index 1 (value 2) =====\n";
    // 1 -> 2 -> 3 -> 4 -> (back to 2)
    Node* list2 = buildListWithCycle({1, 2, 3, 4}, 1);
    cout << "Has cycle: " << (hasCycle(list2) ? "Yes" : "No") << "\n"; // Yes
    Node* start2 = detectCycleStart(list2);
    cout << "Cycle start value: " << (start2 ? to_string(start2->data) : "None") << "\n"; // 2
    cout << "Cycle length: " << cycleLength(list2) << "\n"; // 3

    cout << "\n===== Cycle at index 0 (full cycle at head) =====\n";
    // 1 -> 2 -> 3 -> (back to 1)
    Node* list3 = buildListWithCycle({1, 2, 3}, 0);
    cout << "Has cycle: " << (hasCycle(list3) ? "Yes" : "No") << "\n"; // Yes
    Node* start3 = detectCycleStart(list3);
    cout << "Cycle start value: " << (start3 ? to_string(start3->data) : "None") << "\n"; // 1
    cout << "Cycle length: " << cycleLength(list3) << "\n"; // 3

    cout << "\n===== Single node, no cycle =====\n";
    Node* single = new Node(42);
    cout << "Has cycle: " << (hasCycle(single) ? "Yes" : "No") << "\n"; // No

    return 0;
}
