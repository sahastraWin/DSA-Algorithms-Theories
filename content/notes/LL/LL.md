# 📘 Linked Lists — Complete Theory

> 🎯 After these notes you can explain nodes, pointers and memory, handle every edge case, and derive the classic pointer techniques such as reversal and cycle detection.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Node = data + pointer"] --> B["Singly, doubly, circular"]
  B --> C["head and NULL checks"]
  C --> D["Reverse"]
  C --> E["Fast / slow pointers"]
  E --> F["Cycle start proof"]
  B --> G["Memory and leaks"]
```

## 🧠 What IS a Linked List, Really?

A Linked List is a linear data structure where elements (called nodes) are stored at non-contiguous memory locations, and each node holds:

1. Data — the actual value
2. Pointer/Reference — address of the next node

> 💡 Think of it like a treasure hunt — each clue (node) tells you where the next clue is. You can't jump to clue #5 directly; you MUST follow the chain.

## 🤔 Why Does Linked List Use class/struct and NOT union?

This is one of the most underrated theory questions. Let's go deep.

### 🔷 struct and class — Why they work:

A node needs to simultaneously hold BOTH:

- A data value (int, char, etc.)
- A pointer to the next node

```text
Node {
    int data;       ← occupies 4 bytes
    Node* next;     ← occupies 8 bytes (on 64-bit)
}
Total = 12 bytes (both exist at the SAME TIME)
```

Both members coexist in memory at the same time. That's exactly what struct/class gives you — all members live simultaneously.

### 🔶 union — Why it FAILS:

In a union, all members share the same memory location. Only ONE member can hold a valid value at a time.

```text
union Node {
    int data;       ←─┐
    Node* next;     ←─┘ SAME memory location!
}
```

If you store data, you destroy next. If you store next, you destroy data. A node can NEVER have both at the same time → LinkedList becomes impossible ❌

### ✅ Summary:

| Feature | struct/class | union |
|---|---|---|
| Members coexist | ✅ Yes | ❌ No |
| Size | Sum of all members | Size of LARGEST member |
| Linked List possible | ✅ Yes | ❌ No |
| Use case | Node definition | Type punning, variant types |

## 🏗️ struct vs class for Node — What's the Difference?

```cpp
struct Node {       // members PUBLIC by default
    int data;
    Node* next;
};

class Node {        // members PRIVATE by default
    public:
    int data;
    Node* next;
};
```

> 🎯 In competitive programming, struct is preferred because members are public by default → less typing. In production/OOP code, class is better for encapsulation.

Both are functionally identical for LinkedList purposes. The only real difference is default access specifier.

## 🧩 Memory Model — The Real Picture

```text
Stack                    Heap
┌─────────┐             ┌──────────────┐ ┌──────────────┐     ┌──────────────┐
│  head   │────────────▶│ data: 10     │────▶│ data: 20     │────▶│ data: 30     │
│ (ptr)   │             │ next: 0x2f4  │     │ next: 0x7a1 │     │ next: NULL   │
└─────────┘             └──────────────┘ └──────────────┘     └──────────────┘
  (local)                  0x1a3 (heap)         0x2f4 (heap) 0x7a1 (heap)
```

> 🔑 Key insight: head itself lives on the stack (or as a class member), but every node lives on the heap (via new / malloc).

## 🆚 Array vs Linked List — The TRUE Mental Model

| Property | Array | Linked List |
|---|---|---|
| Memory layout | Contiguous | Scattered (heap) |
| Access | O(1) random access | O(n) sequential only |
| Insertion at beginning | O(n) — shift all | O(1) — just relink |
| Insertion at end | O(1) amortized | O(n) without tail ptr, O(1) with tail ptr |
| Deletion at beginning | O(n) — shift all | O(1) |
| Cache performance | ✅ Excellent (locality) | ❌ Poor (pointer chasing) |
| Size | Fixed (static) or reallocated | Dynamic, grows node by node |
| Memory overhead | Pure data | Extra pointer per node |
| Binary search | ✅ Possible | ❌ Not possible |
| Reverse traversal | ✅ Easy | ❌ Only with Doubly LL |

> 🚨 Real talk: In modern CPUs, cache misses make linked lists often SLOWER than arrays even for O(1) operations, because the CPU can't prefetch scattered heap memory. Arrays win on hardware, LinkedLists win on algorithm theory.

### 📊 Diagram

➕ In memory the nodes are scattered, and only the pointers keep the order:

```mermaid
flowchart LR
  H["head"] --> A["10"]
  A --> B["20"]
  B --> C["30"]
  C --> N["NULL"]
