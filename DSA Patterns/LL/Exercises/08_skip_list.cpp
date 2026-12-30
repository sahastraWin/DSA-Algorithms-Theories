/*
=============================================================================
  SKIP LIST
=============================================================================
  INTUITION:
  A skip list has MULTIPLE LEVELS of linked lists.
  Level 0: a full sorted linked list (all elements).
  Level 1: a "fast lane" with roughly every 2nd element.
  Level 2: even sparser — every 4th element.
  ...and so on.

  To SEARCH for x:
    Start at the topmost level.
    Move right if the next node <= x, else drop down one level.
    Repeat until you find x or determine it's absent.

  Random coin flips decide how many levels a new node gets promoted to.
  Expected height of any node = O(log n).

  Think of express trains: Level 2 is the express that skips most stations,
  Level 1 is a local express, Level 0 is the local that stops everywhere.
  You start on the fastest track and switch to slower ones to zero in.

  Search / Insert / Delete: TC: O(log n) expected
  SC: O(n log n) for all levels
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXLEVEL = 4;

struct SkipNode {
    int data;
    vector<SkipNode*> forward;
    SkipNode(int val, int level) : data(val), forward(level + 1, nullptr) {}
};

struct SkipList {
    SkipNode* header;
    int level;

    SkipList() {
        level = 0;
        header = new SkipNode(INT_MIN, MAXLEVEL);
    }

    int randomLevel() {
        int lvl = 0;
        while ((rand() % 2) && lvl < MAXLEVEL) lvl++;
        return lvl;
    }

    void insert(int val) {
        vector<SkipNode*> update(MAXLEVEL + 1, nullptr);
        SkipNode* cur = header;
        for (int i = level; i >= 0; i--) {
            while (cur->forward[i] && cur->forward[i]->data < val)
                cur = cur->forward[i];
            update[i] = cur;
        }
        int newLevel = randomLevel();
        if (newLevel > level) {
            for (int i = level + 1; i <= newLevel; i++)
                update[i] = header;
            level = newLevel;
        }
        SkipNode* newNode = new SkipNode(val, newLevel);
        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }

    bool search(int val) {
        SkipNode* cur = header;
        for (int i = level; i >= 0; i--)
            while (cur->forward[i] && cur->forward[i]->data < val)
                cur = cur->forward[i];
        cur = cur->forward[0];
        return cur && cur->data == val;
    }

    void remove(int val) {
        vector<SkipNode*> update(MAXLEVEL + 1, nullptr);
        SkipNode* cur = header;
        for (int i = level; i >= 0; i--) {
            while (cur->forward[i] && cur->forward[i]->data < val)
                cur = cur->forward[i];
            update[i] = cur;
        }
        cur = cur->forward[0];
        if (!cur || cur->data != val) return;
        for (int i = 0; i <= level; i++) {
            if (update[i]->forward[i] != cur) break;
            update[i]->forward[i] = cur->forward[i];
        }
        delete cur;
        while (level > 0 && !header->forward[level]) level--;
    }

    void print() {
        cout << "Skip List (all levels):\n";
        for (int i = level; i >= 0; i--) {
            SkipNode* cur = header->forward[i];
            cout << "  Level " << i << ": ";
            while (cur) { cout << cur->data << " "; cur = cur->forward[i]; }
            cout << "\n";
        }
    }
};

int main() {
    srand(42);
    SkipList sl;

    cout << "===== Insert Elements =====\n";
    for (int v : {3, 6, 7, 9, 12, 17, 19, 26}) sl.insert(v);
    sl.print();

    cout << "\n===== Search =====\n";
    for (int v : {7, 19, 15, 26, 1}) {
        cout << "Search " << v << ": "
             << (sl.search(v) ? "Found" : "Not found") << "\n";
    }

    cout << "\n===== Delete and Search Again =====\n";
    sl.remove(19);
    cout << "After deleting 19:\n";
    sl.print();
    cout << "Search 19: " << (sl.search(19) ? "Found" : "Not found") << "\n";

    return 0;
}
