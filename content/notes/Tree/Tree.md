# 📘 Trees — Complete Theory (13 Patterns)

> 🎯 After these notes you can traverse, build and query trees, apply tree DP and rerooting, and explain LCA, Euler tour, HLD, centroid decomposition, small-to-large and virtual trees.

> ⚠️ Corrected in this edition: These examples were recalculated: House Robber (answer 7), serialization, diameter, binary lifting (13 = 8 + 4 + 1), the HLD path, centroid pair counting (5), pairs at distance 2 (6) and the virtual tree LCA(5, 9) = 5.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["1-3. Traversal, building, BST"] --> B["4, 6. Tree DP, diameter"]
  B --> C["7. Rerooting"]
  A --> D["5. LCA"]
  A --> E["8. Euler tour"]
  E --> F["9, 13. HLD, trees on trees"]
  D --> G["12. Virtual tree"]
  B --> H["10-11. Centroid, small-to-large"]
```

## 🌳 Pattern 1: Tree Representations & Traversals

### 1. INTUITION

A tree is a connected, acyclic graph with N nodes and N-1 edges. The key insight:

- Binary Tree → each node has at most 2 children (left, right)
- N-ary Tree → each node has arbitrary children
- Rooted Tree → one node designated as root, parent-child relationships are defined
- Unrooted Tree → just edges, no concept of parent/child until you root it

**Traversal intuition:**

- Preorder (Root→Left→Right): Good for copying/serializing a tree — you see parent before children
- Inorder (Left→Root→Right): Only meaningful for BST — gives sorted order
- Postorder (Left→Right→Root): Good for deletion/computing subtree answers — you see children before parent
- Level-order (BFS): Good for level-by-level processing, shortest path in unweighted tree

### 2. EXAMPLE

```text
Binary Tree:
        1
       / \
      2   3
     / \   \
    4   5   6

Preorder  (R→L→R): 1 2 4 5 3 6
Inorder   (L→R→R): 4 2 5 1 3 6
Postorder (L→R→R): 4 5 2 6 3 1
Level-order:        1 | 2 3 | 4 5 6

N-ary / General Rooted Tree (stored as adjacency list):
        0
      / | \
     1  2  3
    / \    |
   4   5   6

Edges: 0-1, 0-2, 0-3, 1-4, 1-5, 3-6
Adjacency list (0-indexed):
0 → [1, 2, 3]
1 → [0, 4, 5]   ← 0 is parent, skip during DFS
2 → [0]
3 → [0, 6]
4 → [1]
5 → [1]
6 → [3]
```

### 3. ALGORITHM

#### Binary Tree Node Structure

```text
struct node {
    int val;
    node* left;
    node* right;
}
```

#### DFS Traversals (Recursive)

```text
preorder(node):
    if node == null: return
    visit(node)          ← process HERE for preorder
    preorder(node->left)
    preorder(node->right)

inorder(node):
    if node == null: return
    inorder(node->left)
    visit(node)          ← process HERE for inorder
    inorder(node->right)

postorder(node):
    if node == null: return
    postorder(node->left)
    postorder(node->right)
    visit(node)          ← process HERE for postorder
```

#### DFS Traversals (Iterative — Critical for deep trees)

```text
Preorder iterative:
    push root to stack
    while stack not empty:
        node = stack.top(), pop
        visit(node)
        push node->right first (so left is processed first)
        push node->left

Inorder iterative:
    curr = root
    while curr != null OR stack not empty:
        while curr != null:
            push curr
            curr = curr->left
        curr = stack.top(), pop
        visit(curr)
        curr = curr->right

Postorder iterative (two-stack trick):
    push root to stack1
    while stack1 not empty:
        node = stack1.top(), pop
        push to stack2
        push node->left, node->right to stack1
    print stack2 in reverse
```

#### BFS Level Order

```text
push root to queue
while queue not empty:
    level_size = queue.size()
    for i in 0..level_size:
        node = queue.front(), pop
        visit(node)
        push node->left, node->right if not null
```

#### General Rooted Tree DFS (Adjacency List, 0-indexed)

```text
dfs(node, parent):
    visit(node)
    for each neighbor in adj[node]:
        if neighbor != parent:
            dfs(neighbor, node)
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Empty tree (root == nullptr) | Return immediately |
| Single node | No children to recurse on |
| Skewed tree (like linked list) | Iterative preferred — recursion can stack overflow at depth \~10^5 |
| All same values | Logic must not rely on distinct values |
| Star graph (root with N-1 leaves) | BFS processes all leaves in one level |

### 5. CODE

```cpp file="Tree/Theory/01_Tree_Representations_Traversals.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/01_Tree_Representations_Traversals.cpp`

### 6. OPTIMIZE

#### When recursion is dangerous

If `N = 10^5` and tree is a chain (skewed), recursion depth = 10^5 → **segfault**. Always use iterative DFS for competitive programming on general trees.

#### Morris Traversal (O(1) space inorder)

```text
Concept: Temporarily thread the tree — make the rightmost node
of left subtree point to current node. Undo after visiting. Use when: Space is extremely constrained (embedded systems, interview flex)
Complexity: O(N) time, O(1) space
```

### 7. WHEN TO USE WHICH TRAVERSAL

| Traversal | Use when |
|---|---|
| Preorder | Serialize tree, copy tree, print directory structure |
| Inorder | BST → sorted output, validate BST |
| Postorder | Delete tree, compute subtree values (height, size, DP) |
| Level- order | Find minimum depth, level-wise processing, right side view |
| General DFS | Subtree sizes, parent arrays, depth arrays — foundation for HLD/LCA |

### 8. CLASSIC PROBLEMS THIS PATTERN COVERS

Easy → Medium:

1. LC 144/94/145 — Binary Tree Pre/In/Postorder Traversal (both recursive + iterative)
2. LC 102 — Binary Tree Level Order Traversal

**FAANG-level:**

- LC 987 — Vertical Order Traversal of a Binary Tree (BFS + coordinate sorting)

Codeforces (1400–1600):

- CF 1017E — The Supersonic Missile (tree DFS + subtree sizes)
- Any CF problem requiring subtree size computation is rooted here

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Forgetting if (root == nullptr) return | Always write base case first |
| In iterative inorder, not handling the right subtree after pop | curr = curr->right after pop |
| Pushing left before right in iterative preorder | Push right first, then left (stack is LIFO) |
| Using recursion on N=10^5 chain tree | Use iterative DFS or increase stack size |
| Forgetting to skip parent in general tree DFS | Always pass par and check if (neighbor != par) |
| Using queue.size() inside loop for level-order | Freeze level\_size = q.size() before the for loop |


Yes

### 🎤 Interview Q&A

**❓ Which traversal do you use for which task?**

Preorder visits the node before its children, so it is used to copy or serialise a tree and to pass information down. Inorder gives sorted order in a BST, so it is used for validation and the K-th smallest. Postorder has both children finished, so it is used for height, deletion and all bottom-up DP. Level order with a queue is used for depth questions, the right view and the shortest distance to a leaf. All are O(N) time; memory is O(height) for DFS and O(width) for BFS.

**❓ How does Morris traversal need only O(1) space?**

It uses empty right pointers as temporary threads. For a node with a left child, find the rightmost node of the left subtree and link it back to the current node, then go left. When we come back through this link, the left part is finished: remove the link, visit the node and go right. Each edge is walked at most a constant number of times, so it is O(N). The tree is changed during the traversal, so it is not safe with concurrent readers or an early exit.

## 🌳 Pattern 2: Tree Construction

### 1. INTUITION

Tree construction problems ask you to rebuild a binary tree from traversal sequences or build an optimal BST from sorted data.

The core insight for traversal-based reconstruction:

- Preorder → first element is always the root
- Postorder → last element is always the root
- Inorder → once you know the root, everything left of root in inorder = left subtree, everything right = right subtree

**So the pattern is always:**

```text
1. Find root (from preorder/postorder)
2. Find root's position in inorder → splits into left/right subtree
3. Recurse on left and right halves
```

Serialize/Deserialize is different — you encode the tree structure itself (including nulls) into a string, then decode it back. Preorder with null markers is the cleanest approach.

### 2. EXAMPLE

```text
Given:
  Preorder: [3, 9, 20, 15, 7]
  Inorder:  [9, 3, 15, 20, 7]

Step 1: root = preorder[0] = 3
Step 2: Find 3 in inorder → index 1
        Left  inorder: [9]        → 1 node in left subtree
        Right inorder: [15, 20, 7] → 3 nodes in right subtree
Step 3: Left  preorder slice: [9]
        Right preorder slice: [20, 15, 7]
Step 4: Recurse

Result:
        3
       / \
      9  20
        /  \
       15   7

─────────────────────────────────────────────
Inorder + Postorder Example:
  Inorder:   [9, 3, 15, 20, 7]
  Postorder: [9, 15, 7, 20, 3]

Step 1: root = postorder[last] = 3
Step 2: Find 3 in inorder → index 1
        Left  inorder: [9]
        Right inorder: [15, 20, 7]
Step 3: Left  postorder slice: [9]
        Right postorder slice: [15, 7, 20]
Step 4: Recurse → same tree as above

─────────────────────────────────────────────
Serialize / Deserialize:
  Tree:        1
              / \
             2   3
              \
               4

  Serialized (preorder + nulls):
  "1,2,#,4,#,#,3,#,#"

  How this string is produced:
  visit 1 → "1,"
  visit 2 → "2,"
  visit 2->left (null) → "#,"
  visit 4 → "4,"
  visit 4->left (null) → "#,"
  visit 4->right (null) → "#,"
  visit 3 → "3,"
  visit 3->left (null) → "#,"
  visit 3->right (null) → "#,"

  Final: "1,2,#,4,#,#,3,#,#"
```

### 3. ALGORITHM

#### Build from Inorder + Preorder

```text
preorder index starts at 0
build(in_left, in_right):
    if in_left > in_right: return null
    root_val = preorder[preorder_idx++]
    root = new Node(root_val)
    mid = inorder_map[root_val]      ← O(1) lookup with hashmap
    root->left  = build(in_left, mid - 1)
    root->right = build(mid + 1, in_right)
    return root
```

#### Build from Inorder + Postorder

```text
postorder index starts at n-1 (traverse right to left) build(in_left, in_right):
    if in_left > in_right: return null
    root_val = postorder[postorder_idx--]
    root = new Node(root_val)
    mid = inorder_map[root_val]
    root->right = build(mid + 1, in_right)   ← RIGHT first (postorder reversed)
    root->left  = build(in_left, mid - 1)
    return root
```

#### Build BST from Sorted Array

```text
build(left, right):
    if left > right: return null
    mid = (left + right) / 2
    root = new Node(arr[mid])
    root->left  = build(left, mid - 1)
    root->right = build(mid + 1, right)
    return root
```

#### Serialize (Preorder with null markers)

```text
serialize(node, result):
    if node == null:
        result += "#,"
        return
    result += to_string(node->val) + ","
    serialize(node->left, result)
    serialize(node->right, result)
```

#### Deserialize

```text
deserialize(tokens, idx):
    if tokens[idx] == "#":
        idx++
        return null
    node = new Node(tokens[idx++])
    node->left  = deserialize(tokens, idx)
    node->right = deserialize(tokens, idx)
    return node
```

### 4. EDGE CASES

| Case | What happens |
|---|---|
| Empty input arrays | Return nullptr immediately |
| Single node | Base case: one element in preorder/inorder, build leaf |
| Left-skewed tree | Postorder idx decrements correctly if right is built first |
| Duplicate values | Standard construction assumes unique values — hashmap breaks otherwise |
| Serialize null tree | Output is just "#," |

### 5. CODE

```cpp file="Tree/Theory/02_Tree_Construction.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/02_Tree_Construction.cpp`

### 6. OPTIMIZE

**Why hashmap is critical:** Without unordered\_map for inorder lookup, finding mid is O(N) linear scan → total O(N²). With hashmap, every lookup is O(1) → total O(N). Always build the hashmap first.

Iterative Serialize (avoids stack overflow on skewed trees):

```cpp
// Use explicit stack instead of recursion
// Same preorder logic, push right then left
```

### 7. KEY INSIGHT — Why Right Before Left in Postorder Build

```text
Postorder array: [9, 15, 7, 20, 3]
                                 ^── root is at the END

When we process right-to-left, we pop:
  3  → root
  20 → root of RIGHT subtree  ← must build right FIRST
  7  → right of 20
  15 → left of 20
  9  → root of LEFT subtree

If you build left before right here, you consume
the wrong postorder indices. Always RIGHT first.
```

### 8. VARIANTS

1. LC 1008 — Construct BST from Preorder Traversal
   - Twist: only preorder given (no inorder), but BST property lets you split
   - Use min/max bounds to decide left vs right
2. LC 889 — Construct Binary Tree from Preorder and Postorder
   - Twist: answer not unique (no inorder), but one valid tree always constructible
   - preorder[1] = root of left subtree → find it in postorder to get left size

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Building left before right in postorder reconstruction | Always build right subtree first when using postorder |
| Not using hashmap for inorder lookup | Always precompute unordered\_map<val, index> |
| Off-by-one in slice boundaries | Dry run with 3-node tree to verify mid-1 and mid+1 |
| Serializing without null markers | Nulls are mandatory — without them deserialize is ambiguous |
| Using int mid = (left+right)/2 on large indices | Use left + (right-left)/2 to prevent overflow |
| Forgetting to initialize postorder\_idx = n-1 | Easy bug, hard to find — always initialize explicitly |


Yes

### 🎤 Interview Q&A

**❓ Why can't a tree be rebuilt from preorder and postorder alone?**

Preorder gives the root and postorder too, but if a node has only one child, both orders are the same whether it is a left or a right child. So the tree is not unique. Inorder is needed to separate left and right. With preorder and inorder, the first preorder value is the root, and its position in inorder gives the size of the left subtree. A hash map from value to position makes the whole construction O(N). Values must be distinct. Alternatively, preorder with null markers is unique by itself.

## 🌳 Pattern 3: Binary Search Tree (BST) Patterns

### 1. INTUITION

A BST is a binary tree with one powerful invariant:

```text
For every node:
  ALL nodes in left subtree  < node->val
  ALL nodes in right subtree > node->val
```

This invariant lets you eliminate half the tree at every step — giving O(H) operations where H = height. For a balanced BST, H = log N. For a skewed BST (worst case), H = N.

The single most important BST insight:

Inorder traversal of a BST always gives a strictly increasing sorted sequence. This is both how you validate a BST and how you solve most BST problems.

**Five core BST operations:**

1. Search — go left if target < node, right if target > node
2. Insert — search for position, attach new leaf
3. Delete — three cases: leaf, one child, two children
4. Validate — inorder must be strictly increasing (use min/max bounds)
5. Kth smallest/largest — inorder traversal, count nodes

