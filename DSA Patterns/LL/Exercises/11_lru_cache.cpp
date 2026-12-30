/*
=============================================================================
  LRU CACHE (HashMap + Doubly Linked List)
=============================================================================
  INTUITION:
  LRU = Least Recently Used. When the cache is full, evict the item that
  was used LEAST RECENTLY.

  Design:
    - Doubly Linked List: most recently used at FRONT (near head),
      least recently used at BACK (near tail).
    - HashMap: key → pointer to that node in the list (for O(1) lookup).

  GET(key):
    - If key not in map → return -1.
    - Move node to front (mark as recently used).
    - Return value.

  PUT(key, val):
    - If key exists → update value, move to front.
    - If key is new:
        - If cache full → remove the tail node (LRU item) from list and map.
        - Insert new node at front, add to map.

  Think: the list is sorted by "time of last use" — recently used items
  float to the front. The hashmap gives you instant access to any item's node.

  GET: TC: O(1)
  PUT: TC: O(1)
  SC:  O(capacity)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct LRUNode {
    int key, val;
    LRUNode* prev;
    LRUNode* next;
    LRUNode(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

struct LRUCache {
    int capacity;
    unordered_map<int, LRUNode*> mp;  // key → node pointer
    LRUNode* head;  // dummy head (most recently used side)
    LRUNode* tail;  // dummy tail (least recently used side)

    LRUCache(int cap) : capacity(cap) {
        head = new LRUNode(0, 0);  // dummy
        tail = new LRUNode(0, 0);  // dummy
        head->next = tail;
        tail->prev = head;
    }

    void removeNode(LRUNode* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertFront(LRUNode* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) return -1;
        LRUNode* node = mp[key];
        removeNode(node);
        insertFront(node);  // mark as recently used
        return node->val;
    }

    void put(int key, int val) {
        if (mp.find(key) != mp.end()) {
            mp[key]->val = val;
            removeNode(mp[key]);
            insertFront(mp[key]);
            return;
        }
        if ((int)mp.size() == capacity) {
            LRUNode* lru = tail->prev;  // least recently used
            removeNode(lru);
            mp.erase(lru->key);
            delete lru;
        }
        LRUNode* newNode = new LRUNode(key, val);
        insertFront(newNode);
        mp[key] = newNode;
    }

    void printCache() {
        LRUNode* cur = head->next;
        cout << "[MRU] ";
        while (cur != tail) {
            cout << "(" << cur->key << ":" << cur->val << ")";
            if (cur->next != tail) cout << " <-> ";
            cur = cur->next;
        }
        cout << " [LRU]\n";
    }
};

int main() {
    cout << "===== LRU Cache Capacity=2 =====\n";
    LRUCache lru(2);
    lru.put(1, 1); cout << "put(1,1): "; lru.printCache();
    lru.put(2, 2); cout << "put(2,2): "; lru.printCache();
    cout << "get(1) = " << lru.get(1) << "    "; lru.printCache();  // 1 moves to front
    lru.put(3, 3); cout << "put(3,3): "; lru.printCache();          // evicts key 2
    cout << "get(2) = " << lru.get(2) << "    "; lru.printCache();  // -1 (evicted)
    lru.put(4, 4); cout << "put(4,4): "; lru.printCache();          // evicts key 1
    cout << "get(1) = " << lru.get(1) << "    "; lru.printCache();  // -1 (evicted)
    cout << "get(3) = " << lru.get(3) << "    "; lru.printCache();  // 3
    cout << "get(4) = " << lru.get(4) << "    "; lru.printCache();  // 4

    cout << "\n===== LRU Cache Capacity=3 =====\n";
    LRUCache lru2(3);
    lru2.put(1, 10); lru2.put(2, 20); lru2.put(3, 30);
    cout << "After putting 1,2,3: "; lru2.printCache();
    lru2.get(1);  // access 1
    cout << "After get(1): "; lru2.printCache();
    lru2.put(4, 40);  // evicts 2 (LRU)
    cout << "After put(4): "; lru2.printCache();
    cout << "get(2) = " << lru2.get(2) << " (evicted)\n";  // -1

    return 0;
}