```

### 🎤 Interview Q&A

**❓ People say insertion in a linked list is O(1). When is that wrong?**

It is O(1) only when I already hold a pointer to the place of insertion, for example the head. If I first have to find a position or a value, the search costs O(N) and dominates. In practice a vector is often faster even for insertion in the middle, because shifting contiguous memory is very fast, while each step in a list may miss the cache. Lists win when nodes are moved between lists, when pointers to elements must stay valid, and in structures such as an LRU cache, where a hash map gives the node directly.

## 🔍 Types of Linked Lists — Theory + Why Each Exists

### 1️⃣ Singly Linked List

```text
[10|*]──▶[20|*]──▶[30|NULL]
```

- Each node has ONE pointer (next)
- Can only traverse forward
- Use when: memory is tight, backward traversal not needed

### 2️⃣ Doubly Linked List

```text
NULL◀─[*|10|*]⟷[*|20|*]⟷[*|30|*]─▶NULL
```

- Each node has TWO pointers (prev + next)
- Can traverse both directions
- Extra memory: 1 extra pointer per node
- Use when: need backward traversal, LRU Cache, browser history
- Deletion is O(1) if you have the node pointer (no need to find prev)

### 3️⃣ Circular Linked List

```text
[10|*]──▶[20|*]──▶[30|*]
  ▲_________________________|
```

- Last node points back to head (not NULL)
- No NULL anywhere in the chain
- Use when: Round-robin scheduling, circular buffers, multiplayer games (turns)

> ⚠️ Edge case brain teaser: How do you detect the END of a circular LL during traversal? You can't check for NULL! You must check current == head (or use a visited flag / Floyd's algorithm).

### 4️⃣ Doubly Circular Linked List

- Both prev and next are circular
- Used in: std::list in C++ STL internally!

## 🎯 The head Pointer — Why It's Sacred

head is the ONLY entry point to your entire list. If you lose head:

- You lose access to ALL nodes ❌
- All those heap-allocated nodes become memory leaks 🔴

> 💡 This is why in every LinkedList function, you either:

- Pass head by reference (Node\*& head) so you can modify it
- Or return the new head after modification

```cpp
// ❌ Wrong — head modification lost after function returns
void insertAtBeginning(Node* head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    head = newNode;  // local copy changed, original head unchanged!
}

// ✅ Correct — pass by reference
void insertAtBeginning(Node*& head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    head = newNode;  // actual head modified!
}

// ✅ Also correct — return new head
Node* insertAtBeginning(Node* head, int val) {
    Node* newNode = new Node(val);
    newNode->next = head;
    return newNode;
}
```

> 📁 Runnable file: `DSA Patterns/LL/Theory/01_Head_Pointer_by_Reference.cpp`

### 🎤 Interview Q&A

**❓ Why pass the head as `Node*&` or return the new head?**

A pointer parameter is a copy. Changing `head->next` changes the shared node, but assigning `head = newNode` changes only the local copy, and the caller still sees the old head. With a reference to the pointer the function changes the caller's variable. Returning the new head does the same. A dummy node in front of the list is often the cleanest solution: the real head is always dummy.next, and inserting or deleting the first element is no special case any more.

## ⚡ The NULL Check Religion

Always check before dereferencing a pointer!

```cpp
// 🔴 CRASH — if head is NULL
cout << head->data;

// ✅ Safe
if (head != NULL) cout << head->data;

// ✅ Also valid (NULL == 0 == false)
if (head) cout << head->data;
```

### The NULL Hierarchy of Checks:

1. Is head NULL? (empty list)
2. Is head->next NULL? (single node)
3. Is current->next NULL? (at last node)
4. Is current->next->next NULL? (second to last — needed for deletion at end)

## 🧪 Corner Cases Every CP Coder Must Know

### 🔸 Empty List (head == NULL)

- Traversal: do nothing
- Deletion: nothing to delete — return
- Search: return -1 or false
- Insert at end: new node becomes head

### 🔸 Single Node (head->next == NULL)

- Deletion: delete head; head = NULL;
- Reverse: nothing to do, return head
- Middle: head itself is the middle
- Merge two lists where one is single node

### 🔸 Two Nodes

- Tricky for: reverse, swap pairs, finding middle (fast/slow pointer — where does slow stop?)

### 🔸 Even vs Odd Length

- Middle element: (n/2 + 1)th node for odd, there are TWO middles for even — which one do you pick?
- Floyd's: slow pointer lands on first middle for even length

### 🔸 Cycle Edge Cases

- Entire list is a cycle (last node → head)
- Cycle of length 1 (node points to itself!)
- Cycle starts at head itself

## 🐢🐇 Floyd's Cycle Detection — The Intuition

Why does fast pointer moving 2x and slow pointer moving 1x guarantee they meet?

Think of a circular track. Fast runner laps the slow runner eventually. The relative speed of fast w.r.t. slow = 1 step per iteration. So they MUST meet.

```text
Distance between them reduces by 1 each step
→ In at most (cycle_length) steps, they meet
→ They never "skip over" each other because relative speed = 1
```

> 🔑 Why 2x and not 3x? With 3x, the relative speed is 2, and they CAN skip over each other in some cycle lengths → detection fails! 2x is the magic number.

### Finding Cycle Start — The Math:

```text
Let:
  F = distance from head to cycle start
  C = cycle length
  K = distance from cycle start to meeting point

