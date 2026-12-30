# 📘 Stacks — Complete Theory

> 🎯 After these notes you can use stacks for matching, expression evaluation, iterative DFS and the monotonic-stack family, and explain why these solutions are linear.

> ⚠️ Corrected in this edition: Marking a node as visited when it is popped is correct if the code checks "already visited?" right after the pop. It costs extra stack space, but it does not loop for ever. The infinite loop appears only when that check is missing.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["LIFO"] --> B["Matching brackets"]
  A --> C["Expressions"]
  A --> D["Call stack, iterative DFS"]
  A --> E["Monotonic stack"]
  E --> F["Next greater / smaller"]
  F --> G["Histogram, rain water"]
```

## 🧠 1. What IS a Stack, Really?

At its core, a stack is a linear data structure that follows one ironclad rule:

LIFO — Last In, First Out.

The last element you put in is the first one that comes out. Think of a stack of plates — you always add to the top and always remove from the top. You never reach into the middle.

```text
Push 1 → Push 2 → Push 3 → Pop → Pop

     [3]  ← top
     [2]
     [1]
   ───────
```

This single constraint — LIFO — is what gives stacks their power. It means the most recently seen unresolved thing is always at the top, which naturally models recursion, backtracking, nested structures, and "nearest previous/next" problems.

The stack is not just a data structure. It is the mental model of how computers themselves execute programs — the call stack is literally a stack.

## 🔢 2. Why Does LIFO Matter? The Core Intuition

LIFO captures the concept of "most recent unresolved state."

When you open a parenthesis (, you haven't resolved it yet. If you open another ( before closing the first, the second one must be resolved first. This is exactly LIFO.

```text
String:  ( ( ) ( ) )
Stack:   (         ← push (
         ((        ← push (
         (  )      ← pop  )  matches inner (
         ((        ← push (
         (  )      ← pop  )  matches second (
            )      ← pop  )  matches outer (
         EMPTY     ← valid! ✅
```

Every time you encounter a "closing" event, it must match the most recent "opening" event. That's the stack's superpower.

**This pattern appears in:**

- Matching brackets/parentheses
- Function call management (call stack)
- Undo/redo operations
- Expression evaluation
- Nearest greater/smaller element problems
- Monotonic stack problems

## 📦 3. Stack Implementations in C++

### 🔵 Using std::stack (STL)

```cpp
#include <stack>

stack<int> st;

// Push
st.push(10);
st.push(20);
st.push(30);

// Access top — does NOT remove
int topVal = st.top();   // 30

// Pop — removes top, returns void (NOT the value)
st.pop();                // removes 30

// Check if empty
st.empty();              // false

// Size
st.size();               // 2

// ⚠ NEVER call top() or pop() on empty stack — undefined behavior!
if (!st.empty()) {
    cout << st.top();
    st.pop();
}
```

**Complexity of all operations:**

| Operation | Time | Notes |
|---|---|---|
| push(x) | O(1) amortized | Like vector push\_back |
| pop() | O(1) | Removes top |
| top() | O(1) | Peeks without removing |
| empty() | O(1) | Checks if empty |
| size() | O(1) | Returns count |

### 🔵 Using std::vector as Stack (More Flexible)

In competitive programming, vector is often preferred over stack because you can access any element by index, iterate, and print — things std::stack doesn't support.

```cpp
vector<int> st;

// Push
st.push_back(10);
st.push_back(20);
st.push_back(30);

// Top
st.back();               // 30

// Pop
st.pop_back();           // removes 30

// Empty
st.empty();              // false

// Size
st.size();               // 2

// Access bottom (unlike std::stack!)
st[0];                   // 10 — first pushed element

// Iterate (bottom to top)
for (int x : st)
    cout << x << " ";    // 10 20
```

### 🔵 Implementing Stack from Scratch (Array-based)

Understanding the internals is crucial for interviews.

```cpp
struct Stack {
    int arr[100005];
    int topIdx = -1;

    void push(int x) {
        if (topIdx == 100004) return;  // stack overflow
        arr[++topIdx] = x;
    }

    void pop() {
        if (topIdx == -1) return;      // stack underflow
        topIdx--;
    }

    int top() {
        return arr[topIdx];
    }

    bool empty() {
        return topIdx == -1;
    }

    int size() {
        return topIdx + 1;
    }
};
```

**Key observations:**

- topIdx = -1 means empty — always initialize to -1, not 0
- Push increments THEN writes: arr[++topIdx] = x
- Pop just decrements: topIdx-- (data isn't erased, just made inaccessible)
- Top reads without decrementing: arr[topIdx]

### 🔵 Linked List-based Stack

```cpp
struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

struct Stack {
    Node* topNode = nullptr;
    int sz = 0;

    void push(int x) {
        Node* newNode = new Node(x);
        newNode->next = topNode;
        topNode = newNode;
        sz++;
    }

    void pop() {
        if (!topNode) return;
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
        sz--;
    }

    int top() {
        return topNode->data;
    }

    bool empty() {
        return topNode == nullptr;
    }

    int size() { return sz; }
};
```

**Array vs Linked List stack:**

| Property | Array Stack | Linked List Stack |
|---|---|---|
| Memory | Contiguous (cache friendly) | Scattered (heap) |
| Max size | Fixed (or resizable) | Dynamic |
| Push/Pop | O(1) amortized | O(1) always |
| Memory overhead | Minimal | Extra pointer per node |
| Preferred in CP | ✅ Yes (vector) | ❌ Rarely |

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/01_Stack_Implementations.cpp`

## ⚡ 4. The Call Stack — How Computers Use Stacks

The call stack is the OS-managed stack that tracks active function calls. Every function call pushes a stack frame containing:

- Local variables
- Parameters
- Return address (where to go when function returns)

```cpp file="Stack and Queue/Theory/Stack/11_Call_Stack.cpp"
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/11_Call_Stack.cpp`


Stack overflow happens when recursion is too deep — the call stack runs out of space (typically 1-8 MB). This is why deep recursion (n = 10^5 or more) should be converted to iterative using an explicit stack.

```cpp
// RECURSIVE — may stack overflow for large n
int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

// ITERATIVE with explicit stack — no overflow risk
int factorialIterative(int n) {
    stack<int> st;
    for (int i = 1; i <= n; i++) st.push(i);
    int result = 1;
    while (!st.empty()) {
        result *= st.top();
        st.pop();
    }
    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/02_Recursion_to_Stack.cpp`

## 🧩 5. Balanced Parentheses — The Canonical Stack Problem

**Problem:** Given a string of brackets ()[]{}, determine if it's valid.

**Rules:**

- Every opening bracket must have a matching closing bracket
- They must close in the correct order

```cpp
bool isValid(string s) {
    stack<char> st;

    for (char c : s) {
        // Opening bracket — push onto stack
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        }
        // Closing bracket — must match top of stack
        else {
            if (st.empty()) return false;  // nothing to match

            char top = st.top();
            st.pop();

            if (c == ')' && top != '(') return false;
            if (c == ']' && top != '[') return false;
            if (c == '}' && top != '{') return false;
        }
    }

    return st.empty();  // stack must be empty — all opened brackets closed
}
```

Why stack? Each closing bracket must match the most recent unmatched opening bracket — that's exactly what the top of the stack gives us.

**Edge cases:**

- "]" — closing bracket on empty stack → false
- "([)]" — mismatched order → false
- "" — empty string → true (vacuously valid)
- "(((" — unclosed brackets → stack not empty → false

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/03_Balanced_Parentheses.cpp`

## 🔄 6. Expression Evaluation

Stacks are the backbone of expression evaluation — this is how compilers and calculators work.

### 🔵 Infix, Prefix, Postfix

```text
Infix:   3 + 4 * 2       (what humans write — operators between operands)
Prefix:  + 3 * 4 2       (Polish notation — operators before operands)
Postfix: 3 4 2 * +       (Reverse Polish Notation — operators after operands)
```

Postfix is easiest to evaluate — no parentheses needed, no precedence rules.

### 🔵 Evaluate Postfix Expression

```cpp
int evalPostfix(string expr) {
    stack<int> st;

    // Assume tokens are space-separated
    // "3 4 2 * +" → 3 + (4 * 2) = 11
    istringstream iss(expr);
    string token;

    while (iss >> token) {
        if (isdigit(token[0]) || (token.size() > 1)) {
            st.push(stoi(token));       // operand — push
        } else {
            int b = st.top(); st.pop(); // second operand
            int a = st.top(); st.pop(); // first operand
            // ORDER MATTERS: a op b, not b op a
            if (token == "+") st.push(a + b);
            if (token == "-") st.push(a - b);
            if (token == "*") st.push(a * b);
            if (token == "/") st.push(a / b);
        }
    }

    return st.top();
}
```

### 🔵 Infix to Postfix (Shunting Yard Algorithm)

```cpp
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^')              return 3;
    return 0;
}

string infixToPostfix(string expr) {
    stack<char> ops;
    string output = "";

    for (char c : expr) {
        if (isalnum(c)) {
            output += c;           // operand — goes directly to output
        }
        else if (c == '(') {
            ops.push(c);           // push left paren
        }
        else if (c == ')') {
            // Pop until matching left paren
            while (!ops.empty() && ops.top() != '(') {
                output += ops.top();
                ops.pop();
            }
            ops.pop();             // discard the '('
        }
        else {
            // Operator — pop higher/equal precedence operators first
            while (!ops.empty()
                   && ops.top() != '('
                   && precedence(ops.top()) >= precedence(c)) {
                output += ops.top();
                ops.pop();
            }
            ops.push(c);
        }
    }

    // Pop remaining operators
    while (!ops.empty()) {
        output += ops.top();
        ops.pop();
    }

    return output;
}
// "A+B*C-D" → "ABC*+D-"
```

> ⚠️ Correction: the snippet above pops operators with **equal** precedence for every operator. That is right for + − * /, but `^` is right-associative: 2^3^2 means 2^(3^2). For `^` pop only operators with strictly higher precedence.

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/04_Expression_Evaluation.cpp`

### 🎤 Interview Q&A

**❓ How does the shunting-yard algorithm handle precedence and associativity?**

Operands go directly to the output. Before an operator is pushed, all operators with higher precedence are popped, and those with equal precedence as well if the operator is left-associative. An opening bracket is pushed and acts as a wall, a closing bracket pops until that wall. So 8 − 3 − 2 becomes 8 3 − 2 −, which is (8 − 3) − 2.

## 🌀 7. Monotonic Stack — The Most Powerful Stack Technique

A monotonic stack is a stack that maintains its elements in either strictly increasing or strictly decreasing order from bottom to top.

This is the technique that solves "nearest greater/smaller element" problems in O(n) instead of O(n²).

**Core idea:** As you process each element, pop elements from the stack that can no longer be the answer for future elements. Whatever's left on the stack for each element IS the answer.

### 🔵 Next Greater Element (NGE)

For each element, find the first element to its RIGHT that is greater.

```cpp
vector<int> nextGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);  // -1 if no greater element to right
    stack<int> st;              // stores INDICES (not values)

    for (int i = 0; i < n; i++) {
        // Pop all elements smaller than arr[i]
        // arr[i] is the NGE for all those popped elements
        while (!st.empty() && arr[st.top()] < arr[i]) {
            result[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }

    // Elements still in stack have no NGE → result stays -1
    return result;
}

// arr = [4, 5, 2, 10, 8]
// NGE  = [5, 10, 10, -1, -1]

// Dry run:
// i=0, push 0.   stack: [0]         (arr=[4])
// i=1, arr[1]=5 > arr[0]=4, pop 0 → result[0]=5. push 1. stack: [1]
// i=2, arr[2]=2 < arr[1]=5, push 2. stack: [1,2]
// i=3, arr[3]=10 > arr[2]=2, pop 2 → result[2]=10
//              10 > arr[1]=5,  pop 1 → result[1]=10
//       push 3. stack: [3]
// i=4, arr[4]=8 < arr[3]=10, push 4. stack: [3,4]
// End: indices 3,4 remain → result[3]=-1, result[4]=-1
```

Why O(n)? Each element is pushed exactly once and popped exactly once. Total operations = 2n = O(n).

### 🔵 Previous Greater Element (PGE)

For each element, find the first element to its LEFT that is greater.

```cpp
vector<int> prevGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        // Pop elements that are smaller than or equal to arr[i]
        while (!st.empty() && arr[st.top()] <= arr[i])
            st.pop();

        // Top of stack (if any) is the PGE for arr[i]
        if (!st.empty())
            result[i] = arr[st.top()];

        st.push(i);
    }

    return result;
}
```

### 🔵 Next Smaller Element (NSE)

```cpp
vector<int> nextSmaller(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        // Pop elements GREATER than arr[i]
        while (!st.empty() && arr[st.top()] > arr[i]) {
            result[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }

    return result;
}
```

### 🔵 The Four Variants — Quick Reference

```text
NGE (Next Greater Element):    Monotonic DECREASING stack (pop when arr[i] > top)
NSE (Next Smaller Element):    Monotonic INCREASING stack (pop when arr[i] < top)
PGE (Prev Greater Element):    Monotonic DECREASING stack, result is top before push
PSE (Prev Smaller Element):    Monotonic INCREASING stack, result is top before push
```

**Mental model:** The stack always holds "candidates that haven't found their answer yet." When a new element arrives:

- If it satisfies the condition for the top → pop and record answer
- Otherwise → push (it's still a candidate for future elements)

### 📊 Diagram

➕ What happens to each new element in the "next greater" scan:

```mermaid
flowchart LR
  A["new value x"] --> B{"top < x ?"}
  B -->|"yes"| C["x is the answer for top, pop"]
  C --> B
  B -->|"no"| D["push x"]
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/05_Monotonic_Stack.cpp`

### 🎤 Interview Q&A

**❓ Explain the monotonic stack with "next greater element".**

The stack holds indices whose next greater element is not known yet, and their values are decreasing from bottom to top. When a new value x arrives, every smaller value on top has found its answer, x, so it is popped. Then x is pushed. A popped element can never be needed again. Each index is pushed once and popped at most once, so the time is O(N), although there is a while loop inside. What stays at the end has no greater element. For smaller elements reverse the comparison, and for a circular array scan the indices twice with i % N.

## 🏗️ 8. Largest Rectangle in Histogram — The Classic Hard Problem

This is THE canonical monotonic stack problem. Mastering it unlocks a class of hard problems.

**Problem:** Given heights of bars in a histogram, find the largest rectangle that fits inside.

```text
Heights: [2, 1, 5, 6, 2, 3]

     6
   5 6
   5 6
 2 5 6 2 3
 2 5 6 2 3
1 2 5 6 2 3
─────────────
 2 1 5 6 2 3

Largest rectangle: area = 10 (using bars at index 2 and 3, height 5)
```

**Key insight:** For each bar at index i with height h[i], the largest rectangle using h[i] as the limiting (shortest) bar extends from the first bar to its LEFT that is shorter, to the first bar to its RIGHT that is shorter.

So we need both Previous Smaller Element (PSE) and Next Smaller Element (NSE) for each bar.

```cpp
int largestRectangle(vector<int>& heights) {
    int n = heights.size();
    stack<int> st;
    int maxArea = 0;

    for (int i = 0; i <= n; i++) {
        // Use 0 as sentinel at the end to flush the stack
        int currHeight = (i == n) ? 0 : heights[i];

        while (!st.empty() && heights[st.top()] > currHeight) {
            int height = heights[st.top()];
            st.pop();

            // Width = distance between current PSE and NSE
            int width = st.empty() ? i : i - st.top() - 1;
            maxArea = max(maxArea, height * width);
        }

        st.push(i);
    }

    return maxArea;
}

// Dry run for [2, 1, 5, 6, 2, 3]:
// i=0: push 0.           stack: [0]
// i=1: h[1]=1 < h[0]=2, pop 0 → height=2, width=1(empty after pop? no, empty so width=1). area=2
//       push 1.           stack: [1]
// i=2: push 2.           stack: [1,2]
// i=3: push 3.           stack: [1,2,3]
// i=4: h[4]=2 < h[3]=6, pop 3 → height=6, width=4-2-1=1. area=6
//              h[4]=2 < h[2]=5, pop 2 → height=5, width=4-1-1=2. area=10 ✅
//       push 4.           stack: [1,4]
// i=5: push 5.           stack: [1,4,5]
// i=6 (sentinel 0):
//      pop 5 → height=3, width=6-4-1=1. area=3
//      pop 4 → height=2, width=6-1-1=4. area=8
//      pop 1 → height=1, width=6(empty). area=6
// maxArea = 10 ✅
```

Maximal Rectangle in Binary Matrix reduces directly to this:

```cpp
int maximalRectangle(vector<vector<char>>& matrix) {
    if (matrix.empty()) return 0;
    int rows = matrix.size(), cols = matrix[0].size();
    vector<int> heights(cols, 0);
    int maxArea = 0;

    for (int r = 0; r < rows; r++) {
        // Build histogram heights for this row
        for (int c = 0; c < cols; c++) {
            heights[c] = (matrix[r][c] == '1') ? heights[c] + 1 : 0;
        }
        maxArea = max(maxArea, largestRectangle(heights));
    }

    return maxArea;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/06_Largest_Rectangle.cpp`

### 🎤 Interview Q&A

**❓ Why is a sentinel height of 0 useful in the histogram problem?**

When a bar is popped, the current index is the first smaller bar on the right, and the new top is the first smaller bar on the left. So the width is right − left − 1 and the area is final. Bars still on the stack after the scan have no smaller bar on the right. A sentinel bar of height 0 at the end is smaller than all of them and forces them out, so no second loop is needed. If the stack becomes empty after the pop, the bar extends to the left end and the width is the index itself.

## 🌊 9. Trapping Rain Water — Another Iconic Stack Problem

**Problem:** Given an elevation map (array of heights), compute how much water it can trap after raining.

```text
Heights: [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
Water:       ~   ~   ~ ~ ~   ~       ~
Total = 6 units
```

### 🔵 Stack Approach — O(n) time, O(n) space

```cpp
int trapStack(vector<int>& height) {
    int n = height.size();
    stack<int> st;  // monotonic decreasing stack of indices
    int water = 0;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && height[i] > height[st.top()]) {
            int bottom = st.top(); st.pop();  // the "valley" floor

            if (st.empty()) break;  // no left wall

            int left = st.top();    // left wall
            int right = i;          // right wall

            int width = right - left - 1;
            int boundedHeight = min(height[left], height[right]) - height[bottom];
            water += width * boundedHeight;
        }
        st.push(i);
    }

    return water;
}
```

### 🔵 Two-Pointer Approach — O(n) time, O(1) space (Better)

```cpp
int trapTwoPointer(vector<int>& height) {
    int lo = 0, hi = (int)height.size() - 1;
    int leftMax = 0, rightMax = 0;
    int water = 0;

    while (lo <= hi) {
        if (height[lo] <= height[hi]) {
            if (height[lo] >= leftMax)
                leftMax = height[lo];
            else
                water += leftMax - height[lo];
            lo++;
        } else {
            if (height[hi] >= rightMax)
                rightMax = height[hi];
            else
                water += rightMax - height[hi];
            hi--;
        }
    }

    return water;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/07_Trapping_Rain_Water.cpp`

## 📐 10. Min Stack — Design Problem

**Problem:** Design a stack that supports push, pop, top, and getMin all in O(1) time and O(1) extra space per element.

### 🔵 Approach 1 — Two stacks

```cpp
struct MinStack {
    stack<int> main;   // regular stack
    stack<int> minSt;  // tracks minimum at each level

    void push(int val) {
        main.push(val);
        if (minSt.empty() || val <= minSt.top())
            minSt.push(val);  // new minimum (or tie)
        else
            minSt.push(minSt.top());  // current min persists
    }

    void pop() {
        main.pop();
        minSt.pop();
    }

    int top() { return main.top(); }

    int getMin() { return minSt.top(); }
};
```

### 🔵 Approach 2 — Encode min in values (O(1) space)

```cpp
struct MinStack {
    stack<long long> st;
    long long minVal;

    void push(int val) {
        if (st.empty()) {
            st.push(0LL);
            minVal = val;
        } else {
            // Store (val - minVal): if negative, val is new minimum
            st.push((long long)val - minVal);
            if (val < minVal) minVal = val;
        }
    }

    void pop() {
        long long top = st.top(); st.pop();
        // If top < 0, it means the popped element WAS the min
        // Restore previous min: minVal = minVal - top
        if (top < 0) minVal = minVal - top;
    }

    int top() {
        long long top = st.top();
        // If top < 0, current top IS the minVal
        return top < 0 ? (int)minVal : (int)(top + minVal);
    }

    int getMin() { return (int)minVal; }
};
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/08_Min_Stack.cpp`

### 🎤 Interview Q&A

**❓ How can a min stack work with O(1) extra space?**

Store the difference between each value and the minimum before it was pushed. If the difference is negative, the pushed value is the new minimum. When such an entry is popped, the previous minimum is restored as min − difference. The real top is min when the entry is negative and min + difference otherwise. The differences may exceed the int range, so they need long long. In an interview I present the two-stack version first, since it is easier to read, and mention the encoded one as an optimisation.

## 🔁 11. Stack for DFS — Iterative Graph/Tree Traversal

Any recursive DFS can be converted to iterative using an explicit stack. This avoids call stack overflow for large inputs.

### 🔵 Iterative DFS on Graph

```cpp
void dfsIterative(vector<vector<int>>& adj, int start, int n) {
    vector<bool> visited(n, false);
    stack<int> st;

    st.push(start);
    visited[start] = true;

    while (!st.empty()) {
        int node = st.top(); st.pop();
        cout << node << " ";  // process node

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                st.push(neighbor);
            }
        }
    }
}
```

> ⚠️ Iterative DFS visits nodes in different order than recursive DFS because of how the stack processes neighbors. For the same adjacency list order, iterative DFS reverses the neighbor visit order relative to recursive DFS.

### 🔵 Iterative Binary Tree Inorder Traversal

```cpp
vector<int> inorder(TreeNode* root) {
    vector<int> result;
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != nullptr || !st.empty()) {
        // Go as far left as possible
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }

        // Process node
        curr = st.top(); st.pop();
        result.push_back(curr->val);

        // Move to right subtree
        curr = curr->right;
    }

    return result;
}
```

### 🔵 Iterative Binary Tree Preorder Traversal

```cpp
vector<int> preorder(TreeNode* root) {
    vector<int> result;
    if (!root) return result;
    stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        result.push_back(node->val);  // process BEFORE children

        // Push right first so left is processed first (LIFO)
        if (node->right) st.push(node->right);
        if (node->left)  st.push(node->left);
    }

    return result;
}
```

### 🔵 Iterative Binary Tree Postorder Traversal

```cpp
vector<int> postorder(TreeNode* root) {
    vector<int> result;
    if (!root) return result;
    stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        result.push_back(node->val);

        // Push left first, right second
        if (node->left)  st.push(node->left);
        if (node->right) st.push(node->right);
    }

    reverse(result.begin(), result.end());  // reverse gives postorder
    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/09_Iterative_DFS_and_Tree_Traversals.cpp`

## 🧮 12. Stack Problems — Classic Catalog

### 🔵 Daily Temperatures

For each day, find how many days until a warmer day.

```cpp
vector<int> dailyTemperatures(vector<int>& temp) {
    int n = temp.size();
    vector<int> result(n, 0);
    stack<int> st;  // indices

    for (int i = 0; i < n; i++) {
        while (!st.empty() && temp[i] > temp[st.top()]) {
            int idx = st.top(); st.pop();
            result[idx] = i - idx;  // days until warmer
        }
        st.push(i);
    }

    return result;
}
// temp = [73, 74, 75, 71, 69, 72, 76, 73]
// res  = [1,   1,  4,  2,  1,  1,  0,  0]
```

### 🔵 Remove K Digits to Get Smallest Number

```cpp
string removeKdigits(string num, int k) {
    stack<char> st;

    for (char c : num) {
        // If current digit is smaller than top, pop (remove larger digit)
        while (k > 0 && !st.empty() && st.top() > c) {
            st.pop();
            k--;
        }
        st.push(c);
    }

    // If still have removals left, remove from end (largest remaining)
    while (k > 0) {
        st.pop();
        k--;
    }

    // Build result from stack (bottom to top)
    string result = "";
    while (!st.empty()) {
        result += st.top();
        st.pop();
    }
    reverse(result.begin(), result.end());

    // Remove leading zeros
    int start = 0;
    while (start < (int)result.size() - 1 && result[start] == '0')
        start++;

    return result.substr(start);
}
// "1432219", k=3 → "1219"
```

### 🔵 Asteroid Collision

```cpp
vector<int> asteroidCollision(vector<int>& asteroids) {
    stack<int> st;

    for (int a : asteroids) {
        bool destroyed = false;

        // Collision: positive asteroid on stack, negative incoming
        while (!st.empty() && a < 0 && st.top() > 0) {
            if (st.top() < -a) {
                st.pop();   // stack asteroid destroyed, continue
                continue;
            } else if (st.top() == -a) {
                st.pop();   // both destroyed
            }
            // st.top() > -a → incoming asteroid destroyed
            destroyed = true;
            break;
        }

        if (!destroyed) st.push(a);
    }

    vector<int> result;
    while (!st.empty()) {
        result.push_back(st.top());
        st.pop();
    }
    reverse(result.begin(), result.end());
    return result;
}
// [5, 10, -5] → [5, 10]  (10 survives, destroys -5)
// [8, -8]     → []        (both destroy each other)
// [-2, -1, 1, 2] → [-2,-1,1,2] (no collision — left-moving never hit right-moving)
```

### 🔵 Score of Parentheses

```cpp
int scoreOfParentheses(string s) {
    stack<int> st;
    st.push(0);  // current score at this level

    for (char c : s) {
        if (c == '(') {
            st.push(0);  // start new level
        } else {
            int inner = st.top(); st.pop();
            int outer = st.top(); st.pop();
            st.push(outer + max(2 * inner, 1));
            // "()" → max(2*0, 1) = 1
            // "(X)" → max(2*X, 1) = 2*X  (for non-empty X)
        }
    }

    return st.top();
}
// "()" → 1
// "(())" → 2
// "()()" → 2
// "(()(()))" → 6
```

### 🔵 Stock Span Problem

For each day, find how many consecutive days before it had a price ≤ today.

```cpp
vector<int> stockSpan(vector<int>& prices) {
    int n = prices.size();
    vector<int> span(n);
    stack<int> st;  // indices

    for (int i = 0; i < n; i++) {
        // Pop all days with price ≤ prices[i]
        while (!st.empty() && prices[st.top()] <= prices[i])
            st.pop();

        // Span = distance from previous greater price day (or beginning)
        span[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    return span;
}
// prices = [100, 80, 60, 70, 60, 75, 85]
// span   = [1,   1,  1,  2,  1,  4,  6]
```

### 🔵 Decode String

```cpp
string decodeString(string s) {
    stack<int> countSt;
    stack<string> strSt;
    string curr = "";
    int k = 0;

    for (char c : s) {
        if (isdigit(c)) {
            k = k * 10 + (c - '0');  // multi-digit numbers
        } else if (c == '[') {
            countSt.push(k);   // save current count
            strSt.push(curr);  // save current string
            k = 0;
            curr = "";
        } else if (c == ']') {
            int times = countSt.top(); countSt.pop();
            string prev = strSt.top(); strSt.pop();
            string repeated = "";
            for (int i = 0; i < times; i++) repeated += curr;
            curr = prev + repeated;
        } else {
            curr += c;
        }
    }

    return curr;
}
// "3[a2[c]]" → "accaccacc"
// "2[abc]3[cd]ef" → "abcabccdcdcdef"
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Stack/10_Classic_Stack_Problems.cpp`

## 🔴 13. Edge Cases and Common Pitfalls

🔴 Calling top() or pop() on empty stack: This is undefined behavior. Always guard with !st.empty().

```cpp
// DANGEROUS:
int val = st.top();  // crash if st is empty

// SAFE:
if (!st.empty()) {
    int val = st.top();
    st.pop();
}
```

🔴 std::stack::pop() doesn't return the value: Unlike some languages, C++ pop() is void. You must call top() first, THEN pop().

```cpp
// WRONG — pop() returns void, not the value:
int val = st.pop();  // compile error!

// CORRECT:
int val = st.top();
st.pop();
```

🔴 Forgetting to push the index (not the value) for monotonic stack problems: Most monotonic stack problems require the index so you can compute distances/widths.

```cpp
// WRONG for NGE:
while (!st.empty() && st.top() < arr[i])
    st.pop();  // lost the index!

// CORRECT:
while (!st.empty() && arr[st.top()] < arr[i]) {
    result[st.top()] = arr[i];  // use index to write result
    st.pop();
}
st.push(i);  // push index, not value
```

🔴 Off-by-one in width calculation for histogram: When computing width between two popped elements:

- Left boundary (exclusive): st.top() after popping
- Right boundary (exclusive): current index i
- Width: i - st.top() - 1 — not i - st.top()

🔴 Stack not empty after processing — remaining elements: After iterating, elements still in the stack have no valid right boundary (NGE/NSE). Their result is typically -1 or 0. Don't forget to handle them.

```cpp
// Handle remaining elements (no NGE exists)
while (!st.empty()) {
    result[st.top()] = -1;
    st.pop();
}
```

🔴 Infinite loop in iterative DFS: If you mark visited after popping (not before pushing), the same node can be pushed multiple times, causing incorrect behavior or infinite loops.

```cpp
// WRONG — node can be pushed multiple times:
while (!st.empty()) {
    int node = st.top(); st.pop();
    if (visited[node]) continue;
    visited[node] = true;  // too late

// CORRECT — mark before pushing:
if (!visited[neighbor]) {
    visited[neighbor] = true;  // mark when pushing
    st.push(neighbor);
}
```

## 📐 14. Space and Time Complexity Summary

| Problem | Time | Space | Technique |
|---|---|---|---|
| Balanced parentheses | O(n) | O(n) | Basic stack |
| Evaluate postfix | O(n) | O(n) | Operand stack |
| Infix to postfix | O(n) | O(n) | Operator stack |
| Next Greater Element | O(n) | O(n) | Monotonic decreasing |
| Largest Rectangle | O(n) | O(n) | Monotonic increasing |
| Trapping Rain Water | O(n) | O(n) | Monotonic / Two pointer |
| Min Stack getMin | O(1) | O(n) | Auxiliary min stack |
| Daily Temperatures | O(n) | O(n) | Monotonic decreasing |
| Stock Span | O(n) | O(n) | Monotonic decreasing |
| Iterative DFS | O(V+E) | O(V) | Explicit stack |

## 🎓 15. The Questions You Should Answer Cold

**❓ Why use a stack for balancing parentheses and not just a counter?**

A counter works for single bracket type (). For multiple types ()[]{}, you need to know WHICH type to match — the counter can't store that. The stack stores the exact opening bracket, enabling type-specific matching.

**❓ What makes a stack "monotonic" and why does it help?**

A monotonic stack maintains elements in sorted order (increasing or decreasing). When a new element violates the order, we pop — and those pops give us the "next greater/smaller" answers. Each element is pushed and popped at most once, giving O(n) total.

**❓ When should you push the index vs the value onto the stack?**

Push the index when you need to compute distances, widths, or write answers at specific positions. Push the value only when you only care about comparisons and not positions.

**❓ What's the difference between iterative DFS using a stack and BFS using a queue?**

Stack gives LIFO — goes deep first (depth-first). Queue gives FIFO — explores level by level (breadth-first). Both visit all nodes in O(V+E), but the ORDER differs and stack finds deeper paths first while queue finds shortest paths in unweighted graphs.

**❓ How do you convert any recursion to iteration using a stack?**

The call stack implicitly stores (function state, return address, local variables). Replace each with an explicit stack frame: push state before "recursive call," pop and resume when the "call returns." The stack stores everything the call stack would have stored.

**❓ Why does the largest rectangle in histogram algorithm work in O(n)?**

Each bar is pushed onto the stack exactly once and popped at most once. Total push + pop operations = 2n = O(n). When we pop a bar, we've found its exact left and right boundaries (the bars that are shorter than it on each side).

## 🏁 Summary — The Core Mental Model

A stack is a named, LIFO-ordered container whose top always holds the most recent unresolved item. This property maps perfectly to three classes of problems:

1. Nesting and matching — brackets, function calls, nested structures. Every closing event must match the most recently opened event.
2. "Look back" problems — for each element, find the nearest previous element satisfying some condition. The stack holds candidates that haven't found their match yet.
3. "Look forward" problems — for each element, find the nearest next element satisfying some condition. Process left-to-right; when a new element satisfies the condition for the top, pop and record.

**The power hierarchy:**

- Basic stack → O(n) balanced matching, expression evaluation
- Monotonic stack → O(n) nearest greater/smaller elements (replacing O(n²) brute force)
- Monotonic stack + width calculation → O(n) area problems (histogram, rain water)
- Explicit stack replacing recursion → O(V+E) iterative DFS without stack overflow risk

Everything in stack theory — from the elegance of n & (n-1) removing a bracket pair, to the magic of monotonic stack popping, to the power of encoding recursive state explicitly — flows from one fact: the most recently seen unresolved thing is always the most relevant thing, and a stack keeps it exactly one operation away. 🚀

## ⚡ Cheat Sheet

| Problem | Stack stores | Pop when |
|---|---|---|
| Brackets | opening brackets | a matching closing one comes |
| Next greater | indices, values decreasing | the new value is larger |
| Next smaller | indices, values increasing | the new value is smaller |
| Histogram | indices, heights increasing | the new bar is lower |
| Postfix evaluation | operands | an operator comes |
| Remove K digits | digits, increasing | the new digit is smaller and K > 0 |

> 🔑 Check `empty()` before `top()`. Store indices when you need widths or distances.