### 2. EXAMPLE

```text
BST:
        5
       / \
      3   7
     / \ / \
    2  4 6   8

Inorder: 2 3 4 5 6 7 8  ← strictly increasing ✓

Search(6):
  6 > 5 → go right  → node 7
  6 < 7 → go left   → node 6 ✓ found

Insert(9):
  9 > 5 → go right  → node 7
  9 > 7 → go right  → node 8
  9 > 8 → go right  → null → attach 9 as right child of 8

Delete(3):  ← has two children (2 and 4)
  Find inorder successor = 4 (smallest in right subtree of 3)
  Replace 3's value with 4
  Delete 4 from right subtree (4 is a leaf → simple delete)

Result:
        5
       / \
      4   7
     /   / \
    2   6   8
             \
              9

Validate BST — use min/max bounds:
  node 5: valid range (-∞, +∞)     5 ∈ (-∞,+∞) ✓
  node 3: valid range (-∞, 5)      3 ∈ (-∞,5)  ✓
  node 7: valid range (5, +∞)      7 ∈ (5,+∞)  ✓
  node 2: valid range (-∞, 3)      2 ∈ (-∞,3)  ✓
  node 4: valid range (3, 5)       4 ∈ (3,5)   ✓
  node 6: valid range (5, 7)       6 ∈ (5,7)   ✓
  node 8: valid range (7, +∞)      8 ∈ (7,+∞)  ✓

Kth Smallest (k=3):
  Inorder: 2 3 4 5 6 7 8
                ^── 3rd element = 4

LCA in BST (u=2, v=4):
  At node 5: both 2,4 < 5 → go left
  At node 3: 2 < 3 and 4 > 3 → split here → LCA = 3 ✓
```

### 3. ALGORITHM

#### Search

```text
search(node, target):
    if node == null: return null     ← not found
    if target == node->val: return node
    if target < node->val: return search(node->left, target)
    else:                  return search(node->right, target)
```

#### Insert

```text
insert(node, val):
    if node == null: return new Node(val)
    if val < node->val: node->left  = insert(node->left, val)
    else:               node->right = insert(node->right, val)
    return node
```

#### Delete

```text
delete(node, val):
    if node == null: return null
    if val < node->val:
        node->left  = delete(node->left, val)
    elif val > node->val:
        node->right = delete(node->right, val)
    else:                              ← found node to delete
        case 1: no left child  → return node->right
        case 2: no right child → return node->left
        case 3: two children:
            successor = leftmost node of node->right
            node->val = successor->val
            node->right = delete(node->right, successor->val)
    return node
```

#### Validate BST

```text
validate(node, min_val, max_val):
    if node == null: return true
    if node->val <= min_val: return false   ← must be STRICTLY greater
    if node->val >= max_val: return false   ← must be STRICTLY less
    return validate(node->left,  min_val, node->val) &&
           validate(node->right, node->val, max_val)

Call: validate(root, LLONG_MIN, LLONG_MAX)
```

#### Kth Smallest

```text
inorder traversal, decrement k at each visit
when k == 0, record answer
```

#### LCA in BST

```text
lca(node, u, v):
    if u < node->val and v < node->val:
        return lca(node->left, u, v)   ← both in left subtree
    if u > node->val and v > node->val:
        return lca(node->right, u, v)  ← both in right subtree
    return node                         ← split point = LCA
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Empty BST | Return null/false immediately |
| Single node | No children — search finds it, delete returns null |
| Skewed BST | All operations degrade to O(N) |
| Values equal to INT\_MIN / INT\_MAX | Use long long bounds in validate, not int |
| Duplicate values | Standard BST has no duplicates — clarify in interview |
| Delete root | Handled by returning successor/child correctly |
| k > number of nodes | Guard with counter check |

### 5. CODE

```cpp file="Tree/Theory/03_Binary_Search_Tree_BST_Patterns.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/03_Binary_Search_Tree_BST_Patterns.cpp`

### 6. OPTIMIZE

**Why `long long` bounds in validate — not `int`:**

```text
If BST contains INT_MIN or INT_MAX as node values, using int bounds causes overflow in comparison.
LLONG_MIN and LLONG_MAX safely contain all int values.
```

**LCA in BST vs Generic Binary Tree:**

```text
BST LCA:     O(H) — use BST property to navigate directly
Generic LCA: O(N) — must search entire tree (Pattern 5)

Always check: is it a BST? If yes, never use generic LCA.
```

**Augmented BST for O(log N) Kth Smallest:**

```text
Store subtree_size at each node.
kth_smallest(node, k):
    left_size = node->left ? node->left->subtree_size : 0
    if k == left_size + 1: return node->val
    if k <= left_size:     return kth_smallest(node->left, k)
    else: return kth_smallest(node->right, k - left_size - 1)

Time: O(log N) per query after O(N) preprocessing
Used in: LC 230 follow-up, order statistics trees
```

### 7. CRITICAL DISTINCTION

```text
Common Interview Trap:

  Tree:           Tree:
      5               5
     / \             / \
    1   4           1   7
       / \               \
      3   6               6

Left tree:  NOT a BST — 4's subtree has 6 > 5 (root)
            The check must propagate MAX from above, not just parent

Right tree: IS a BST — every node satisfies global min/max range

Fix: always pass DOWN the valid range (min_val, max_val)
     DO NOT just check node->val > node->left->val
```

### 8. VARIANTS

1. LC 99 — Recover BST (two nodes swapped by mistake)
   - Inorder traversal finds exactly two inversions
   - Swap them back — O(N) time, O(1) space with Morris traversal
2. LC 653 — Two Sum IV (Input is BST)
   - Collect inorder into sorted array, then two-pointer
   - Or: BST iterator + reverse BST iterator simultaneously

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Checking only node > left child and node < right child | Must pass global min/max bounds down recursively |
| Using int bounds in validate | Use long long — INT\_MIN/MAX are valid node values |
| Building left before right in postorder | N/A for BST — but in delete, always find inorder successor not predecessor (cleaner) |
| Forgetting to return root in insert/delete | Every recursive call must return the node to maintain parent linkage |
| Using generic LCA on BST | BST LCA is O(H), generic is O(N) — always use BST property |
| Inorder previous check using int prev = INT\_MIN | Use long long prev = LLONG\_MIN |


yes

### 🎤 Interview Q&A

**❓ How do you validate a BST, and what is the classic wrong solution?**

The wrong solution compares each node only with its two children. In the tree 5, right child 8, whose left child is 3, all local checks pass, but 3 lies in the right subtree of 5. The right way passes an allowed range (low, high) down, or checks that the inorder sequence is strictly increasing. Use long long or null pointers for the limits, because node values may be INT_MIN or INT_MAX. It is O(N) time and O(H) space.

**❓ Explain deletion in a BST.**

There are three cases. A leaf is removed. A node with one child is replaced by that child. For a node with two children, copy the value of its inorder successor, the smallest node in the right subtree, and delete the successor there; it has no left child, so this is one of the easy cases. The cost is O(H), which is O(log N) if balanced and O(N) for a chain. This is why self-balancing trees such as AVL and red-black trees exist.

## 🌳 Pattern 4: Tree DP (Bottom-Up DP on Trees)

### 1. INTUITION

Tree DP is the pattern where you compute an answer for each subtree and combine results at the parent.

**The core insight:**

A tree is a naturally recursive structure. Every node is the root of its own subtree. If you know the answers for all children subtrees, you can compute the answer for the current subtree in O(1) or O(children count).

**Two flavors:**

```text
Flavor 1 — Single return value:
  Each DFS call returns ONE value (height, subtree sum, etc.)
  Parent combines children's return values

Flavor 2 — Multiple return values:
  Each DFS call returns a STRUCT or pair/tuple
  e.g., return {max_path_through_node, max_path_in_subtree}
  Critical when the global answer ≠ the value you return upward
```

**The global variable pattern:**

```text
When the answer at a node uses BOTH left and right subtrees
but you can only RETURN one value upward (e.g., diameter), store the global answer in a variable updated inside DFS. Return only what the parent needs.
```

Three classic problems that define this pattern:

1. Diameter — longest path between any two nodes
2. Maximum Path Sum — path with maximum sum (values can be negative)
3. House Robber on Tree — can't rob two adjacent nodes

### 2. EXAMPLE

```text
Tree for Diameter:
        1
       / \
      2   3
     / \
    4   5

Height of subtree rooted at 4 = 0 (leaf)
Height of subtree rooted at 5 = 0 (leaf)
Height of subtree rooted at 2 = 1 + max(0, 0) = 1
Height of subtree rooted at 3 = 0 (leaf)
Height of subtree rooted at 1 = 1 + max(1, 0) = 2

Diameter at node 2:
  left_height  = height(node 4) + 1 = 1
  right_height = height(node 5) + 1 = 1
  diameter through node 2 = 1 + 1 = 2   ← path 4→2→5, 2 edges

  At node 1:
  left_height  = 2 (through node 2)
  right_height = 1 (through node 3)
  diameter through node 1 = 2 + 1 = 3

  Global diameter = max(2, 3) = 3
  Path: 4 → 2 → 1 → 3  (3 edges)

─────────────────────────────────────────────
Tree for Max Path Sum:
       -10
       /  \
      9   20
         /  \
        15   7

At node 15: max path down = 15
At node  7: max path down = 7
At node 20: max path down = 20 + max(15, 7) = 35
            path through 20 = 15 + 20 + 7 = 42  ← update global

At node  9: max path down = 9
At node -10:
  left  = 9
  right = 35
  path through -10 = 9 + (-10) + 35 = 34
  max path down = -10 + max(9, 35) = 25

Global max = max(42, 34, 35, 25, 15, 9, 7, 20) = 42
Path: 15 → 20 → 7

─────────────────────────────────────────────
House Robber on Tree:
        3
       / \
      2   3
       \   \
        3   1

At node 3 (right leaf of node 2):
  rob    = 3
  no_rob = 0

At node 2:
  rob    = 2 + no_rob(right child) = 2 + 0 = 2
  no_rob = max(rob, no_rob) of right child = max(3,0) = 3

At node 1 (right leaf of node 3):
  rob = 1, no_rob = 0

At node 3 (right child of root):
  rob    = 3 + no_rob(right child) = 3 + 0 = 3
  no_rob = max(1,0) = 1

At root 3:
  rob    = 3 + no_rob(left) + no_rob(right)
         = 3 + 3 + 1 = 7
  no_rob = max(2,3) + max(3,1) = 3 + 3 = 6

Answer = max(rob, no_rob) at root = max(7, 6) = 7
Nodes robbed: root (3), leaf 3 under node 2, leaf 1 under the right node 3 → 3 + 3 + 1 = 7 ✓
```

### 3. ALGORITHM

#### Template: Tree DP with global answer

```text
global_answer = initial_value

dfs(node):
    if node == null: return base_value

    left  = dfs(node->left)
    right = dfs(node->right)

    // Update global answer using BOTH sides
    global_answer = max/min/update(global_answer, combine(left, right, node))

    // Return only what PARENT needs (single direction)
    return value_parent_needs(left, right, node)
```

#### Diameter

```text
dfs(node) → returns height of subtree:
    if null: return -1   (or 0 depending on definition)
    left  = dfs(left)
    right = dfs(right)
    diameter = max(diameter, left + right + 2)  ← edges
    return 1 + max(left, right)
```

#### Maximum Path Sum

```text
dfs(node) → returns max path sum starting at node going DOWN:
    if null: return 0
    left  = max(0, dfs(left))   ← ignore negative paths
    right = max(0, dfs(right))
    global_max = max(global_max, node->val + left + right)
    return node->val + max(left, right)
```

#### House Robber on Tree

```text
dfs(node) → returns {rob, no_rob}:
    if null: return {0, 0}
    [left_rob,  left_no]  = dfs(left)
    [right_rob, right_no] = dfs(right)

    rob    = node->val + left_no + right_no
    no_rob = max(left_rob, left_no) + max(right_rob, right_no)

    return {rob, no_rob}

Answer = max(rob, no_rob) at root
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Empty tree | Return 0 or appropriate identity value |
| Single node | Diameter = 0, MaxPathSum = node->val, Robber = node->val |
| All negative values | MaxPathSum: never take 0 as floor — answer can be single most negative node? No — must include at least 1 node |
| Skewed tree | DFS depth = N, use iterative if N = 10^5 |
| Two-node tree | Diameter = 1 edge |
| Adjacent nodes in robber | Enforced by taking no\_rob of children when robbing current |

### 5. CODE

```cpp file="Tree/Theory/04_Tree_DP_Bottom_Up_DP_on_Trees.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/04_Tree_DP_Bottom_Up_DP_on_Trees.cpp`

### 6. KEY INSIGHT — Return vs Global Variable

```text
Rule of thumb:

  Use RETURN VALUE when:
    Answer flows cleanly upward (height, subtree sum, subtree size)
    Parent only needs ONE aggregated value from child

  Use GLOBAL VARIABLE when:
    Answer uses BOTH left and right subtrees at a node
    BUT parent only needs ONE direction (e.g., diameter, max path sum)
    The "best path through node" cannot be returned upward
    because parent can only extend in ONE direction

Diameter example:
  Global answer = max path = left_height + right_height + 2
  Return value  = single direction height = 1 + max(left, right)
  These are DIFFERENT — you need both simultaneously
```

### 7. OPTIMIZE

**Avoid recomputing height separately for diameter:**
The naive approach computes `height()` for every node separately → O(N²) on a balanced tree. The DP approach computes height AND diameter in a **single DFS pass** → O(N).

**Iterative Tree DP (when recursion depth is dangerous):**

```text
For N = 10^5 chain tree, recursion overflows.
Use: explicit stack + post-order processing
  1. Push all nodes onto stack in preorder (parent before children)
  2. Process in REVERSE order (children before parents)
  3. This simulates postorder without recursion
```

### 8. VARIANTS

1. LC 1245 — Tree Diameter (general graph/tree, not binary)
   - Same DP idea but on adjacency list
   - Return max depth from each node
2. LC 1339 — Maximum Product of Splitted Binary Tree
   - Compute total sum first
   - For each subtree: product = subtree\_sum × (total - subtree\_sum)
   - Twist: needs subtree sum DP + global max product

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Using return max(left, right) + 1 for diameter | Diameter needs left + right + 2 as global, return only max + 1 upward |
| Not clamping negative gains to 0 in MaxPathSum | left\_gain = max(0, dfs(left)) — always discard negative branches |
| Initializing global\_max = 0 in MaxPathSum | Use INT\_MIN — all values can be negative, answer is at least one node |
| Returning {rob, skip} but forgetting to take max at root | Final answer = max(rob\_root, skip\_root) not just rob\_root |
| Recomputing height inside diameter → O(N²) | Compute height and update diameter in the same DFS call |
| Forgetting if node == nullptr return -1 vs return 0 | Use -1 for edge-count diameter, 0 for node-count depth — be consistent |