When they meet:
  slow traveled: F + K
  fast traveled: F + K + n*C  (fast did extra n full loops)
  fast = 2 * slow
→ F + K + n*C = 2(F + K)
→ F = n*C - K

This means: distance from head to cycle start = distance from meeting point to cycle start!
→ Move one pointer to head, keep other at meeting point, move both 1 step at a time → they meet at CYCLE START ✅
```

### 🎤 Interview Q&A

**❓ Prove where the slow and fast pointers meet and how to find the start of the cycle.**

Let F be the number of nodes before the cycle, C the cycle length and K the distance from the cycle start to the meeting point. Slow has walked F + K, and fast has walked twice as far, with n extra rounds: 2(F + K) = F + K + nC. So F + K = nC, which means F = nC − K. If one pointer starts at the head and the other at the meeting point, both moving one step at a time, then after F steps the first is at the cycle start, and the second has walked nC − K from position K, so it is there too. They meet exactly at the start of the cycle.

## 🔄 Reversing a LinkedList — The Pointer Dance

```text
Original: 1 → 2 → 3 → 4 → NULL
```

**Three pointers needed:** prev, curr, next

```text
Step 0: prev=NULL, curr=1
Step 1: next=2, 1→NULL, prev=1, curr=2
Step 2: next=3, 2→1,   prev=2, curr=3
Step 3: next=4, 3→2,   prev=3, curr=4
Step 4: next=NULL, 4→3, prev=4, curr=NULL
→ head = prev = 4
Result: 4 → 3 → 2 → 1 → NULL ✅
```

> 🚨 Why do you need next saved before redirecting? Because once you do curr->next = prev, you've broken the forward chain — you can never find the original curr->next again without saving it first!

### 🎤 Interview Q&A

**❓ Reverse a list iteratively and recursively. Which one do you prefer?**

Iteratively I keep prev, curr and next: save next, point curr back to prev, then move both forward. At the end prev is the new head. It is O(N) time and O(1) space. Recursively I reverse the rest, then set head->next->next = head and head->next = NULL; forgetting the last step creates a cycle. The recursive version uses O(N) stack and may overflow on a list of 10^5 to 10^6 nodes, so I prefer the loop in real code.

## 🧠 Deep Intuition Questions

Q: Why can't you do binary search on a LinkedList even if it's sorted? Binary search requires jumping to the middle in O(1). To find the middle of a LL, you need O(n) traversal every time. So binary search becomes O(n log n) — worse than linear search O(n). ❌

Q: Why is insertion at beginning O(1) but at end O(n) (without tail pointer)? Beginning: you only touch head and the new node — constant work. End: you must walk the entire chain to find the last node (whose next == NULL). You can't jump there.

Q: What happens if you delete a node but don't set its pointer to NULL? You get a dangling pointer — a pointer to memory that has been freed. Dereferencing it is undefined behavior — could crash, could return garbage, could appear to work (worst case!). Always set to NULL after delete.

Q: Can a Linked List node store another Linked List? Yes! This is how Adjacency Lists for graphs work — an array of linked lists. Each array index stores a head pointer to a LL of neighbors.

Q: Why does std::list (C++ STL) use doubly linked list internally? Because std::list::iterator must support both ++ (forward) and -- (backward) operations. A singly LL can't go backward → doubly LL is mandatory.

Q: Is NULL and nullptr the same? NULL is a macro defined as 0 (integer). nullptr is a keyword in C++11, type-safe, specifically a null pointer constant. nullptr is preferred in modern C++ because it avoids ambiguous overloads between int and pointer parameters.

Q: What's a sentinel/dummy node and why use it? A dummy head node (with no real data) placed before the actual first node. It eliminates special-case handling for empty list and insertion/deletion at head.

```text
dummy → 1 → 2 → 3 → NULL
```

Now "insert at beginning" and "insert in middle" use the SAME code — you always insert AFTER some node, and dummy is always there. Hugely simplifies code! ✅

## 🔗 Self-Referential Structure — The Philosophy

A Node contains a pointer to another Node of the same type. This is called a self-referential structure. But wait — at the time the compiler is reading the struct definition, the struct isn't fully defined yet. How does this work?

```cpp
struct Node {
    int data;
    Node* next;   // pointer to incomplete type — ALLOWED ✅
};
```

A pointer has a fixed size (8 bytes on 64-bit) regardless of what it points to. The compiler doesn't need to know the full size of Node to create a pointer to it — it just needs to know the pointer size. This is why Node\* next works inside the definition of Node.

But Node next (without pointer) would be ❌ — infinite size! A node containing a node containing a node... the compiler can never determine the struct's size.

## 📐 Memory Allocation Theory

### Stack vs Heap for Nodes:

```cpp
// Stack allocated — BAD for LL
Node n;             // dies when scope ends! Dangling pointer risk ☠

