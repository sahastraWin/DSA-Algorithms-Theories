# 📘 Linked List — Algorithms and Programs

> 🎯 After these notes you can code the basic lists, the classic pointer problems and advanced structures such as the skip list, LRU cache and dancing links.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Lists: 1-3"] --> B["Classic problems: 4-7"]
  B --> C["Skip, XOR, static: 8-10"]
  C --> D["Link-cut, DLX: 11-12"]
  B --> E["LRU, blocks: 13-14"]
```

## 🟡 BASICS

### 1. Singly Linked List

**Theory:** Linear sequence of nodes where each node holds data + pointer to next. One-directional traversal only. Dynamic size — no pre-allocation needed.

- Insert/Delete at head: O(1) | Search: O(n)

```cpp
struct Node {
    int data;
    Node* next;
    Node(int x) : data(x), next(nullptr) {}
};
// Traverse:
Node* cur = head;
while(cur) { cur = cur->next; }
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/01_singly_linked_list.cpp`

```cpp file="LL/Exercises/01_singly_linked_list.cpp"
```

### 2. Doubly Linked List

**Theory:** Each node has prev + next pointers. Allows bidirectional traversal. Deletion of a given node is O(1) (no need to find previous node separately).

- Extra memory per node but far more flexible.

```cpp
struct Node {
    int data;
    Node *prev, *next;
};
// Delete node p:
if(p->prev) p->prev->next = p->next;
if(p->next) p->next->prev = p->prev;
delete p;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/02_doubly_linked_list.cpp`

```cpp file="LL/Exercises/02_doubly_linked_list.cpp"
```

### 3. Circular Linked List

**Theory:** The tail's next points back to head (singly) or head's prev points to tail (doubly). No null terminator. Useful for round-robin scheduling, circular buffers.

```cpp
// Singly circular — insert at end:
Node* newNode = new Node(x);
if(!head) { head = newNode; newNode->next = head; }
else {
    Node* tail = head;
    while(tail->next != head) tail = tail->next;
    tail->next = newNode;
    newNode->next = head;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/03_circular_linked_list.cpp`

```cpp file="LL/Exercises/03_circular_linked_list.cpp"
```

## 🔴 CLASSIC PROBLEMS

### 4. Reverse a Linked List

**Theory:** Iteratively reverse pointer directions. Maintain three pointers: prev, cur, next. At each step, point cur->next backward, then advance all three.

- Time: O(n) | Space: O(1)

```cpp
Node *prev = nullptr, *cur = head;
while(cur) {
    Node* nxt = cur->next;
    cur->next = prev;
    prev = cur;
    cur = nxt;
}
head = prev;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/04_reverse_linked_list.cpp`

```cpp file="LL/Exercises/04_reverse_linked_list.cpp"
```

### 5. Floyd's Cycle Finding

**Theory:** Use slow (1 step) and fast (2 steps) pointers. If a cycle exists, they'll eventually meet inside it. To find cycle start: after meeting, reset one pointer to head — move both 1 step at a time — they meet at cycle entry.

- Time: O(n) | Space: O(1) 🐢🐇

```cpp
Node *slow = head, *fast = head;
while(fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
    if(slow == fast) { /* cycle exists */ break; }
}
// Find entry:
slow = head;
while(slow != fast) { slow = slow->next; fast = fast->next; }
// slow == fast == cycle start
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/05_floyds_cycle_detection.cpp`

```cpp file="LL/Exercises/05_floyds_cycle_detection.cpp"
```

### 6. Find Middle Node

**Theory:** Again slow + fast pointers. Fast moves 2 steps, slow moves 1. When fast reaches end, slow is at the middle. For even length, gives the second middle.

- Time: O(n) | Space: O(1)

```cpp
Node *slow = head, *fast = head;
while(fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
}
// slow = middle node
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/06_find_middle_node.cpp`

```cpp file="LL/Exercises/06_find_middle_node.cpp"
```

#### 🎤 Interview Q&A

**❓ Which middle does the fast/slow method return for an even length?**

It depends on the loop condition. With while (fast && fast->next) both starting at the head, slow ends on the second middle, for 1-2-3-4 on 3. With while (fast->next && fast->next->next) it ends on the first middle, 2. For splitting a list in merge sort I need the first middle, because otherwise a list of two nodes is split into two and zero nodes and the recursion never ends. I always test the code with two nodes.

### 7. Merge Sorted Lists

**Theory:** Classic two-pointer merge. Compare heads of both lists, pick the smaller one, advance that pointer. Attach remaining list at end. Foundation of Merge Sort on linked lists.

- Time: O(n+m) | Space: O(1)

```cpp
Node* merge(Node* a, Node* b) {
    if(!a) return b;
    if(!b) return a;
    if(a->data <= b->data) {
        a->next = merge(a->next, b);
        return a;
    }
    b->next = merge(a, b->next);
    return b;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/07_merge_sorted_lists.cpp`

```cpp file="LL/Exercises/07_merge_sorted_lists.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you merge K sorted lists, and why not one after another?**

Merging one after another touches the first list again in every round, O(N·K) in total. With a min-heap that holds the current head of every list, each of the N nodes is pushed and popped once, O(N log K), with O(K) memory. Merging in pairs, like the levels of merge sort, is also O(N log K) and needs no heap. Both reuse the nodes, so no new list is allocated.

## ⚡ ADVANCED CP

### 8. Skip List

**Theory:** A probabilistic data structure with multiple layers of linked lists. Bottom layer = full list. Upper layers = express lanes (skip over many nodes). Each node is promoted to higher level with probability 0.5. Achieves O(log n) search/insert on average — like a balanced BST but simpler to implement.

- Time: O(log n) avg | Space: O(n log n)

```cpp
// Core idea — node structure:
struct SkipNode {
    int val;
    vector<SkipNode*> forward; // forward[i] = next at level i
    SkipNode(int v, int lvl) : val(v), forward(lvl, nullptr) {}
};
// Search: start from highest level, go right or drop down
```

> 💡 Rarely implemented from scratch in CP — know the concept. Used in Redis, LevelDB internally.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/08_skip_list.cpp`

```cpp file="LL/Exercises/08_skip_list.cpp"
```

#### 🎤 Interview Q&A

**❓ Why would someone choose a skip list over a balanced tree?**

A skip list has several levels, and each node is promoted to the next level with probability 1/2. Search starts at the top, moves right while possible and then goes down, so the expected time is O(log N). Insert and delete only change some forward pointers; there are no rotations. This makes the code shorter and much easier to use with several threads, because changes are local. Range scans are a walk on the lowest level. Redis uses it for sorted sets. The bounds are expected, not guaranteed.

### 9. XOR Linked List

**Theory:** Store prev XOR next in a single pointer field. To traverse: XOR current node's field with the previous address gives next address. Halves memory usage vs doubly LL.

- Memory trick: node->both = prev ^ next

```cpp
// Traverse forward:
Node *prev = nullptr, *cur = head;
while(cur) {
    Node* next = (Node*)((uintptr_t)cur->both ^ (uintptr_t)prev);
    prev = cur;
    cur = next;
}
```

> ⚠️ Not safe with modern garbage collectors. Used in systems/embedded programming and theory.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/09_xor_linked_list.cpp`

```cpp file="LL/Exercises/09_xor_linked_list.cpp"
```

### 10. Static Linked List

**Theory:** Simulate a linked list using arrays instead of pointers. next[i] stores the index of the next element. Avoids dynamic memory allocation overhead — cache-friendly, useful in competitive programming.

- data[] stores values, next[] stores next index, -1 = null

```cpp
int data[MAXN], nxt[MAXN], head = -1, cnt = 0;

// Insert at head:
data[cnt] = x;
nxt[cnt] = head;
head = cnt++;

// Traverse:
for(int i = head; i != -1; i = nxt[i])
    cout << data[i];
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/10_static_linked_list.cpp`

```cpp file="LL/Exercises/10_static_linked_list.cpp"
```

## 🧩 COMPLEX STRUCTURES

### 11. Link-Cut Tree

**Theory:** A dynamic tree structure built on Splay Trees. Supports path queries/updates and tree restructuring (link/cut edges) in O(log n) amortized. Represents trees as a set of preferred paths, each stored as a splay tree.

- Operations: link(u,v), cut(u,v), path query(u,v) — all O(log n)

```cpp
// Core operations (conceptual):
access(v);   // make path from v to root a preferred path
makeRoot(v); // re-root the tree at v
link(u, v);  // connect two trees
cut(u, v);   // disconnect edge
```

> 🧠 One of the hardest data structures. Used in dynamic connectivity, online LCA, network flow problems. Full impl is \~100 lines.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/13_link_cut_tree.cpp`

```cpp file="LL/Exercises/13_link_cut_tree.cpp"
```

### 12. Dancing Links (DLX)

**Theory:** Knuth's technique for Algorithm X (exact cover). Uses a circular doubly linked list where removing a node is O(1) and restoring it is also O(1) (the links still remember neighbors). Makes backtracking extremely fast.

- Used for: Sudoku solver, N-Queens, tiling problems

```cpp
// Remove node x from its row (cover):
x->left->right = x->right;
x->right->left = x->left;

// Restore (uncover) — links still intact!
x->left->right = x;
x->right->left = x;
```

> 💡 The magic: deleted nodes retain their pointers — restoration is free!

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/14_dancing_links_dlx.cpp`

```cpp file="LL/Exercises/14_dancing_links_dlx.cpp"
```

## 🟢 APPLICATIONS

### 13. LRU Cache

**Theory:** Least Recently Used cache using HashMap + Doubly Linked List. Map gives O(1) access to nodes. DLL maintains order — most recent at front, least recent at back. On access: move node to front. On insert when full: evict tail.

- Time: O(1) get & put 🏆

```cpp
list<pair<int,int>> dll; // {key, val}
unordered_map<int, list<pair<int,int>>::iterator> mp;

// Get:
auto it = mp[key];
dll.splice(dll.begin(), dll, it); // move to front O(1)
return it->second;

// Evict:
mp.erase(dll.back().first);
dll.pop_back();
```

> 💡 list::splice is O(1) — moves a node without copying. The key trick!

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/11_lru_cache.cpp`

```cpp file="LL/Exercises/11_lru_cache.cpp"
```

#### 🎤 Interview Q&A

**❓ Design an LRU cache with O(1) operations.**

Combine a hash map from key to node with a doubly linked list ordered by last use. get finds the node through the map and moves it to the front. put updates or inserts at the front, and if the capacity is exceeded, it removes the node at the back and erases its key from the map; that is why the node must store the key as well. The list must be doubly linked, so a node can be removed in O(1) without searching for its predecessor. In C++, std::list with splice keeps iterators valid and makes this short.

### 14. Block Decomposition (on LL)

**Theory:** Apply sqrt decomposition to linked list elements. Divide the list into blocks of size √n. Each block has a sorted copy or aggregate value. Updates within a block: O(√n). Allows range queries in O(√n) instead of O(n). Bridges the gap between arrays and trees.

- Time: O(√n) per query/update | Space: O(n)

```cpp
// Conceptual structure:
int block = sqrt(n);
// Each block stores:
//   - pointer to start node
//   - aggregate (sum/min/max)
//   - sorted array (for order queries)

// Range query [l, r]:
// - Partial left block: traverse nodes O(√n)
// - Full middle blocks: use aggregates O(√n)
// - Partial right block: traverse nodes O(√n)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/LL/Exercises/12_block_decomposition_list.cpp`

```cpp file="LL/Exercises/12_block_decomposition_list.cpp"
```

## 🗺️ Quick Reference Cheatsheet

| Algorithm | Time | Key Idea |
|---|---|---|
| Singly LL | O(1) insert head | next pointer only |
| Doubly LL | O(1) delete node | prev + next |
| Circular LL | O(n) insert tail | tail→next = head |
| Reverse | O(n) | 3-pointer flip |
| Floyd's Cycle | O(n) | slow + fast meet |
| Find Middle | O(n) | slow + fast, stop at end |
| Merge Sorted | O(n+m) | compare heads, recurse |
| Skip List | O(log n) avg | probabilistic express lanes |
| XOR List | O(n) | prev⊕next in one field |
| Static LL | O(1) insert | arrays as nodes |
| Link-Cut Tree | O(log n) | splay + preferred paths |
| Dancing Links | O(1) cover/uncover | backtracking exact cover |
| LRU Cache | O(1) | HashMap + DLL + splice |
| Block Decomp | O(√n) | sqrt-sized block aggregates |