## 🌳 Pattern 5: Lowest Common Ancestor (LCA)

### 1. INTUITION

The Lowest Common Ancestor of two nodes u and v in a rooted tree is the deepest node that has both u and v as descendants (a node is a descendant of itself).

Three algorithms — choose based on constraints:

```text
Query count Q = 1 or very few   → Naive DFS         O(N) per query
Query count Q = many, no update → Binary Lifting     O(N log N) preprocess
                                                      O(log N) per query
Query count Q = many, offline   → Tarjan's LCA       O(N + Q) total
                                  (all queries known upfront)
```

**Core insight for Binary Lifting:**

If you can jump to the 2^k-th ancestor of any node in O(1), you can find LCA in O(log N) by:

1. Bringing both nodes to the same depth
2. Jumping both upward together until they meet

**Why LCA is foundational:**

- Distance between nodes u and v = depth[u] + depth[v] - 2 \* depth[LCA(u,v)]
- Path from u to v = path(u → LCA) + path(LCA → v)
- Used inside HLD, Centroid Decomp, Virtual Tree (Patterns 9, 10, 12)

### 2. EXAMPLE

```text
Tree (0-indexed, rooted at 0):
           0
          / \
         1   2
        / \   \
       3   4   5
          / \
         6   7

depth[0]=0, depth[1]=1, depth[2]=1
depth[3]=2, depth[4]=2, depth[5]=2
depth[6]=3, depth[7]=3

─────────────────────────────────────────
NAIVE LCA(6, 5):
  Path from 6 to root: 6 → 4 → 1 → 0
  Path from 5 to root: 5 → 2 → 0
  First common node = 0
  LCA(6, 5) = 0

─────────────────────────────────────────
BINARY LIFTING — Ancestor Table:
  up[node][k] = 2^k-th ancestor of node

  up[node][0] = direct parent:
    up[0][0] = -1 (root has no parent)
    up[1][0] = 0,  up[2][0] = 0
    up[3][0] = 1,  up[4][0] = 1,  up[5][0] = 2
    up[6][0] = 4,  up[7][0] = 4

  up[node][1] = 2nd ancestor = parent of parent:
    up[6][1] = up[up[6][0]][0] = up[4][0] = 1
    up[7][1] = up[up[7][0]][0] = up[4][0] = 1
    up[1][1] = up[up[1][0]][0] = up[0][0] = -1
    up[5][1] = up[up[5][0]][0] = up[2][0] = 0

  up[node][2] = 4th ancestor:
    up[6][2] = up[up[6][1]][1] = up[1][1] = -1

─────────────────────────────────────────
LCA(6, 3) using Binary Lifting:
  depth[6] = 3,  depth[3] = 2
  Step 1: bring 6 up to depth 2
    diff = 3 - 2 = 1 = binary 01
    jump 2^0 = 1 step: 6 → up[6][0] = 4
    now both at depth 2: node_u=4, node_v=3

  Step 2: both at same depth, not equal
    Try k=1: up[4][1] = up[up[4][0]][0] = up[1][0] = 0
             up[3][1] = up[up[3][0]][0] = up[1][0] = 0
             same → don't jump (we want LAST point before merge)
    Try k=0: up[4][0] = 1
             up[3][0] = 1
             same → don't jump
    Both pointers are now 4 and 3
    LCA = parent of current = up[4][0] = 1

  LCA(6, 3) = 1 ✓

─────────────────────────────────────────
Distance(6, 7):
  LCA(6, 7) = 4
  dist = depth[6] + depth[7] - 2 * depth[4]
       = 3 + 3 - 2*2 = 2 ✓
  Path: 6 → 4 → 7
```

### 3. ALGORITHM

#### Naive LCA — O(N) per query

```text
Find root-to-u path and root-to-v path
First common node from the bottom = LCA

OR:
  While depth[u] > depth[v]: u = parent[u]
  While depth[v] > depth[u]: v = parent[v]
  While u != v: u = parent[u], v = parent[v]
  Return u
```

#### Binary Lifting — Preprocess

```text
1. Root tree at node 0, run DFS to compute:
   depth[node], parent[node] (= up[node][0])

2. Fill sparse table:
   for k = 1 to LOG:
     for each node v:
       up[v][k] = up[up[v][k-1]][k-1]
       (2^k-th ancestor = 2^(k-1)-th ancestor of 2^(k-1)-th ancestor)
```

#### Binary Lifting — Query LCA(u, v)

```text
1. Ensure depth[u] >= depth[v] (swap if needed)
2. Lift u up by (depth[u] - depth[v]) using binary representation:
   for k = LOG-1 downto 0:
     if depth[u] - depth[v] >= 2^k:
       u = up[u][k]

3. If u == v: return u (one is ancestor of other)

4. Lift both simultaneously until just below LCA:
   for k = LOG-1 downto 0:
     if up[u][k] != up[v][k]:
       u = up[u][k]
       v = up[v][k]

5. Return up[u][0] (parent of current position = LCA)
```

#### Tarjan's Offline LCA

```text
Process all queries offline (read all Q queries first)
DFS + DSU:
  visit node u:
    make_set(u)
    ancestor[find(u)] = u
    for each child c of u:
      visit(c)
      union(u, c)
      ancestor[find(u)] = u
    mark u as visited
    for each query (u, v) where v is already visited:
      answer = ancestor[find(v)]
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| u == v | LCA is u itself — handle before any lifting |
| One node is ancestor of other | After equalizing depth, u == v immediately |
| Root queried | depth[root] = 0, up[root][k] = root or -1 (use sentinel) |
| LOG value | Use LOG = 20 for N ≤ 10^6 (2^20 > 10^6) |
| Disconnected nodes | Only valid for rooted connected tree |
| Single node tree | LCA of (0,0) = 0 |

### 5. CODE

```cpp file="Tree/Theory/05_Lowest_Common_Ancestor_LCA.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/05_Lowest_Common_Ancestor_LCA.cpp`

### 6. OPTIMIZE

#### When to use which LCA algorithm

```text
Situation                              Use
─────────────────────────────────────────────────────
Single query or Q very small           Naive O(N)
Q queries, online (queries arrive live) Binary Lifting O(N logN + Q logN)
Q queries, offline (all given upfront)  Tarjan's O(N + Q)
LCA + range queries on paths            HLD (Pattern 9)
LCA inside other algorithms (HLD, etc)  Binary Lifting (precomputed)
```

#### Iterative DFS for Binary Lifting preprocess

```text
If N = 10^5 and tree is a chain → recursive DFS overflows. Replace dfs_lifting with iterative BFS/DFS:
  Process nodes level by level (BFS order)
  Guarantees parent is processed before child
  → up[node][0] is always valid when we fill up[node][k]
```

#### Euler Tour + Sparse Table LCA (RMQ-based)

```text
Alternative to binary lifting:
  Do Euler tour → record nodes in order of DFS entry/exit
  LCA(u,v) = node with minimum depth in Euler tour between
             first occurrence of u and first occurrence of v
  Use sparse table for O(1) RMQ after O(N log N) build
  Query: O(1) vs O(log N) for binary lifting
  Used when: extremely tight time limits + read-only queries
```

### 7. KEY INSIGHT — Why Binary Jumps Work

```text
Any integer diff can be written as sum of powers of 2 (binary).
So any distance d can be covered in at most LOG jumps.

Example: lift by 13 = 1101 in binary
  bit 3 set     → jump 8
  bit 2 set     → jump 4
  bit 1 not set → no jump
  bit 0 set     → jump 1
  Total: 3 jumps to cover 13 levels ✓

This is why LOG = 20 is enough:
  2^20 = 1,048,576 > 10^6
  Any depth up to 10^6 covered in at most 20 jumps
```

### 8. VARIANTS

1. LC 1123 — Lowest Common Ancestor of Deepest Leaves
   - Find LCA of all deepest leaves simultaneously
   - Twist: return {lca\_node, max\_depth} pair from DFS
2. CF 460D — Little Victor and Set (uses LCA on tree path)
   - Path between nodes = LCA-based distance query
   - Rated \~1700, combines LCA with counting on paths

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Using int for up table when node is -1 sentinel | Use -1 consistently and guard: if (up[node][k-1] != -1) before jumping |
| In query, jumping when ancestors are equal | Only jump when up[u][k] != up[v][k] — stop before LCA |
| Not swapping to ensure depth[u] >= depth[v] | Always if (depth[u] < depth[v]) swap(u, v) at start of query |
| Using LOG = 17 for N = 10^5 | 2^17 = 131072 > 10^5 is fine, but use LOG = 20 for safety |
| Tarjan's: not registering query for both u and v | Register at queries[u] AND queries[v] — DFS visits each once |
| Forgetting u == v check after depth equalization | If same node after lifting, return immediately |
| Recursive preprocess on chain N = 10^5 | Use iterative BFS-order processing for the sparse table fill |

### 🎤 Interview Q&A

**❓ Compare the ways to compute LCA.**

Climbing with parent pointers is O(N) per query and fine for a few queries. Binary lifting needs O(N log N) memory and answers in O(log N); it also finds the K-th ancestor and path aggregates such as the maximum edge. Euler tour with a sparse table answers in O(1) after O(N log N) and is best for many queries on a fixed tree. Tarjan's offline method uses a DSU and is nearly linear, but needs all queries in advance. HLD also gives LCA in O(log N) with only O(N) memory.

## 🌳 Pattern 6: Tree Diameter & Farthest Node

### 1. INTUITION

The diameter of a tree is the longest path between any two nodes (measured in edges or weights depending on problem).

Three approaches — each reveals something deeper:

```text
Approach 1 — Two BFS/DFS:
  Pick any node → BFS/DFS → find farthest node u
  From u → BFS/DFS → find farthest node v
  dist(u, v) = diameter

Approach 2 — Tree DP (Pattern 4 revisited):
  At each node: diameter candidate = longest down-left + longest down-right
  Global max across all nodes = diameter

Approach 3 — LCA + depth (Pattern 5):
  diameter = max over all pairs (u,v) of dist(u,v)
  dist(u,v) = depth[u] + depth[v] - 2*depth[LCA(u,v)]
  Not efficient for finding diameter but useful for distance queries
```

Why Two BFS works — the key proof:

```text
Claim: The farthest node from ANY node x is always
       one of the two diameter endpoints.

Proof sketch:
  Let (a, b) be the diameter endpoints.
  For any node x, farthest(x) ∈ {a, b} or another
  endpoint of a diameter path.
  Running BFS twice always finds a diameter endpoint
  on the first pass, then the full diameter on the second.
```

**Farthest node problems extend this:**

- All nodes at maximum distance from a given node
- Centers of tree (nodes that minimize eccentricity)
- Tree isomorphism via centers

### 2. EXAMPLE

```text
Tree (0-indexed, unweighted):
        0
       / \
      1   2
     /     \
    3       4
   /         \
  5           6

─────────────────────────────────────────
Two BFS approach:

BFS from node 0:
  dist: 0→0, 1→1, 2→1, 3→2, 4→2, 5→3, 6→3
  Farthest nodes: 5 and 6 (both at distance 3)
  Pick u = 5

BFS from node 5:
  dist: 5→0, 3→1, 1→2, 0→3, 2→4, 4→5, 6→6
  Farthest node: 6 at distance 6
  v = 6

Diameter = 6 edges
Path: 5 → 3 → 1 → 0 → 2 → 4 → 6

─────────────────────────────────────────
Tree DP approach:

dfs returns height (longest path downward):

  dfs(5) = 0 (leaf)
  dfs(6) = 0 (leaf)
  dfs(3):
    left_h  = dfs(5) = 0
    right_h = -1 (no right child)
    diameter_candidate = (0+1) + (-1+1) = 1+0 = 1
    return 1 + max(0, -1) = 1

  dfs(4):
    left_h  = -1
    right_h = dfs(6) = 0
    diameter_candidate = 0 + 1 = 1
    return 1

  dfs(1):
    left_h  = dfs(3) = 1
    right_h = -1
    diameter_candidate = (1+1) + 0 = 2
    return 2

  dfs(2):
    left_h  = -1
    right_h = dfs(4) = 1
    diameter_candidate = 0 + 2 = 2
    return 2

  dfs(0):
    left_h  = dfs(1) = 2
    right_h = dfs(2) = 2
    diameter_candidate = (2+1) + (2+1) = 6   ← global max
    return 3

Global diameter = 6 ✓

─────────────────────────────────────────
Tree Centers:

Diameter path: 5→3→1→0→2→4→6 (length 6)
Center(s) = middle node(s) of diameter path
  Index 3 on path of 7 nodes (0-indexed: position 3)
  = node 0 is the center

Algorithm: repeatedly remove leaves until 1 or 2 nodes remain
  Round 1: remove 5, 6 → leaves now 3, 4
  Round 2: remove 3, 4 → leaves now 1, 2
  Round 3: remove 1, 2 → leaf now 0
  Center = {0} ✓

─────────────────────────────────────────
Weighted Tree Example:
        0
      / | \
   (3)  (1) (4)
    1   2   3
   (2)     (5)
    4        5

Edge weights shown in parentheses above the child
Edges: 0-1(3), 0-2(1), 0-3(4), 1-4(2), 3-5(5)

Diameter:
  Path 4→1→0→3→5
  Weight = 2 + 3 + 4 + 5 = 14

  At node 0:
    best down left  (through 1) = 3+2 = 5
    best down right (through 3) = 4+5 = 9
    candidate = 5 + 9 = 14 ← diameter
```

### 3. ALGORITHM

#### Two BFS/DFS for Diameter (Unweighted)

```text
bfs(start, n) → returns (farthest_node, dist_array):
  standard BFS from start
  farthest = node with max distance

diameter_two_bfs(root):
  (u, _) = bfs(root)      ← any start, find one endpoint
  (v, dist) = bfs(u)      ← from endpoint, find other
  return dist[v]           ← diameter
```

#### Two BFS/DFS for Diameter (Weighted)

```text
Same as above but BFS → DFS (BFS doesn't work for weighted)
Use DFS with edge weights accumulated
```

#### Tree DP for Diameter

```text
global_diameter = 0

dfs(node, parent):
  max1 = 0, max2 = 0     ← top two heights among children

  for each child c (c != parent):
    h = dfs(c, node) + edge_weight(node, c)
    if h >= max1:
      max2 = max1
      max1 = h
    elif h > max2:
      max2 = h

  global_diameter = max(global_diameter, max1 + max2)
  return max1             ← return best single direction
```

#### Finding ALL Farthest Nodes from Every Node