// Heap allocated — CORRECT for LL
Node* n = new Node();    // lives until you delete it ✅
```

Nodes MUST be heap-allocated because:

1. They must outlive the function that created them
2. Number of nodes is not known at compile time
3. Stack size is limited (few MBs); heap is large (GBs)

### Memory Leak in LL:

```cpp
head = head->next;   // ❌ OLD head node still in heap, no pointer to it → LEAK

Node* temp = head;   // ✅ Save old head
head = head->next;   // Move head
delete temp;         // Free old head
```

## 🌐 Real World Uses of Linked Lists

| Application | Type of LL | Why |
|---|---|---|
| Browser back/forward | Doubly LL | Navigate both directions |
| Undo/Redo in editors | Doubly LL | Both directions |
| Music playlist (loop) | Circular LL | Wraps around |
| OS Process scheduling | Circular LL | Round-robin |
| Memory allocator (free list) | Singly LL | Track free blocks |
| Hash table chaining | Singly LL | Each bucket is a LL |
| Polynomial arithmetic | Singly LL | Each node = one term |
| LRU Cache | Doubly LL + HashMap | O(1) move to front/back |
| std::list in C++ STL | Doubly LL | Bidirectional iterator |
| Fibonacci heap | Complex LL | Advanced priority queue |

## ⚙️ Time Complexity — Full Reference

| Operation | Singly LL | Doubly LL | LL With Tail Ptr |
|---|---|---|---|
| Access by index | O(n) | O(n) | O(n) |
| Search | O(n) | O(n) | O(n) |
| Insert at head | O(1) | O(1) | O(1) |
| Insert at tail | O(n) | O(n) | O(1) |
| Insert at middle | O(n) | O(n) | O(n) |
| Delete at head | O(1) | O(1) | O(1) |
| Delete at tail | O(n) | O(1) | O(n)/O(1)\* |
| Delete given node\* | O(n) | O(1) | — |
| Reverse | O(n) | O(n) | O(n) |

\*Delete given node in singly LL needs O(n) to find prev. In doubly LL, prev pointer is right there → O(1).

## 🏆 The Golden Rules of LinkedList Theory

1. 🔴 Never lose head — it's your only entry point
2. 🟡 Always save next before redirecting pointers
3. 🟢 Always NULL-check before dereferencing
4. 🔵 Heap-allocate all nodes — never use stack-allocated nodes in a list
5. 🟣 Free memory when deleting — delete the node, then set pointer to NULL
6. ⚫ Draw the pointer diagram — for any complex operation, draw it first, code second

🎓 Final Thought: A Linked List is not just a data structure — it's your first encounter with dynamic memory, pointer manipulation, self-referential types, and manual memory management. Master the theory here and everything in DSA (trees, graphs, heaps) becomes intuitive, because they're all just "linked lists with more pointers." 🚀

## ⚡ Cheat Sheet

| Operation | Singly | Doubly | Array |
|---|---|---|---|
| Access k-th element | O(k) | O(k) | O(1) |
| Insert at head | O(1) | O(1) | O(N) |
| Insert at tail | O(1) with tail | O(1) | O(1) amortised |
| Delete a given node | O(N), needs predecessor | O(1) | O(N) |
| Extra memory per element | 1 pointer | 2 pointers | none |

> 🔑 Check `head` and `head->next`, save `next` before changing a link, use a dummy node, and delete what you remove.