```text
Two-pass DFS (Re-rooting, preview of Pattern 7):
  Pass 1: For each node, find farthest distance in its subtree
  Pass 2: Combine subtree answer + answer coming from parent
  Result: farthest[v] for every node v
```

#### Tree Centers

```text
Method 1 — Leaf peeling:
  Compute degree of each node
  Add all leaves (degree 1) to queue
  BFS: remove leaves, decrement neighbor degree
       if neighbor becomes leaf, add to queue
  Stop when ≤ 2 nodes remain → those are centers

Method 2 — Via diameter:
  Find diameter path (using two BFS)
  Center = middle node(s) of that path
  If diameter is even: 1 center
  If diameter is odd:  2 centers
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Single node | Diameter = 0, center = node itself |
| Two nodes | Diameter = edge weight, both are centers |
| Star graph | Diameter = 2 (any leaf → root → any leaf) |
| Path graph (chain) | Diameter = N-1 edges, center = middle node |
| All same edge weights | Unweighted logic applies |
| Negative edge weights | Two BFS breaks — use DP only |
| Multiple diameter paths | Two BFS finds ONE, DP finds global max correctly |

### 5. CODE

```cpp file="Tree/Theory/06_Tree_Diameter_Farthest_Node.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/06_Tree_Diameter_Farthest_Node.cpp`

### 6. KEY INSIGHT — Why Two BFS Always Works

```text
Theorem: If u is the farthest node from any arbitrary node x,
         then u is one endpoint of a diameter path.

Consequence: Two BFS is ALWAYS correct regardless of starting node.

Proof by contradiction:
  Suppose diameter is path (a,b) and u ≠ a and u ≠ b.
  Then dist(x, u) >= dist(x, a) and dist(x, u) >= dist(x, b).
  But this contradicts (a,b) being the diameter (can show
  dist(a, b) ≤ dist(u, b) or dist(u, a) using triangle
  inequality on trees — paths are unique).

  Therefore u must be a diameter endpoint. ✓

IMPORTANT: Two BFS works ONLY for unweighted trees or
           trees with non-negative weights.
           For negative weights → use Tree DP only.
```

### 7. CONNECTION TO OTHER PATTERNS

```text
Diameter → Re-rooting (Pattern 7):
  "farthest distance from every node" IS the re-rooting problem
  Two-pass DFS previewed here is exactly the re-rooting technique

Diameter path → LCA (Pattern 5):
  dist(u,v) = depth[u] + depth[v] - 2*depth[LCA(u,v)]
  Diameter = max dist over all pairs (expensive for finding diameter,
  but useful when you already know endpoints)

Centers → Tree Isomorphism:
  Two trees are isomorphic iff their centers match
  and the rooted trees at centers are isomorphic
  (AHU algorithm — rated ~1700 on CF)

Diameter endpoints → Virtual Tree (Pattern 12):
  Diameter endpoints are always included in virtual tree
  of any node set that spans the tree
```

### 8. VARIANTS

1. LC 1245 — Tree Diameter (given as edges list, not binary tree)
   - Build adjacency list, run two BFS
   - Unweighted, general tree
2. CF 1042E — Vasya and Magic Matrix (rated \~1800)
   - Farthest node from every node + weighted diameter
   - Requires two-pass DFS (farthest[] array) as core subroutine

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Starting Two BFS from a leaf assuming it's diameter endpoint | Start from any node — first BFS finds true endpoint |
| Using BFS for weighted diameter | BFS only works for unit weights — use DFS for weighted |
| In Tree DP, initializing max1 = max2 = -1 instead of 0 | Use 0 as base — leaf contributes 0 depth, not negative |
| In farthest-from-every- node, using best child depth for that child itself | When propagating to child c, use best\_sibling = best depth not through c |
| Leaf peeling: not handling single node (n=1) separately | Single node has degree 0, not 1 — special case it |
| Confusing diameter in edges vs nodes | Diameter in edges = path length; in nodes = edges + 1 — clarify upfront |
| Two-pass DFS pass2: forgetting to initialize up\_dist[root] = 0 | Root has no parent contribution — always up\_dist[root] = 0 |

### 🎤 Interview Q&A

**❓ Prove that two BFS runs find the diameter.**

Let a–b be a diameter and u the node farthest from the start s. Walk from s towards the path a–b and let x be the point where it is first reached. If the path s–u goes through x, then u is at least as far from x as a and b are, so replacing one end of a–b by u gives a path that is not shorter. If s–u leaves before x, then u is even farther from x than from the point where it branched off, so the same replacement works. In both cases u is an end of some diameter, and the second BFS from u finds the other end. The proof uses that distances grow along a path, so it fails with negative edge weights; there the tree DP is used.

## 🌳 Pattern 7: Rooting & Re-rooting Technique

### 1. INTUITION

**Re-rooting answers the question:**

"For every node v, what is the answer if v were the root?"

**The naive approach:** root at each node separately, run DFS each time → O(N²). Re-rooting does it in O(N) using exactly two DFS passes.

**The core insight:**

```text
When you move the root from node v to its child c:
  c loses its "child of v" contribution
  v gains a "child of c" contribution

Instead of recomputing from scratch:
  Pass 1 (bottom-up): compute answer assuming root = 0
                      subtree answers flow upward
  Pass 2 (top-down):  propagate "what comes from above"
                      downward to every node
  Combine both at each node = answer if that node were root
```

**When to recognize re-rooting:**

```text
Trigger phrases:
  "for each node, compute X considering the entire tree"
  "sum of distances from node v to all other nodes"
  "maximum depth from every node"
  "answer changes if we re-root at each node"
  "for every node as root, find..."
```

**Two classic problems:**

1. Sum of distances from every node to all other nodes
2. Maximum depth from every node (farthest node distance)

### 2. EXAMPLE

```text
Tree (0-indexed, rooted at 0, unweighted):
        0
       / \
      1   2
     / \
    3   4

─────────────────────────────────────────
Problem: Sum of distances from every node

subtree_size[v] = number of nodes in subtree of v (when rooted at 0)
down_sum[v]     = sum of distances from v to all nodes in its subtree

Pass 1 (bottom-up, root=0):

  dfs(3): size=1, down_sum=0  (leaf, dist to itself=0)
  dfs(4): size=1, down_sum=0  (leaf)
  dfs(1):
    size     = 1 + size[3] + size[4] = 3
    down_sum = (down_sum[3] + size[3])    ← all nodes in left subtree move 1 step closer
             + (down_sum[4] + size[4])
             = (0 + 1) + (0 + 1) = 2
  dfs(2): size=1, down_sum=0  (leaf)
  dfs(0):
    size     = 1 + size[1] + size[2] = 5
    down_sum = (down_sum[1] + size[1])
             + (down_sum[2] + size[2])
             = (2 + 3) + (0 + 1) = 6

  answer[0] = down_sum[0] = 6
  (distances: 0→1=1, 0→2=1, 0→3=2, 0→4=2 → sum=6 ✓)

─────────────────────────────────────────
Pass 2 (top-down, propagate from parent):

Key formula when moving root from v to child c:
  answer[c] = answer[v]
              - subtree_size[c]          ← nodes in c's subtree get 1 closer
              + (n - subtree_size[c])    ← nodes outside c's subtree get 1 farther

  answer[1] = answer[0] - size[1] + (n - size[1])
            = 6 - 3 + (5 - 3) = 6 - 3 + 2 = 5
  Verify: 1→0=1, 1→2=2, 1→3=1, 1→4=1 → sum=5 ✓

  answer[2] = answer[0] - size[2] + (n - size[2])
            = 6 - 1 + (5 - 1) = 6 - 1 + 4 = 9
  Verify: 2→0=1, 2→1=2, 2→3=3, 2→4=3 → sum=9 ✓

  answer[3] = answer[1] - size[3] + (n - size[3])
            = 5 - 1 + (5 - 1) = 5 - 1 + 4 = 8
  Verify: 3→0=2, 3→1=1, 3→2=3, 3→4=2 → sum=8 ✓

  answer[4] = answer[1] - size[4] + (n - size[4])
            = 5 - 1 + 4 = 8 ✓

Final answers: [6, 5, 9, 8, 8]

─────────────────────────────────────────
Problem: Maximum depth from every node

Pass 1 (bottom-up):
  down[v] = farthest distance going INTO subtree of v

  down[3]=0, down[4]=0
  down[1] = 1 + max(down[3], down[4]) = 1
  down[2] = 0
  down[0] = 1 + max(down[1], down[2]) = 2

Pass 2 (top-down):
  up[v] = farthest distance going OUT of subtree of v

  up[0] = 0 (root has nothing above)

  For child c of v:
    up[c] = 1 + max(up[v],
                    best down among siblings of c)

  up[1]: parent=0, sibling best = down[2]=0
    up[1] = 1 + max(up[0], down[2]) = 1 + max(0,0) = 1

  up[2]: parent=0, sibling best = down[1]=2
    up[2] = 1 + max(up[0], down[1]) = 1 + max(0,2) = 3

  up[3]: parent=1, sibling best = down[4]=0
    up[3] = 1 + max(up[1], down[4]) = 1 + max(1,0) = 2

  up[4]: parent=1, sibling best = down[3]=0
    up[4] = 1 + max(up[1], down[3]) = 1 + max(1,0) = 2

  farthest[v] = max(down[v], up[v]):
    farthest[0]=2, farthest[1]=2, farthest[2]=3
    farthest[3]=3, farthest[4]=3 ✓
```

### 3. ALGORITHM

#### Sum of Distances — Pass 1 (bottom-up)

```text
dfs1(node, par):
  subtree_size[node] = 1
  down_sum[node]     = 0

  for each child c:
    dfs1(c, node)
    subtree_size[node] += subtree_size[c]
    down_sum[node]     += down_sum[c] + subtree_size[c]
    ↑ every node in c's subtree is 1 step farther from node
```

#### Sum of Distances — Pass 2 (top-down)

```text
dfs2(node, par):
  answer[node] = down_sum[node] + up_contribution[node]

  for each child c:
    answer[c] = answer[node]
                - subtree_size[c]           ← c's subtree nodes: 1 closer
                + (n - subtree_size[c])     ← rest of tree: 1 farther
    dfs2(c, node)
```

#### Max Depth from Every Node — Pass 1

```text
dfs1(node, par):
  down[node] = 0
  for each child c:
    dfs1(c, node)
    down[node] = max(down[node], 1 + down[c])
```

#### Max Depth from Every Node — Pass 2

```text
dfs2(node, par):
  farthest[node] = max(down[node], up[node])

  // Need top two child depths to avoid using c's own subtree
  // when propagating up[c]
  find best1_depth, best2_depth among children
  (and which child gave best1)

  for each child c:
    if c gave best1:
      up[c] = 1 + max(up[node], best2_depth)
    else:
      up[c] = 1 + max(up[node], best1_depth)

    dfs2(c, node)
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Single node | down\_sum=0, answer=0, no children to propagate |
| Two nodes | answer[0]=1, answer[1]=1, size[child]=1 |
| Star graph | Root center: answer = N-1. Leaves: answer = 2\*(N-2)+1 = 2N-3 |
| Chain (path graph) | answer[middle] = min, answer[endpoints] = max |
| All same weights | Standard unweighted logic works |
| Weighted edges | Accumulate edge weight instead of +1 in formulas |

### 5. CODE

```cpp file="Tree/Theory/07_Rooting_Re_rooting_Technique.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/07_Rooting_Re_rooting_Technique.cpp`

### 6. THE RE-ROOTING FORMULA — GENERALIZED

```text
Let f(v) = answer when tree is rooted at v.
Let g(v) = answer computed only within subtree of v (root = 0).

When you move root from v to child c:

  Nodes in c's subtree:    their distance to new root DECREASES
  Nodes outside c's subtree: their distance to new root INCREASES

For SUM OF DISTANCES specifically:
  f(c) = f(v) - subtree_size[c] + (n - subtree_size[c])
       = f(v) + n - 2 * subtree_size[c]

For MAX DEPTH:
  Not additive — must track top two child depths
  to correctly exclude child's own subtree from propagation

General rule:
  If combination is ADDITIVE (sum, count):
    → Simple formula using subtree_size
    → O(N) with straightforward pass 2

  If combination is MAX/MIN (depth, diameter):
    → Must track top TWO best values per node
    → Use prefix/suffix arrays or just store top2
    → Still O(N) but more careful implementation
```

### 7. OPTIMIZE

#### Avoiding prefix arrays with top-2 trick

```text
For MAX-type re-rooting (e.g., max depth), instead of building prefix/suffix arrays for each node's children,
just store the top 2 child contributions:

best1_depth, best1_child  ← overall best
best2_depth               ← second best (different child)

When propagating to child c:
  if c == best1_child: use best2_depth as sibling best
  else:               use best1_depth as sibling best

This avoids O(degree) prefix arrays and uses O(1) per child. Already shown in dfs2_depth — always prefer this for max/min.
```

#### Iterative re-rooting for large N

```text
If N = 10^5 and tree is a chain:
  Recursion depth = 10^5 → stack overflow
  Solution: BFS order processing
    1. BFS from root → get processing order (topological order)
    2. Process in REVERSE BFS order for pass 1 (bottom-up)
    3. Process in BFS order for pass 2 (top-down)
    No recursion needed — guaranteed safe for any tree shape
```

### 8. VARIANTS

1. LC 834 — Sum of Distances in Tree
   - Exact problem 1 above
   - Classic re-rooting, rated Hard on LeetCode
2. CF 1324F — Maximum White Subtree (rated \~1700)
   - Re-rooting with DP combining positive/negative node values
   - Twist: only extend subtree if it improves the answer
   - dp[v] = max(0, sum of children's dp + node\_value)

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Pass 2 using child's own down\_depth for up\_depth propagation | Use best\_sibling — NEVER include child's own subtree |
| Sum formula: forgetting to multiply by edge weight | down\_sum += down\_sum[child] + subtree\_size[child] \* weight |
| Not initializing up\_depth[root] = 0 before pass 2 | Root has no upward contribution — must be 0 explicitly |
| Using only best1 depth for all children in max re- rooting | Child that gave best1 must use best2, others use best1 |
| Recomputing subtree\_size after pass 2 starts | subtree\_size is read-only after pass 1 — never modify in pass 2 |
| answer[root] = down\_sum[root] forgetting up contribution | answer[root] = down\_sum[root] is correct since up[root] = 0 — fine |
| Prefix array size off-by- one | prefix[m+1], fill prefix[0]=0, then prefix[i+1] = prefix[i] + child[i] |

**Pattern 8:** Euler Tour / DFS Ordering

### 🎤 Interview Q&A

**❓ What is the general recipe for rerooting?**

First compute down[v], the answer for the subtree of v, bottom-up. Then compute up[v], the contribution of everything outside the subtree, top-down. For a child c, up[c] combines up[v] with down of all siblings of c. To exclude c, use subtraction if the operation has an inverse, such as a sum; keep the best two values for a maximum; or use prefix and suffix products over the children in general. The full answer combines down[v] and up[v]. Both passes are O(N).

## 🌳 Pattern 8: Euler Tour / DFS Ordering (Flatten the Tree)

### 1. INTUITION

The Euler Tour is the single most powerful tree-flattening technique. It converts tree structure into a flat array so you can apply range data structures (Fenwick Tree, Segment Tree) on subtrees and paths.

**The core insight:**

```text
When you enter a node v during DFS, record its entry time: in[v]
When you leave a node v during DFS, record its exit time: out[v]

Then:
  Subtree of v = contiguous range [in[v], out[v]] in the DFS order array
  Node u is in subtree of v ⟺ in[v] <= in[u] <= out[v]

This means:
  "Update all nodes in subtree of v" = range update [in[v], out[v]]
  "Query sum/max in subtree of v"    = range query  [in[v], out[v]]
  Both done in O(log N) with Fenwick/Segment Tree
```

**Three uses of Euler Tour:**

```text
Use 1 — Subtree queries:
  Flatten tree with in/out times
  Map each node to its in-time position
  Apply BIT/Segment Tree on flattened array

Use 2 — LCA via RMQ:
  Record nodes in order of DFS visits (including revisits)
  LCA(u,v) = node with minimum depth between
             first_occurrence[u] and first_occurrence[v]
  Range Minimum Query on Euler tour array

Use 3 — Path queries (combined with HLD, Pattern 9):
  Euler tour alone handles subtree queries
  For path queries, need HLD on top
```

### 2. EXAMPLE

```text
Tree (0-indexed, rooted at 0):
        0
       / \
      1   2
     / \
    3   4

DFS order (preorder): 0 → 1 → 3 → 4 → 2

Euler Tour (in/out times, 0-indexed timestamps):
  Enter 0: in[0]=0
    Enter 1: in[1]=1
      Enter 3: in[3]=2
      Leave 3: out[3]=2   ← leaf: in==out
      Enter 4: in[4]=3
      Leave 4: out[4]=3
    Leave 1: out[1]=3
    Enter 2: in[2]=4
    Leave 2: out[2]=4
  Leave 0: out[0]=4

in[] :  0→0, 1→1, 3→2, 4→3, 2→4
out[]:  0→4, 1→3, 3→2, 4→3, 2→4

Flat array (indexed by in-time):
  pos:    0  1  2  3  4
  node:   0  1  3  4  2
  value: v0 v1 v3 v4 v2  (original node values placed at in-time position)

Subtree queries:
  Subtree of 0 = [in[0], out[0]] = [0, 4] → all 5 nodes ✓
  Subtree of 1 = [in[1], out[1]] = [1, 3] → nodes 1,3,4 ✓
  Subtree of 2 = [in[2], out[2]] = [4, 4] → node 2 only ✓
  Subtree of 3 = [in[3], out[3]] = [2, 2] → node 3 only ✓

Example: "Add 5 to all nodes in subtree of 1"
  → range update [1, 3] on BIT/Seg Tree ✓

Example: "Query sum of subtree of 0"
  → range query [0, 4] ✓

─────────────────────────────────────────
Euler Tour for LCA (revisit-based):

Record node every time you ENTER or LEAVE it:
0, 1, 3, 1, 4, 1, 0, 2, 0
^                           → depth 0
   ^                        → depth 1
      ^                     → depth 2
         ^                  → depth 1 (back to 1 after visiting 3)
            ^               → depth 2
               ^            → depth 1 (back to 1 after visiting 4)
                  ^         → depth 0 (back to 0)
                     ^      → depth 1
                        ^   → depth 0

euler_tour = [0, 1, 3, 1, 4, 1, 0, 2, 0]
depth_tour = [0, 1, 2, 1, 2, 1, 0, 1, 0]
first_occurrence: 0→0, 1→1, 3→2, 4→4, 2→7

LCA(3, 4):
  first_occurrence[3] = 2
  first_occurrence[4] = 4
  Range [2, 4] in depth_tour = [2, 1, 2]
  Minimum depth = 1 at position 3 → node 1
  LCA(3, 4) = 1 ✓

LCA(3, 2):
  first_occurrence[3] = 2
  first_occurrence[2] = 7
  Range [2, 7] in depth_tour = [2,1,2,1,0,1]
  Minimum depth = 0 at position 6 → node 0
  LCA(3, 2) = 0 ✓
```

### 3. ALGORITHM

#### Euler Tour (in/out times)

```text
timer = 0
dfs(node, par):
  in[node] = timer++
  order[in[node]] = node        ← flat array
  for each child c (c != par):
    dfs(c, node)
  out[node] = timer - 1         ← out = last timestamp in subtree
```

#### Apply BIT for Subtree Sum Query

```text
After building Euler tour:
  Map each node v to position in[v] in BIT

Point update on node v:
  BIT.update(in[v], delta)

Subtree sum query for subtree of v:
  BIT.query(in[v], out[v])      ← prefix_sum(out[v]) - prefix_sum(in[v]-1)
```

#### Euler Tour for LCA (RMQ-based)

```text
timer = 0
dfs_lca_euler(node, par, depth):
  first_occurrence[node] = timer
  euler_tour[timer] = node
  depth_tour[timer] = depth
  timer++

  for each child c:
    dfs_lca_euler(c, node, depth+1)
    euler_tour[timer] = node    ← revisit parent after child
    depth_tour[timer] = depth
    timer++

Total euler_tour size = 2*N - 1

LCA(u, v):
  l = min(first_occurrence[u], first_occurrence[v])
  r = max(first_occurrence[u], first_occurrence[v])
  pos = RMQ(depth_tour, l, r)  ← index of minimum depth in range
  return euler_tour[pos]
```

#### Sparse Table for O(1) RMQ

```text
Build sparse table on depth_tour array:
  sparse[i][k] = index of minimum in depth_tour[i..i+2^k-1]

Query RMQ(l, r):
  k = floor(log2(r - l + 1))
  return min_index(sparse[l][k], sparse[r-(1<<k)+1][k])
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Single node | in[0]=0, out[0]=0, flat array has 1 element |
| Leaf node | in[v] == out[v] always |
| Root | in[root]=0, out[root]=N-1 always (whole array) |
| LCA of node with itself | first\_occurrence[u]==first\_occurrence[v], RMQ returns u |
| Chain tree | in/out span: root spans [0,N-1], each node spans one less |
| Timer 0- indexed vs 1- indexed | Be consistent — BIT often prefers 1-indexed |

### 5. CODE

```cpp file="Tree/Theory/08_Euler_Tour_DFS_Ordering_Flatten_the_Tree.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/08_Euler_Tour_DFS_Ordering_Flatten_the_Tree.cpp`

### 6. KEY INSIGHT — Why Subtree = Contiguous Range

```text
DFS visits a node v, then visits ALL nodes in v's subtree before returning to v's parent.

This means in the flat DFS order array:
  v appears at position in[v]
  ALL descendants appear at positions in[v]+1 ... out[v]
  v's parent appears BEFORE in[v] or AFTER out[v]

Therefore:
  u is in subtree of v  ⟺  in[v] <= in[u] <= out[v]

This is the KEY property that makes Euler Tour so powerful. Without it, subtree queries would require O(subtree_size) time.
With it, any range data structure works on subtrees in O(log N).
```

### 7. EULER TOUR vs BINARY LIFTING for LCA

```text
Method              Preprocess      Query     Space
─────────────────────────────────────────────────────
Binary Lifting      O(N log N)      O(log N)  O(N log N)
Euler + Sparse      O(N log N)      O(1)      O(N log N)
Euler + Block RMQ   O(N)            O(1)      O(N)

When to use which:
  Most competitive programming → Binary Lifting
    (simpler to code, also gives kth ancestor for free)
  When LCA is bottleneck in tight TL → Euler + Sparse
    (O(1) query beats O(log N) when Q is very large)
  When memory is tight → Euler + Block RMQ
    (but very complex to implement)
```

### 8. VARIANTS

1. CF 600E — Lomsat gelral (rated \~2100, uses DSU on Trees)
   - Subtree queries on colors
   - Euler tour flattens tree, then offline processing
2. LC 2458 — Height of Binary Tree After Subtree Removal Queries
   - For each query: remove subtree of v, find height of remaining tree
   - Euler tour identifies subtree range to skip during height computation

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| out[v] = timer instead of timer - 1 | Exit time = last timestamp IN subtree = timer - 1 after all children done |
| BIT using 0-indexed but forgetting i++ | BIT needs 1-indexed internally — shift by 1 in update/query |
| Sparse table storing VALUE not INDEX | Store INDEX of minimum — needed to recover which node is LCA |
| Euler tour for LCA: size is N not 2N-1 | LCA euler tour has 2\*N-1 entries due to revisits |
| Subtree update using BIT (BIT only supports point update) | Use Segment Tree with lazy propagation for range updates on subtrees |
| Mixing subtree euler tour and LCA euler tour | These are DIFFERENT — in/out euler has N entries, LCA euler has 2N-1 entries |
| Not resetting timer between multiple test cases | Reset timer\_subtree = 0 and timer\_lca = 0 before each test |

### 🎤 Interview Q&A

**❓ Why does the Euler tour turn subtree queries into range queries?**

DFS assigns in[v] when it enters v and out[v] when it leaves. All nodes visited between these moments are exactly the descendants of v, so the subtree is the contiguous range [in[v], out[v]]. A Fenwick or segment tree over this order then answers subtree sums and updates in O(log N). It also gives an O(1) ancestor test: u is an ancestor of v if in[u] ≤ in[v] and out[v] ≤ out[u]. Paths are not contiguous here, so they need HLD or LCA with prefix values.

## 🌳 Pattern 9: Heavy-Light Decomposition (HLD)

### 1. INTUITION

HLD solves the hardest class of tree query problems:

"Update or query values on the path between any two nodes u and v"

Euler Tour (Pattern 8) handles subtree queries in O(log N). But for path queries (u → v), the path is NOT a contiguous range in the Euler tour array.

HLD fixes this by decomposing the tree into chains such that:

```text
Any root-to-leaf path crosses at most O(log N) chains.
Each chain IS a contiguous range in a flat array.
So any u→v path = at most O(log N) contiguous ranges. Apply Segment Tree on each range → O(log²N) per query.
```

**The heavy-light split:**

```text
For every node v, among all its children:
  Heavy child = child with the LARGEST subtree size
  Light children = all other children

Heavy edge: edge from v to its heavy child
Light edge: edge from v to any light child

Heavy chain: maximal path of consecutive heavy edges
```

**Why O(log N) chains on any path:**

```text
When you traverse a light edge upward (child → parent):
  The subtree size at LEAST doubles
  (because heavy child has the largest subtree,
   so any other child has subtree size < parent_size/2)

Since size can double at most log N times before reaching N:
  Any root-to-node path crosses at most log N light edges
  → at most log N chain switches → at most log N range queries
```

### 2. EXAMPLE

```text
Tree (0-indexed, rooted at 0):
          0 (size=9)
        /   \
      1(6)   2(2)
     /   \     \
   3(3)  4(2)  5(1)
   /     /
 6(2)  7(1)
 /
8(1)

subtree_size: 0→9, 1→6, 2→2, 3→3, 4→2, 5→1, 6→2, 7→1, 8→1

Heavy children (largest subtree among children):
  0's children: 1(size=6), 2(size=2) → heavy = 1
  1's children: 3(size=3), 4(size=2) → heavy = 3
  2's children: 5(size=1)            → heavy = 5
  3's children: 6(size=2)            → heavy = 6
  4's children: 7(size=1)            → heavy = 7
  6's children: 8(size=1)            → heavy = 8

Heavy edges: 0→1, 1→3, 3→6, 6→8, 2→5, 4→7

Heavy chains:
  Chain 1: 0 → 1 → 3 → 6 → 8  (head=0)
  Chain 2: 2 → 5               (head=2)
  Chain 3: 4 → 7               (head=4)

HLD flat array (DFS order, heavy child first):
  pos: 0  1  2  3  4  5  6  7  8
  node: 0  1  3  6  8  4  7  2  5

  chain_head[0]=0, chain_head[1]=0, chain_head[3]=0
  chain_head[6]=0, chain_head[8]=0
  chain_head[2]=2, chain_head[5]=2
  chain_head[4]=4, chain_head[7]=4

  pos_in_hld (in[v]):
    0→0, 1→1, 3→2, 6→3, 8→4
    4→5, 7→6
    2→7, 5→8

─────────────────────────────────────────
Path query: sum on path 8 → 5
  Path: 8 → 6 → 3 → 1 → 0 → 2 → 5

  u=8 (chain_head=0, depth=0)
  v=5 (chain_head=2, depth=1)

  depth[chain_head[v]] > depth[chain_head[u]]
  → v's chain head is deeper → process v's chain first

  Query [in[chain_head[v]], in[v]] = [in[2], in[5]] = [7,8]
  Move v = parent[chain_head[v]] = parent[2] = 0

  Now: u=8 (chain_head=0), v=0 (chain_head=0)
  Same chain! Query [in[min_pos], in[max_pos]]
  in[8]=4, in[0]=0 → query [0, 4]

  Total queries: [7,8] and [0,4]
  Sum = values at positions 7,8 + values at positions 0,1,2,3,4
      = values of nodes 2,5 + nodes 0,1,3,6,8 ✓
```

### 3. ALGORITHM

#### HLD Preprocess (Two DFS)

```text
DFS 1: compute subtree_size[], identify heavy_child[]
  dfs1(node, par):
    subtree_size[node] = 1
    heavy_child[node] = -1
    max_size = 0
    for each child c:
      dfs1(c, node)
      subtree_size[node] += subtree_size[c]
      if subtree_size[c] > max_size:
        max_size = subtree_size[c]
        heavy_child[node] = c

DFS 2: assign HLD positions, record chain heads
  dfs2(node, par, head):
    chain_head[node] = head
    in[node] = timer++         ← HLD flat array position
    if heavy_child[node] != -1:
      dfs2(heavy_child[node], node, head)  ← continue same chain
    for each light child c:
      dfs2(c, node, c)                     ← start new chain, c is its own head
```

#### Path Query

```text
query_path(u, v):
  result = identity
  while chain_head[u] != chain_head[v]:
    if depth[chain_head[u]] < depth[chain_head[v]]:
      swap(u, v)
    // u's chain head is deeper → process u's chain segment
    result = combine(result, seg_query(in[chain_head[u]], in[u]))
    u = parent[chain_head[u]]
  // Now u and v on same chain
  if depth[u] > depth[v]: swap(u, v)
  result = combine(result, seg_query(in[u], in[v]))
  return result
```

#### Path Update

```text
update_path(u, v, val):
  while chain_head[u] != chain_head[v]:
    if depth[chain_head[u]] < depth[chain_head[v]]:
      swap(u, v)
    seg_update(in[chain_head[u]], in[u], val)
    u = parent[chain_head[u]]
  if depth[u] > depth[v]: swap(u, v)
  seg_update(in[u], in[v], val)
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Single node | Path query on (v,v): same chain, range [in[v],in[v]] |
| u is ancestor of v | They end up on same chain immediately after depth equalization |
| Edge weights vs node weights | Edge weight: assign weight to the DEEPER node of each edge |
| Root node | chain\_head[root] = root, parent[root] = -1 |
| Star graph | Root is heavy child of nothing, all leaves are light → log N = 1 |
| Chain tree | One long heavy chain → all queries are O(1) range queries |

### 5. CODE

```cpp file="Tree/Theory/09_Heavy_Light_Decomposition_HLD.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/09_Heavy_Light_Decomposition_HLD.cpp`

### 6. KEY INSIGHT — Heavy Child Always First in DFS2

```text
Why must we visit heavy child BEFORE light children in DFS2?

Chain property requirement:
  A heavy chain = sequence of nodes connected by heavy edges
  In the HLD flat array, all nodes of a chain must be CONTIGUOUS

If we visit heavy child first:
  node v gets position p
  heavy child gets position p+1
  heavy child's heavy child gets p+2
  ... chain stays contiguous ✓

If we visit light child first:
  node v gets position p
  light child gets position p+1
  heavy child gets position p+1+subtree_size[light_child]
  Chain is NOT contiguous ✗
  Segment tree range queries would be wrong

This is the single most important implementation detail in HLD.
Miss this → wrong answers, hard to debug.
```

### 7. EDGE WEIGHTS vs NODE WEIGHTS

```text
HLD naturally assigns values to NODES.
But many problems have values on EDGES (not nodes).

Standard trick: assign edge weight to the DEEPER node.
  Edge (u→v) where v is child: assign weight to v
  (root gets weight 0 or identity element)

Path query for edges:
  Same HLD traversal BUT exclude LCA node from query
  (LCA's value represents the edge above it, which is not on path)

Implementation:
  In final step when u and v are on same chain:
    if u == v: skip (single node, no edge)
    else: query [in_hld[deeper_node_of(u,v)], in_hld[farther_of(u,v)]]
          i.e., exclude the shallower endpoint (LCA)
```

### 8. HLD vs OTHER PATTERNS

```text
Problem type               Best approach
──────────────────────────────────────────────────────
Subtree queries only       Euler Tour + BIT/Seg (O(log N))
Path queries, no updates   LCA + depth arrays
Path queries + updates     HLD (O(log²N))
Path queries, tight TL     HLD + Seg Tree (O(log²N) typical)
Distance pairs counting    Centroid Decomp (Pattern 10)
K special nodes on tree    Virtual Tree (Pattern 12)
```

### 9. VARIANTS

1. CF 375D — Tree and Queries (rated \~1800)
   - Path queries with color counting
   - HLD + offline Mo's algorithm on tree paths
2. SPOJ QTREE — Query on a Tree
   - Classic HLD problem: max edge weight on path, update single edge
   - Template problem for HLD with edge weights

### 10. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Visiting a light child before the heavy child in DFS2 | Always visit heavy\_child[node] FIRST in DFS2 |
| Using in\_hld[v] + subtree\_size[v] for the subtree end | Correct formula: in\_hld[v] + subtree\_size[v] - 1 |
| Path query not swapping to the deeper chain head | Always process the node whose chain\_head is DEEPER |
| Edge weights: including the LCA node in a path query | For edge weights, exclude the LCA from the final same-chain query |
| Forgetting parent\_node[root] = -1 | After the LCA jump u = parent\_node[chain\_head[u]], the root's parent must be a valid sentinel |
| Segment tree 1-indexed but HLD positions 0-indexed | Pick ONE convention and stay consistent throughout |
| Not rebuilding the segment tree after re-running DFS | Reset timer\_hld=0 and reinitialize the seg tree when testing multiple cases |

### 🎤 Interview Q&A

**❓ Why does any path cross only O(log N) light edges in HLD?**

The heavy child is the child with the largest subtree. If we go down a light edge from v to c, then the heavy child has at least as many nodes as c, so size[c] ≤ size[v] / 2. The size halves at every light edge, so a path from the root contains at most log₂ N of them. A path between two nodes therefore splits into O(log N) heavy chains, each contiguous in the array. With a segment tree a path query costs O(log² N).

## 🌳 Pattern 10: Centroid Decomposition

### 1. INTUITION

Centroid Decomposition solves problems involving paths between pairs of nodes in a tree — specifically when you need to count, find, or aggregate over all paths efficiently.

**The core insight:**

```text
A centroid of a tree is a node whose removal splits the tree into components each of size ≤ N/2.

Key property: Every tree has at least one centroid.
              (At most two, but usually one suffices.)

Divide and conquer on centroids:
  1. Find centroid c of current tree
  2. Solve all paths that PASS THROUGH c
  3. Remove c from the tree
  4. Recurse on each remaining component

Why this works:
  Every path in the tree either:
    a) Passes through the centroid of some component → handled in step 2
    b) Is entirely within one component → handled recursively in step 4

Why O(N log N):
  Since each component has size ≤ N/2 after centroid removal,
  decomposition tree has depth ≤ log N.
  Each node appears in O(log N) levels of the decomposition.
  Total work = O(N log N).
```

**When to use Centroid Decomposition:**

```text
Trigger phrases:
  "count pairs of nodes with distance = K"
  "count paths with sum = K"
  "for each node, find nearest node with property X"
  "number of paths with length ≤ K"
  "distance queries between arbitrary pairs"
```

### 2. EXAMPLE

```text
Tree (0-indexed, unweighted):
        0
       / \
      1   2
     / \   \
    3   4   5
   /
  6

subtree sizes (whole tree, n=7):
  6→1, 3→2, 4→1, 1→4, 5→1, 2→2, 0→7

Finding centroid of whole tree:
  Start at 0 (size=7)
  Check if 0 is centroid:
    child 1 has size 4 > 7/2=3.5 → not centroid, move to child 1
  Check if 1 is centroid:
    child 3 has size 2 ≤ 3.5 ✓
    child 4 has size 1 ≤ 3.5 ✓
    parent component: 7 - 4 = 3 ≤ 3.5 ✓
    → 1 is centroid! ✓

After removing centroid 1:
  Components: {0,2,5}, {3,6}, {4}
  Centroids of each:
    {0,2,5}: centroid = 0 or 2 (size 3, both work)
    {3,6}:   centroid = 3
    {4}:     centroid = 4

Centroid decomposition tree:
         1          ← centroid of whole tree
       / | \
      0  3   4      ← centroids of sub-components
     / \  \
    2   5  6        ← centroids of sub-sub-components

─────────────────────────────────────────
Problem: Count pairs (u,v) with dist(u,v) = 3

Step: At centroid c=1, find all paths through 1 of length 3
  Distances from centroid 1:
    to 0: 1,  to 2: 2,  to 5: 3
    to 3: 1,  to 6: 2
    to 4: 1

  Paths through centroid 1 of length 3:
    From left  subtree {0,2,5}: dist 1,2,3
    From right subtree {3,6}:   dist 1,2
    From right subtree {4}:     dist 1

  dist(u,1) + dist(1,v) = 3, with u and v in different components:
    dist 1 + dist 2: (0,6), (2,3), (2,4), (4,6) → 4 pairs
    dist 0 (the centroid itself) + dist 3: (1,5) → 1 pair
  Total through centroid 1: 5 pairs

  Efficiently: collect all distances d[] from centroid
  For each d[i], look up how many d[j] satisfy d[j] = K - d[i]
  Use frequency map / sorted array + two pointers

Recurse on {0,2,5}, {3,6}, {4} separately
```

### 3. ALGORITHM

#### Finding the Centroid

```text
get_subtree_size(node, par):
  sz[node] = 1
  for each child c (c != par):
    get_subtree_size(c, node)
    sz[node] += sz[c]

get_centroid(node, par, tree_size):
  for each child c (c != par):
    if sz[c] > tree_size / 2:
      return get_centroid(c, node, tree_size)
  // No child has size > tree_size/2
  // Check parent component: tree_size - sz[node]
  if tree_size - sz[node] > tree_size / 2:
    // shouldn't happen if we started at a valid node
    // but guard anyway
  return node
```

#### Centroid Decomposition Main

```text
decompose(node, par):
  get_subtree_size(node, par)
  c = get_centroid(node, par, sz[node])

  centroid_parent[c] = par  ← build centroid decomp tree
  removed[c] = true         ← mark centroid as removed

  solve(c)                  ← handle all paths through c

  for each neighbor v of c:
    if not removed[v]:
      decompose(v, c)        ← recurse on each component
```

#### Counting Pairs with Distance = K

```text
solve(centroid c):
  collect all distances from c to every node in current component
  (DFS, skip removed nodes)

  count += frequency(K - d) for each distance d
  BUT subtract paths that go through c and stay in same subtree
  (these are counted twice — going in and out same component)

  Efficient implementation:
    total_count += count_from(c, -1, 0)   ← all nodes
    for each child subtree of c:
      total_count -= count_from(child, c, 1)  ← subtract same-component paths
      (the 1 accounts for the edge to child)
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Single node | No pairs, return 0 |
| K = 0 | Only pair is (v, v) for each node — depends on problem definition |
| K > diameter | Answer is 0 |
| Disconnected after centroid removal | removed[] array handles this — skip removed nodes in DFS |
| Multiple edges to centroid | Each child subtree handled separately |
| Weighted tree | Accumulate edge weights in distance DFS |

### 5. CODE

```cpp file="Tree/Theory/10_Centroid_Decomposition.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/10_Centroid_Decomposition.cpp`

### 6. KEY INSIGHT — Why We Subtract Same-Subtree Paths

```text
When counting paths through centroid c with distance K:

WRONG approach:
  Collect ALL distances from c to every node in component
  Count pairs (i,j) where dist[i] + dist[j] = K
  ✗ This counts paths where BOTH i and j are in the SAME
    child subtree of c — but that path doesn't go through c!

CORRECT approach (inclusion-exclusion):
  total += count_pairs(all distances from c)
  for each child subtree S of c:
    total -= count_pairs(distances from c within S only)

The subtracted part removes paths i→c path→j where
both i and j are in the same subtree (path doesn't cross c).

The remaining counted paths ALL genuinely pass through c. ✓

Visual:
        c
       /|\
      A B C   ← three subtrees

  Pair (a₁,a₂) both in A: path a₁→c→a₂ doesn't cross c boundary
  This gets added in "all distances" count
  But subtracted in "distances within A" count
  Net contribution = 0 ✓

  Pair (a₁,b₁) one in A, one in B: path a₁→c→b₁ DOES cross c
  Added in "all distances", NOT in any single subtree count
  Net contribution = 1 ✓
```

### 7. CENTROID DECOMP vs HLD

```text
Use Centroid Decomp when:
  Counting/aggregating over ALL pairs of nodes (paths)
  "How many paths have property X?" type questions
  Online nearest-node queries
  Distance distribution problems

Use HLD when:
  Queries on SPECIFIC path (given u and v explicitly)
  Updates on specific paths
  "What is the value on path u→v?" type questions

Key difference:
  HLD answers: "query/update THIS specific path"
  Centroid: answers: "aggregate over ALL paths through a region"
```

### 8. VARIANTS

1. CF 342E — Xenia and Tree (rated \~2200)
   - Centroid decomp + LCA for path painting and counting
   - Classic hard centroid problem
2. CF 916E — Jamie and Tree (rated \~2400)
   - Combines centroid decomp with online queries
   - Distance queries to nearest colored node

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Not marking centroid as removed[c]=true before recursing | Must mark BEFORE recursing or components bleed into each other |
| Calling get\_subtree\_size only once for whole tree | Must call AGAIN before each get\_centroid — sizes change as components shrink |
| Forgetting to subtract same- subtree pairs | Always use inclusion-exclusion: add all, subtract per-child |
| Two-pointer pair counting with duplicate values | Handle dist[lo]==dist[hi] case separately: len\*(len-1)/2 |
| Online query: walking centroid tree using parent\_node not centroid\_parent | Must walk centroid\_parent[] chain, NOT original tree parent |
| Recursion depth on chain tree | Centroid decomp recursion depth = O(log N) always — safe even for chain |
| Not resetting removed[] between test cases | Always fill(removed, removed+n, false) at start |

### 🎤 Interview Q&A

**❓ When do you use centroid decomposition and when HLD?**

HLD is for queries and updates on a given path, such as the maximum edge between u and v. Centroid decomposition is for questions about all paths, such as the number of pairs with distance K, or for "nearest marked node" queries. Removing the centroid leaves parts with at most N/2 nodes, so the depth is at most log N. Every path passes through exactly one centroid as its highest one, where it is counted. Paths that stay inside one part must be subtracted. The usual time is O(N log N) or O(N log² N).

## 🌳 Pattern 11: Small-to-Large Merging (DSU on Trees)

### 1. INTUITION

Small-to-Large Merging solves problems where you need to maintain a data structure (set, map, multiset) for each subtree and combine children's data structures at each parent.

**The naive approach:**

```text
At each node, merge all children's sets into one.
If we always merge smaller into larger:
  Each element moves from smaller set to larger set.
  An element's set size at LEAST DOUBLES each time it moves.
  Size can double at most log N times before reaching N.
  → Each element moves O(log N) times total.
  → Total work = O(N log N) regardless of tree shape.
```

Two distinct techniques share this name:

```text
Technique 1 — Small-to-Large Set Merging:
  Explicitly merge smaller child's set into larger child's set
  Use std::set, std::map, or std::unordered_map
  Classic: count distinct values in subtree, most frequent in subtree

Technique 2 — DSU on Trees (Sack Algorithm):
  Uses Euler Tour + Heavy-Light idea
  Heavy child's data structure is "inherited" (not rebuilt)
  Light children's contributions added then removed
  Classic: for each node, answer query about its entire subtree
  Time: O(N log N) with O(1) per element add/remove
```

**When to recognize this pattern:**

```text
Trigger phrases:
  "for each node, find the most frequent element in its subtree"
  "count distinct colors in subtree of each node"
  "merge sets from children, answer query at parent"
  "each node has a color/label, queries on subtree statistics"
  "offline subtree queries needing frequency maps"
```

### 2. EXAMPLE

```text
Tree (0-indexed, rooted at 0):
Each node has a color value.

        0(col=1)
       / \
      1(2) 2(1)
     / \     \
   3(2)  4(3)  5(1)
   /
  6(2)

─────────────────────────────────────────
Problem: For each node v, find the most
         frequent color in subtree of v.

Subtrees and their color frequencies:
  subtree(6): {2:1}          → most frequent = 2
  subtree(3): {2:2}          → most frequent = 2
  subtree(4): {3:1}          → most frequent = 3
  subtree(1): {2:3, 3:1}     → most frequent = 2
  subtree(5): {1:1}          → most frequent = 1
  subtree(2): {1:2}          → most frequent = 1
  subtree(0): {1:3, 2:3, 3:1}→ most frequent = 1 or 2 (tie)

─────────────────────────────────────────
Small-to-Large Merging trace at node 1:
  Children: 3 (set size 2: {2→2}), 4 (set size 1: {3→1})
  Larger set = child 3's set ({2→2})
  Merge smaller (child 4: {3→1}) into larger:
    Add col 3 with freq 1 to larger set
    Result: {2→2, 3→1}
  Add node 1's own color (2): {2→3, 3→1}
  Most frequent in subtree(1) = 2 ✓

─────────────────────────────────────────
DSU on Trees trace (Sack algorithm):
  Uses heavy child concept from HLD.
  heavy_child[1] = 3 (larger subtree, size=2 vs size=1)

  Process node 1:
    1. Process light children of 1 (child 4):
       DFS into subtree(4), add colors, compute answer for 4
       ERASE all colors added by subtree(4) after done
    2. Process heavy child of 1 (child 3):
       DFS into subtree(3), add colors, KEEP them (don't erase)
    3. Add node 1's own color to frequency map
    4. Add colors from light children AGAIN (permanently now)
    5. Compute answer for node 1 using current frequency map

  The "keep heavy child, add light children" pattern
  ensures each node's color is added O(log N) times total.
```

### 3. ALGORITHM

#### Small-to-Large Set Merging

```text
dfs(node, par):
  // Get set for this node (start with just its own value)
  node_set[node] = {node_val[node]}

  for each child c:
    dfs(c, node)

    // Merge smaller into larger
    if node_set[node].size() < node_set[c].size():
      swap(node_set[node], node_set[c])

    // Merge c's set into node's set
    for each element e in node_set[c]:
      node_set[node].insert(e)
      // or: freq_map[node][e] += freq_map[c][e]

    node_set[c].clear()  ← free memory

  compute_answer(node, node_set[node])
```

#### DSU on Trees (Sack) — More Efficient

```text
Precompute: heavy_child[v] for each node v (largest subtree child)

add(node, par, val):
  // Add all nodes in subtree to global frequency map
  freq[color[node]] += val
  for each child c (c != par):
    add(c, node, val)

dfs_sack(node, par, keep):
  // Process light children first, then erase their contribution
  for each child c (c != par, c != heavy_child[node]):
    dfs_sack(c, node, false)    ← keep=false → erase after

  // Process heavy child, keep its contribution
  if heavy_child[node] exists:
    dfs_sack(heavy_child[node], node, true)  ← keep=true

  // Add current node and all light-subtree nodes
  add(node, par, +1)              ← add current node
  for each light child c:
    add(c, node, +1)              ← re-add light children's subtrees

  // Compute answer for this node using current freq map
  answer[node] = query(freq_map)

  // If keep=false, erase everything we added
  if not keep:
    add(node, par, -1)
    for each light child c:
      add(c, node, -1)
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Leaf node | Set contains only its own value, answer is immediate |
| All same color | Frequency map has one entry, answer = subtree size |
| Single node tree | Trivial — set = {node\_val[0]} |
| Star graph | Root merges N-1 sets of size 1: O(N log N) total |
| Multiple children same size | Swap logic: only swap if strictly smaller |
| Frequency tie | Track max\_freq and all colors achieving it |

### 5. CODE

```cpp file="Tree/Theory/11_Small_to_Large_Merging_DSU_on_Trees.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/11_Small_to_Large_Merging_DSU_on_Trees.cpp`

### 6. KEY INSIGHT — Why Swapping Sets is Critical

```text
WITHOUT swap (always merge into parent's set):
  Node 0 has 1 element, child 1 has N-1 elements.
  We insert N-1 elements into set of size 1.
  Cost = O(N log N) for just this one merge.
  If tree is a chain: O(N²) total.

WITH swap (merge smaller into larger):
  We swap so larger set becomes the "owner".
  Then insert N-1→1 direction (1 element moved, not N-1).
  Cost = O(1 * log N) = O(log N) for this merge.

The guarantee:
  After each merge, the set that received elements
  has size ≥ 2 × (size it had before merge started).
  So any one element is merged at most log N times.
  Total elements moved ≤ N log N.
  Each move costs O(log N) → total O(N log²N).

This is the "weighted union" idea from DSU,
applied to arbitrary data structures on trees.
```

### 7. DSU ON TREES vs SMALL-TO-LARGE

```text
Metric            Small-to-Large          DSU on Trees (Sack)
──────────────────────────────────────────────────────────────
Time complexity   O(N log²N)              O(N log N)
Implementation    Simpler                 More complex
Data structure    Any (set/map/vector)    Array-based freq map
Memory            O(N) total across sets  O(color_range) array
Online/Offline    Online                  Offline
Flexibility       Higher                  Lower (needs array freq)
Deletion support  Requires rollback       Built-in (add/remove)

Use Small-to-Large when:
  - Need arbitrary data structures (balanced BST, sorted sets)
  - Need online answers
  - Color values are large (need hash maps not arrays)

Use DSU on Trees (Sack) when:
  - Frequency-based queries (most common, count distinct)
  - Color values are bounded (can use array)
  - Need O(N log N) strictly (not O(N log²N))
  - Offline processing is acceptable
```

### 8. VARIANTS

1. CF 600E — Lomsat Gelral (rated \~2100)
   - For each node, find sum of most frequent colors in subtree
   - Classic DSU on trees problem
   - Requires tracking both max frequency AND sum of colors at max freq
2. CF 741D — Arpa's letter-marked tree (rated \~2000)
   - Small-to-large with sets of characters
   - For each node, find if subtree contains all 26 letters

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Not swapping sets before merging | Always swap so node\_set[node] is the larger set |
| Forgetting delete after merging smaller set | Memory leak — always delete and set to nullptr |
| DSU on Trees: forgetting to process heavy child with keep=true | Heavy child's data must PERSIST — it's the inheritance trick |
| DSU on Trees: recomputing max\_freq after removal in O(N) | Maintain a multiset<int> of frequencies for O(log N) max tracking |
| Small-to-Large with unordered\_map: worst case O(N²) | Rehashing can blow up — use map for guaranteed O(N log²N) |
| Not resetting max\_freq\_global=0 after keep=false cleanup | Max freq is invalidated after removal — must recompute or track separately |
| Using color\_set[node]->size() after delete | Set pointer is dangling after delete — never access after freeing |

### 🎤 Interview Q&A

**❓ Why is small-to-large merging O(N log N) moves?**

Look at one element. Each time it is moved, its set is merged into a set that is at least as large, so the new set has at least twice the size of the old one. A size can double at most log₂ N times, so each element moves at most log N times. With `set` or `map` each move costs O(log N), so O(N log² N) in total. Always swap the containers and not copy them; `std::swap` on sets is O(1).

## 🌳 Pattern 12: Virtual Tree (Auxiliary Tree)

12:29 PM

### 1. INTUITION

**Virtual Tree solves problems where:**

You have N nodes in a tree but only K special (marked) nodes matter for the query. K << N.

**The naive approach:** run DP/DFS on the full tree → O(N) per query. If there are Q queries each with K special nodes: O(N × Q) total.

**Virtual Tree reduces this to:**

```text
Build a compressed tree with only:
  - The K special nodes
  - Their pairwise LCAs (at most K-1 additional nodes)
Total virtual tree size = O(K)

Run DP on virtual tree → O(K) per query
Total: O(K log N) per query (log N for LCA computations)
       O(Q × K log N) for all queries
```

**The key insight:**

```text
Any path between two special nodes passes through their LCA.
The LCA is the "meeting point" that must be in the virtual tree.
All other nodes on the path between them carry no information
relevant to the query → compress them into a single edge.

Virtual tree edges represent PATHS in the original tree.
Edge weight in virtual tree = sum/max along that path.
```

**When to recognize Virtual Tree:**

```text
Trigger phrases:
  "K special nodes, K << N, answer query efficiently"
  "for each query, a subset of nodes are marked"
  "minimum cost to connect all marked nodes"
  "tree DP on only the important nodes"
  "Q queries each activating K nodes"
```

### 2. EXAMPLE

```text
Original tree (0-indexed, rooted at 0, n=10):
              0
           /     \
          1       2
         / \     / \
        3   4   5   6
       / \       \
      7   8       9

Special nodes for a query: {3, 5, 9}
(K=3, much smaller than N=10)

─────────────────────────────────────────
Step 1: Sort special nodes by DFS in-time (Euler order)
  in_time: 0→0, 1→1, 3→2, 7→3, 8→4, 4→5, 2→6, 5→7, 9→8, 6→9
  Special nodes by in-time: 3(in=2), 5(in=7), 9(in=8)
  Sorted order: [3, 5, 9]

Step 2: Add pairwise LCAs of consecutive nodes in sorted order
  LCA(3, 5) = 0   ← they diverge at root
  LCA(5, 9) = 5   ← 9 is a child of 5, so 5 is the ancestor of both

  Also add LCA of first and last if root not already included:
  LCA(3, 9) = 0

  Unique nodes needed: {3, 5, 9} ∪ {LCA(3,5), LCA(5,9)}
                     = {3, 5, 9} ∪ {0, 5}
                     = {0, 3, 5, 9}

Step 3: Sort all virtual tree nodes by in-time
  Sorted: 0(in=0), 3(in=2), 5(in=7), 9(in=8)

Step 4: Build virtual tree using stack
  Push 0 onto stack.
  Process 3:
    LCA(3, stack_top=0) = 0 = stack top → 3 is child of 0
    Push 3.
    Stack: [0, 3]
  Process 5:
    LCA(5, stack_top=3) = 0
    0 ≠ 3 → pop 3, add edge (0→3) with weight=dist(0,3)=2
    LCA(5, stack_top=0) = 0 = stack top → 5 is child of 0
    Push 5.
    Stack: [0, 5]
  Process 9:
    LCA(9, stack_top=5) = 5 = stack top → 9 is child of 5
    Push 9.
    Stack: [0, 5, 9]
  Drain stack: add edge (5→9), edge (0→5)

Virtual Tree:
        0
       / \
      3   5
           \
            9

Edge weights (distances in original tree):
  0→3: dist(0,3) = 2
  0→5: dist(0,5) = 2
  5→9: dist(5,9) = 1

─────────────────────────────────────────
Now run tree DP on virtual tree (size=4)
instead of full tree (size=10). O(K) not O(N).
```

### 3. ALGORITHM

#### Prerequisites

```text
1. Build full tree, root at 0
2. Compute: in_time[], depth[], binary lifting table (up[][])
3. These enable: O(1) LCA via Euler tour OR O(log N) LCA via lifting
```

#### Build Virtual Tree

```text
sort special nodes by in_time[]

initialize stack with root (or LCA of all special nodes)

for each special node v in sorted order:
  l = LCA(v, stack.top())

  if l != stack.top():
    // l is ancestor of stack.top() — need to finalize edges
    while stack.size() > 1 AND in_time[stack[second_top]] >= in_time[l]:
      add_virtual_edge(stack[second_top], stack.top())
      stack.pop()

    if stack.top() != l:
      add_virtual_edge(l, stack.top())
      stack.pop()
      stack.push(l)

  stack.push(v)

// Drain remaining stack
while stack.size() > 1:
  add_virtual_edge(stack[second_top], stack.top())
  stack.pop()
```

#### Edge Weight in Virtual Tree

```text
dist(u, v) = depth[u] + depth[v] - 2 * depth[LCA(u,v)]

For weighted trees:
  Precompute dist_from_root[v] = sum of edge weights from root to v
  dist(u, v) = dist_from_root[u] + dist_from_root[v]
               - 2 * dist_from_root[LCA(u,v)]
```

#### Classic DP on Virtual Tree

```text
Problem: minimum cost to connect all K special nodes
         (virtual tree Steiner tree approximation)

dfs_virtual(node):
  if node is leaf in virtual tree AND not special:
    return 0  ← prune (shouldn't be here but guard anyway)

  cost = 0
  for each virtual child c of node:
    child_cost = dfs_virtual(c)
    edge_len   = dist(node, c)

    if c is special OR child_cost > 0:
      cost += child_cost + edge_len  ← must include this edge

  return cost
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| K = 1 | Virtual tree = single node, answer is trivial |
| All special nodes on same root-to-leaf path | Virtual tree is a chain |
| Root is a special node | Root already in virtual tree, no extra LCA needed |
| Duplicate special nodes | Deduplicate before building virtual tree |
| LCA of two nodes = one of them | One is ancestor of other — handle in stack logic |
| K = N | Virtual tree = full tree, no savings |

### 5. CODE

```cpp file="Tree/Theory/12_Virtual_Tree_Auxiliary_Tree.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/12_Virtual_Tree_Auxiliary_Tree.cpp`

### 6. KEY INSIGHT — Why Consecutive LCAs Suffice

```text
Claim: The virtual tree needs ONLY the K special nodes
       AND the LCAs of consecutive special nodes
       when sorted by DFS in-time.

Proof:
  Sort special nodes by in-time: v₁, v₂, ..., vₖ

  Any LCA(vᵢ, vⱼ) for i < j is an ancestor of LCA(vᵢ, vᵢ₊₁)
  OR is equal to one of the consecutive LCAs.

  Why? In DFS order, nodes between vᵢ and vⱼ include vᵢ₊₁.
  LCA(vᵢ, vⱼ) = LCA(LCA(vᵢ, vᵢ₊₁), vⱼ)
               = ancestor of LCA(vᵢ, vᵢ₊₁)

  So ALL non-consecutive LCAs are already ancestors of
  some consecutive LCA → already in virtual tree. ✓

  This means we need at most K-1 extra nodes (consecutive LCAs)
  bringing virtual tree size to at most 2K-1 nodes. ✓
```

### 7. VIRTUAL TREE vs OTHER PATTERNS

```text
Problem type                           Pattern
────────────────────────────────────────────────────────
K special nodes, 1 query               Virtual Tree O(K log N)
Path u→v query with updates            HLD O(log²N)
All pairs distance distribution        Centroid Decomp O(N log N)
Subtree queries                        Euler Tour + BIT O(log N)
LCA of specific pairs                  Binary Lifting O(log N)
Minimum spanning subtree for K nodes   Virtual Tree + Steiner DP

Key differentiator:
  Virtual Tree is used when K varies per query
  AND K << N makes it faster to rebuild small tree
  than to query the full tree each time.
```

### 8. VARIANTS

1. CF 613D — Kingdom and its Cities (rated \~2200)
   - Virtual tree + greedy DP
   - Disconnect special nodes from each other with minimum edge removals
   - Classic virtual tree problem
2. CF 1017E — The Supersonic Missile (rated \~2300)
   - Virtual tree + tree DP
   - For each query, K nodes are activated, run DP on virtual tree

### 9. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Not sorting special nodes by in\_time before building | Virtual tree build REQUIRES in- time sorted order |
| Forgetting to add LCAs of consecutive nodes | Virtual tree without LCAs is incomplete — edges skip levels |
| Not clearing vt\_adj\_clean[] before each query | Stale edges from previous query corrupt current query |
| Stack: popping too aggressively past the LCA | Only pop while depth[second\_top] >= depth[l] — stop AT l |
| Using depth comparison instead of in\_time for sorting | Sort by in\_time, not depth — nodes at same depth need DFS order |
| dp\_min\_connect: including non-special leaf nodes | Check \`is\_special[child] |
| Binary lifting: up[root][0] = root self-loop | Handle up[root][k] carefully — root should not jump above itself |
| Virtual tree root: assuming it's always node 0 | Virtual tree root = lca(special[0], special[K-1]) in sorted order |

### 🎤 Interview Q&A

**❓ What is a virtual tree and why is it small?**

For K marked nodes it contains these nodes and the LCAs of neighbouring marked nodes in DFS order. There are at most K − 1 such LCAs, so at most 2K − 1 nodes, and they contain the LCA of every pair. An edge stands for a path in the original tree. It is built with a stack in O(K log N). If the sum of K over all queries is limited, a tree DP on the virtual trees is fast, although each query would otherwise cost O(N).

## 🌳 Pattern 13: Segment Tree / Fenwick Tree on Trees

12:31 PM

### 1. INTUITION

This pattern is the synthesis of everything — it combines tree flattening techniques (Euler Tour, HLD) with range data structures (Segment Tree, Fenwick Tree/BIT) to answer the hardest class of tree queries.

**The fundamental problem:**

```text
Trees have no natural "order" — you can't apply range DS directly.
Solution: FLATTEN the tree into an array using DFS ordering.
Then apply Segment Tree / BIT on the flat array.

Three flattening strategies:
  1. Euler Tour (in/out times) → subtree queries in O(log N)
  2. HLD decomposition       → path queries in O(log²N)
  3. Both combined           → subtree + path queries together
```

Five core query types and their solutions:

```text
Query Type                     Flattening    Data Structure
──────────────────────────────────────────────────────────
Point update + subtree query   Euler Tour    BIT
Range update + subtree query   Euler Tour    Seg Tree (lazy)
Point update + path query      HLD           BIT
Range update + path query      HLD           Seg Tree (lazy)
Subtree update + path query    HLD + Euler   Seg Tree (lazy)
```

**When to recognize this pattern:**

```text
Trigger phrases:
  "update node v, query sum/max in subtree of u"
  "add value to all nodes on path u→v"
  "query max on path u→v after updates"
  "count inversions in subtree"
  "kth smallest in subtree"
  "range updates on paths + range queries on subtrees"
```

### 2. EXAMPLE

```text
Tree (0-indexed, rooted at 0):
        0(val=3)
       / \
      1(1) 2(4)
     / \     \
   3(1)  4(5)  5(9)

Euler Tour (in/out times):
  DFS order: 0,1,3,4,2,5
  in[] : 0→0, 1→1, 3→2, 4→3, 2→4, 5→5
  out[]: 0→5, 1→3, 3→2, 4→3, 2→5, 5→5

Flat array (by in-time position):
  pos:  0  1  2  3  4  5
  node: 0  1  3  4  2  5
  val:  3  1  1  5  4  9

BIT built on flat array: [3,1,1,5,4,9]

Query: sum of subtree(1)?
  = sum of flat[in[1]..out[1]] = flat[1..3] = 1+1+5 = 7 ✓
  (nodes 1,3,4 have values 1,1,5)

Update: add 2 to node 3
  = BIT point update at position in[3] = 2

─────────────────────────────────────────
HLD flat array (heavy child first):
  subtree_size: 0→6, 1→3, 2→2, 3→1, 4→1, 5→1
  heavy_child:  0→1, 1→4, 2→5, others=-1

  DFS2 (heavy first):
    Visit 0(pos=0), heavy=1
    Visit 1(pos=1), heavy=4
    Visit 4(pos=2), leaf
    Visit 3(pos=3), leaf  ← light child of 1
    Visit 2(pos=4), heavy=5
    Visit 5(pos=5), leaf

  HLD positions:
    0→0, 1→1, 4→2, 3→3, 2→4, 5→5

  Chain heads:
    0,1,4: head=0  (chain: 0→1→4)
    3:     head=3  (chain: 3)
    2,5:   head=2  (chain: 2→5)

Path query: sum on path 3→5
  Path: 3→1→0→2→5

  Step 1: chain_head[3]=3 (depth=0 means head is at depth 2)
          chain_head[5]=2 (depth=0 means head is at depth 1)
          depth[chain_head[3]]=2 > depth[chain_head[5]]=1
          → process chain of 3:
            query [pos[3], pos[3]] = [3,3] → value=1
            jump: 3 → parent[chain_head[3]] = parent[3] = 1

  Step 2: now u=1 (chain_head=0), v=5 (chain_head=2)
          depth[chain_head[5]]=1 > depth[chain_head[u=1]]=0
          → process chain of 5 (and v):
            query [pos[chain_head[5]], pos[5]] = [pos[2],pos[5]] = [4,5]
            → values = 4+9 = 13
            jump: 5 → parent[chain_head[5]] = parent[2] = 0

  Step 3: now u=1 (chain_head=0), v=0 (chain_head=0)
          Same chain! depth[0]<depth[1] → query [pos[0],pos[1]] = [0,1]
          → values = 3+1 = 4

  Total = 1 + 13 + 4 = 18
  Verify: path 3→1→0→2→5 = 1+1+3+4+9 = 18 ✓
```

### 3. ALGORITHM

#### Type 1: Euler Tour + BIT (point update, subtree sum query)

```text
preprocess: compute in[], out[], build BIT with initial values
update(v, delta): BIT.point_update(in[v], delta)
query(v):         BIT.prefix_sum(out[v]) - BIT.prefix_sum(in[v]-1)
```

#### Type 2: Euler Tour + Seg Tree (range update, subtree query)

```text
preprocess: compute in[], out[], build Seg Tree
update_subtree(v, val): Seg.range_update(in[v], out[v], val)
query_subtree(v):       Seg.range_query(in[v], out[v])
```

#### Type 3: HLD + BIT (point update, path sum query)

```text
preprocess: HLD decomposition, build BIT with initial values
update(v, delta): BIT.point_update(in_hld[v], delta)
query_path(u, v):
  while chain_head[u] != chain_head[v]:
    if deeper chain: result += BIT.query(in_hld[chain_head[u]], in_hld[u])
                     u = parent[chain_head[u]]
  result += BIT.query(in_hld[u], in_hld[v])  // same chain
```

#### Type 4: HLD + Seg Tree (range update, path query, subtree query)

```text
preprocess: HLD decomposition, build Seg Tree with lazy prop
update_path(u,v,val): HLD walk, Seg.range_update each chain segment
query_path(u,v):      HLD walk, Seg.range_query each chain segment
update_subtree(v,val): Seg.range_update(in_hld[v], in_hld[v]+sz[v]-1, val)
query_subtree(v):      Seg.range_query(in_hld[v], in_hld[v]+sz[v]-1)
```

### 4. EDGE CASES

| Case | What to check |
|---|---|
| Single node | BIT/Seg of size 1, in[0]=out[0]=0 |
| Update root | Updates all nodes (subtree of root = whole tree) |
| Path of length 0 (u==v) | Same chain, query single position |
| Negative values | BIT works fine, Seg Tree sum works fine |
| Max values | Use long long throughout |
| Edge weight vs node weight | For edges: assign weight to deeper node, exclude LCA in path query |

### 5. CODE

```cpp file="Tree/Theory/13_Segment_Tree_Fenwick_Tree_on_Trees.cpp"
```

> 📁 Runnable file: `DSA Patterns/Tree/Theory/13_Segment_Tree_Fenwick_Tree_on_Trees.cpp`

### 6. KEY INSIGHT — Choosing the Right Combination

```text
Decision tree for picking DS combination:

Is it a subtree query only?
├── Point update + subtree query   → Euler Tour + BIT O(log N)
└── Range update + subtree query   → Euler Tour + Seg Tree O(log N)

Is it a path query only?
├── Point update + path query      → HLD + BIT
O(log²N)
└── Range update + path query      → HLD + Seg Tree O(log²N)

Is it BOTH subtree AND path queries?
└── HLD + Seg Tree                 O(log²N) for both
    (HLD ordering preserves subtree contiguity AND path chains)

Need kth smallest / order statistics?
└── Euler Tour + Merge Sort Tree   O(log³N) query
    Or: Euler Tour + Persistent Seg Tree  O(log N) query

Need offline processing?
└── Euler Tour + offline sort/BIT  O(N log N) total
    (Mo's algorithm on trees)
```

### 7. CRITICAL IMPLEMENTATION DETAILS

```text
1. HLD ordering preserves BOTH chain contiguity AND subtree contiguity:
   Subtree of v = [in_hld[v], in_hld[v] + subtree_sz[v] - 1]
   This is the key property that makes HLD+SegTree handle both
   path AND subtree queries with the SAME data structure.

2. BIT vs Segment Tree choice:
   BIT: simpler, faster constant, O(N) space
        BUT: only point update OR range update (not both)
   Seg:  handles all update types with lazy propagation
        O(4N) space, slightly slower constant

3. Edge weight problems:
   Assign edge (u→v, v is child) weight to node v
   For path query: exclude LCA node's contribution
   In code: final same-chain segment excludes shallower endpoint
   OR: add edge weight to deeper node, query excludes chain_head
       when it equals LCA

4. Merge Sort Tree limitations:
   NO updates after build
   For dynamic kth smallest: use Seg Tree with coordinate compression
   For offline queries: use BIT + offline sweep
```

### 8. VARIANTS

1. **CF 786C** — Till I Collapse (rated ~2100)
   - Seg Tree on HLD for path queries with complex aggregation
   - Requires careful lazy propagation design

2. **CF 840D** — Destiny (rated ~2300)
   - Persistent Segment Tree on Euler Tour
   - Kth smallest in subtree in O(log N) per query

### 9. COMPLETE PATTERN REFERENCE

```text
All 13 patterns and their relationships:

Pattern 1  → Foundation: traversals, adjacency list
Pattern 2  → Tree construction from traversals
Pattern 3  → BST: exploiting sorted property
Pattern 4  → Tree DP: bottom-up subtree aggregation
Pattern 5  → LCA: ancestor queries in O(log N)
Pattern 6  → Diameter: two BFS or Tree DP
Pattern 7  → Re-rooting: two-pass DFS for every-node answers
Pattern 8  → Euler Tour: flatten tree for subtree range DS
Pattern 9  → HLD: flatten paths for path range DS
Pattern 10 → Centroid: divide-and-conquer on paths
Pattern 11 → Small-to-Large: merge subtree data structures
Pattern 12 → Virtual Tree: compress to K important nodes
Pattern 13 → Seg Tree/BIT on Trees: synthesis of 8+9

Dependency graph:
  1 → all others (traversal is always needed)
  5 → 9, 10, 12  (LCA used inside HLD, Centroid, Virtual Tree)
  8 → 13         (Euler Tour is the flattening for BIT/Seg on subtrees)
  9 → 13         (HLD is the flattening for BIT/Seg on paths)
  4 → 12         (Tree DP runs ON the virtual tree)
  6 → 10         (Centroid uses farthest-node ideas)
  7 → 13         (Re-rooting combined with range DS = hardest problems)
```

### 10. COMMON MISTAKES

| Mistake | Fix |
|---|---|
| Using Euler Tour BIT for path queries | Euler Tour only gives contiguous ranges for SUBTREES, not arbitrary paths — use HLD for paths |
| HLD subtree range: `in_hld[v] + subtree_sz[v]` | Correct is `in_hld[v] + subtree_sz[v] - 1` — off-by-one |
| Merge Sort Tree: binary search on values not working for duplicates | Use `upper_bound` for count ≤ val, handle ties correctly |
| Lazy seg tree: pushing down before every internal update/query | Always `push_down` before accessing children — never skip |
| HLD + Seg Tree path query: wrong swap direction | Swap to ensure DEEPER chain head processed first — not shallower |
| BIT 0-indexed externally but 1-indexed internally | Add 1 inside BIT update/query — convert once at BIT boundary |
| Not rebuilding seg/BIT after changing HLD array | Each tree structure (Euler/HLD) needs its OWN separate BIT/Seg |
| Merge Sort Tree updates | Merge Sort Tree is STATIC — for dynamic, use Seg Tree with sorted lists or BIT |

## 🏁 All 13 Core Patterns

```text
✅ Pattern  1: Tree Representations & Traversals
✅ Pattern  2: Tree Construction
✅ Pattern  3: BST Patterns
✅ Pattern  4: Tree DP (Bottom-Up)
✅ Pattern  5: LCA (Naive, Binary Lifting, Tarjan)
✅ Pattern  6: Tree Diameter & Farthest Node
✅ Pattern  7: Rooting & Re-rooting
✅ Pattern  8: Euler Tour / DFS Ordering
✅ Pattern  9: Heavy-Light Decomposition
✅ Pattern 10: Centroid Decomposition
✅ Pattern 11: Small-to-Large Merging (DSU on Trees)
✅ Pattern 12: Virtual Tree (Auxiliary Tree)
✅ Pattern 13: Segment Tree / Fenwick Tree on Trees
```

## ⚡ Cheat Sheet

| Task | Technique | Time |
|---|---|---|
| Subtree sum, height | postorder DFS | O(N) |
| Diameter | two BFS or tree DP | O(N) |
| Answer for every root | rerooting | O(N) |
| LCA, K-th ancestor | binary lifting | O(log N) per query |
| Subtree update / query | Euler tour + BIT | O(log N) |
| Path update / query | HLD + segment tree | O(log² N) |
| Count paths with a property | centroid decomposition | O(N log N) |
| Distinct values per subtree | small-to-large / DSU on tree | O(N log N) moves |
| Queries on K marked nodes | virtual tree | O(K log N) |

> 🔑 Subtree → Euler tour. Path → HLD. All paths → centroid. Every root → rerooting. Few marked nodes → virtual tree.
