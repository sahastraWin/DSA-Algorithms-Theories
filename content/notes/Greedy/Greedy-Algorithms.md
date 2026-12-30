# 📘 Greedy Algorithms — Algorithms and Programs

> 🎯 After these notes you can code 17 greedy algorithms and give the reason why each greedy choice is safe.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Greedy"] --> B["Classical: 1-3"]
  A --> C["MST and paths: 4-7"]
  A --> D["CP specific: 8-11"]
  A --> E["Advanced: 12-15"]
  A --> F["Optimisation: 16-17"]
```

## 🟡 CLASSICAL GREEDY

### 1. Activity Selection

**Theory:** Given n activities with start and end times, select the maximum number of non-overlapping activities. Greedy choice: always pick the activity that finishes earliest — it leaves maximum room for future activities. Sort by end time, greedily pick if start ≥ last end.

**Why greedy works:** The activity finishing earliest can never be a worse choice than any other — replacing it with a later-finishing activity can only reduce future options.

```cpp
// Sort by end time
sort(acts.begin(), acts.end(), [](auto& a, auto& b){ return a.second < b.second; });
int cnt = 0, lastEnd = -1;
for(auto& [s, e] : acts) {
    if(s >= lastEnd) { cnt++; lastEnd = e; } // non-overlapping
}
```

> 🧠 Variation: Weighted activity selection (maximize total weight, not count) → requires DP, not greedy!

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/01_ActivitySelection.cpp`

```cpp file="Greedy/Exercises/01_ActivitySelection.cpp"
```

### 2. Fractional Knapsack

**Theory:** Fill a knapsack of capacity W by taking fractions of items to maximize value. Greedy: sort by value/weight ratio descending, take as much of the best ratio item as fits, then next, etc. Greedy works here because you can take fractions — 0/1 Knapsack requires DP.

```cpp
struct Item { double val, wt; };
sort(items.begin(), items.end(), [](Item& a, Item& b){
    return a.val/a.wt > b.val/b.wt; // sort by ratio
});
double totalVal = 0, rem = W;
for(auto& [v, w] : items) {
    if(rem <= 0) break;
    double take = min(w, rem);
    totalVal += take * (v/w);
    rem -= take;
}
```

| Case | Time | Space |
|---|---|---|
| All | O(n log n) | O(1) |

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/02_FractionalKnapsack.cpp`

```cpp file="Greedy/Exercises/02_FractionalKnapsack.cpp"
```

### 3. Huffman Coding 🔥

**Theory:** Build an optimal prefix-free binary encoding for data compression. Characters with higher frequency get shorter codes. Build a min-heap of frequency nodes. Repeatedly extract two minimums, merge them into a parent node with combined frequency, reinsert. Final tree = Huffman tree. Left edge = 0, right = 1.

**Why greedy works:** Huffman's algorithm produces optimal prefix codes — proven by exchange argument. Merging two smallest frequencies minimizes weighted path length.

```cpp
// Min-heap of (freq, node)
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
for(auto& [ch, freq] : freqMap) pq.push({freq, nodeId++});

while(pq.size() > 1) {
    auto [f1, l] = pq.top(); pq.pop();
    auto [f2, r] = pq.top(); pq.pop();
    // create parent with freq f1+f2, children l and r
    pq.push({f1+f2, newNode(l, r)});
}
// DFS tree to assign codes: go left → append '0', go right → append '1'
```

| Case | Time | Space |
|---|---|---|
| All | O(n log n) | O(n) |

> 💡 Huffman gives optimal compression for symbol-by-symbol coding. Used in ZIP, JPEG, MP3.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/03_HuffmanCoding.cpp`

```cpp file="Greedy/Exercises/03_HuffmanCoding.cpp"
```

#### 🎤 Interview Q&A

**❓ Why is Huffman coding optimal, and what does prefix-free mean?**

Prefix-free means that no code word is the beginning of another, so a bit stream can be decoded without separators. Every such code is a binary tree with symbols at the leaves. The cost is the sum of frequency times depth. In an optimal tree the two rarest symbols can be placed as siblings at the deepest level, since swapping a rarer symbol down never increases the cost. Merging them into one node with the sum of their frequencies gives a smaller problem of the same type, so repeating the step is optimal. With a heap the time is O(N log N).

## 🟠 GRAPH — MST

### 4. Kruskal's Algorithm

**Theory:** Build MST by sorting all edges by weight. Add edge if it connects two different components (checked via DSU). Skip if it creates a cycle (same component). O(E log E). Best for sparse graphs.

```cpp
sort(edges.begin(), edges.end()); // sort by weight
DSU dsu(n);
int mstCost = 0;
for(auto& [w, u, v] : edges) {
    if(dsu.find(u) != dsu.find(v)) {
        dsu.unite(u, v);
        mstCost += w;
    }
}
```

DSU with path compression + union by rank:

```cpp
struct DSU {
    vector<int> par, rank_;
    DSU(int n): par(n), rank_(n,0) {
iota(par.begin(),par.end(),0); }
    int find(int x){ return par[x]==x ? x : par[x]=find(par[x]); }
    void unite(int a, int b){
        a=find(a); b=find(b);
        if(rank_[a]<rank_[b]) swap(a,b);
        par[b]=a; if(rank_[a]==rank_[b]) rank_[a]++;
    }
};
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/04_KruskalMST.cpp`

```cpp file="Greedy/Exercises/04_KruskalMST.cpp"
```

### 5. Prim's Algorithm

**Theory:** Grow MST from a single node. Maintain a min-heap of edges crossing the cut (visited vs unvisited). Always pick cheapest crossing edge, add its endpoint. O(E log V). Best for dense graphs.

```cpp
vector<bool> inMST(n, false);
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
pq.push({0, 0}); int mstCost = 0;
while(!pq.empty()) {
    auto [w, u] = pq.top(); pq.pop();
    if(inMST[u]) continue;
    inMST[u] = true; mstCost += w;
    for(auto [v, wt] : adj[u])
        if(!inMST[v]) pq.push({wt, v});
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/05_PrimsMST.cpp`

```cpp file="Greedy/Exercises/05_PrimsMST.cpp"
```

### 6. Borůvka's Algorithm

**Theory:** Parallel/batch MST algorithm. Each component simultaneously finds its cheapest outgoing edge. Add all those edges (merging components). Repeat until one component. O(E log V). Naturally parallelizable — used in distributed systems and graph processing frameworks.

```cpp
DSU dsu(n); int mstCost = 0;
for(int phase = 0; phase < log2(n); phase++) {
    vector<pair<int,int>> cheapest(n, {INT_MAX, -1}); // {weight, edge_idx}
    for(auto& [w, u, v] : edges) {
        int pu = dsu.find(u), pv = dsu.find(v);
        if(pu == pv) continue;
        if(w < cheapest[pu].first) cheapest[pu] = {w, edge_idx};
        if(w < cheapest[pv].first) cheapest[pv] = {w, edge_idx};
    }
    for(int c = 0; c < n; c++)
        if(cheapest[c].second != -1) {
            auto [w,u,v] = edges[cheapest[c].second];
            if(dsu.find(u)!=dsu.find(v)){ dsu.unite(u,v);
mstCost+=w; }
        }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/07_BoruvkaMST.cpp`

```cpp file="Greedy/Exercises/07_BoruvkaMST.cpp"
```

#### 🎤 Interview Q&A

**❓ Compare Kruskal, Prim and Borůvka.**

All three rely on the cut property: the cheapest edge leaving a component is safe. Kruskal sorts all edges and joins components with a DSU, O(E log E), and is best for sparse graphs or an edge list. Prim grows one tree with a heap, O(E log V), and with a plain array O(V²), which is best for dense graphs. Borůvka lets every component choose its cheapest outgoing edge in each round, so the number of components at least halves and there are O(log V) rounds. It is easy to run in parallel and useful when edges are implicit, as in XOR MST. Ties need a fixed order to avoid cycles.

## 🔵 GRAPH — PATHS

### 7. Dijkstra's Algorithm

**Theory:** Single-source shortest path for non-negative weight graphs. Greedy: always relax the unvisited node with smallest tentative distance (min-heap). Guaranteed optimal because no negative edges can "improve" an already-settled node.

```cpp
vector<int> dist(n, INT_MAX);
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
dist[src]=0; pq.push({0,src});
while(!pq.empty()){
    auto[d,u]=pq.top(); pq.pop();
    if(d>dist[u]) continue;
    for(auto[v,w]:adj[u])
        if(dist[u]+w<dist[v]){ dist[v]=dist[u]+w;
pq.push({dist[v],v}); }
}
```

> ⚠️ Fails with negative edges → use Bellman-Ford instead.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/06_DijkstraShortestPath.cpp`

```cpp file="Greedy/Exercises/06_DijkstraShortestPath.cpp"
```

## 🟢 CP SPECIFIC

### 8. Job Sequencing with Deadlines

**Theory:** Given jobs with deadlines and profits, select jobs to maximize total profit where each job takes 1 unit of time and must be done before its deadline. Greedy: sort by profit descending, schedule each job at the latest available slot before its deadline (use DSU to find next free slot efficiently).

```cpp
sort(jobs.begin(), jobs.end(), [](auto& a, auto& b){ return a.profit > b.profit; });
int maxDeadline = *max_element(deadlines);
DSU dsu(maxDeadline+1); // dsu.find(d) = next free slot ≤ d

int totalProfit = 0, cnt = 0;
for(auto& [deadline, profit] : jobs) {
    int slot = dsu.find(deadline); // latest free slot
    if(slot > 0) {
        dsu.unite(slot, slot-1); // mark slot as used
        totalProfit += profit; cnt++;
    }
}
```

**Simple O(n²) version:**

```cpp
vector<int> slot(maxD+1, -1);
for(auto& [d, p] : jobs) // sorted by profit desc
    for(int s = d; s >= 1; s--)
        if(slot[s]==-1){ slot[s]=jobId; break; }
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/08_JobSequencing.cpp`

```cpp file="Greedy/Exercises/08_JobSequencing.cpp"
```

### 9. Gas Station Problem

**Theory:** N gas stations in a circle. Each station gives gas[i] fuel, costs cost[i] to travel to next. Find starting station to complete the full circuit, or return -1. Key insight: if total gas ≥ total cost, a solution always exists. Greedy: track running surplus — when it goes negative, the starting station must be after the current one.

```cpp
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int total = 0, tank = 0, start = 0;
    for(int i = 0; i < gas.size(); i++) {
        int gain = gas[i] - cost[i];
        total += gain;
        tank  += gain;
        if(tank < 0) { start = i+1; tank = 0; } // can't start from start..i
    }
    return total >= 0 ? start : -1;
}
```

> 🧠 Why it works: if we fail at station i starting from start, every station between start and i is also invalid as a starting point (they'd run out even sooner). So jump to i+1.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/09_GasStation.cpp`

```cpp file="Greedy/Exercises/09_GasStation.cpp"
```

### 10. Optimal Merge Pattern

**Theory:** Given n sorted files of different sizes, merge them two at a time. Cost of merging = sum of sizes. Minimize total merge cost. Greedy: always merge the two smallest files first (exactly like Huffman coding but on file sizes). Use min-heap.

```cpp
priority_queue<int, vector<int>, greater<int>> pq;
for(int s : sizes) pq.push(s);
long long totalCost = 0;
while(pq.size() > 1) {
    int a = pq.top(); pq.pop();
    int b = pq.top(); pq.pop();
    totalCost += a + b;
    pq.push(a + b);
}
```

> 💡 This is exactly Huffman's algorithm applied to file merging. Optimal by the same exchange argument.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/10_OptimalMergePattern.cpp`

```cpp file="Greedy/Exercises/10_OptimalMergePattern.cpp"
```

### 11. Egyptian Fractions

**Theory:** Represent any fraction p/q as a sum of distinct unit fractions (1/n). Greedy: at each step, take the largest unit fraction ≤ remaining fraction (ceiling of q/p). Subtract it, repeat. Always terminates because numerator strictly decreases each step.

```cpp
void egyptianFrac(int p, int q) {
    if(p == 0) return;
    if(q % p == 0) { cout << "1/" << q/p; return; } // p divides q
    if(p % q == 0) { cout << p/q; p %= q; if(p) egyptianFrac(p,q); return; }
    // Take ceiling of q/p as denominator of unit fraction
    int denom = q/p + 1;
    cout << "1/" << denom << " + ";
    egyptianFrac(p*(long long)denom - q, q*(long long)denom);
// new fraction
}
// e.g. 6/14 = 1/3 + 1/11 + 1/231
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/11_EgyptianFractions.cpp`

```cpp file="Greedy/Exercises/11_EgyptianFractions.cpp"
```

## 🔴 ADVANCED CP

### 12. Matroid Intersection

**Theory:** A matroid is a set system (S, I) satisfying exchange property — the theoretical foundation that tells us when greedy gives optimal solution. A greedy algorithm is optimal if and only if the problem can be modeled as maximizing a weight function over the independent sets of a matroid.

**Common matroids:**

- 🔵 Graphic Matroid: Independent sets = acyclic edge sets of a graph (→ Kruskal works!)
- 🟢 Uniform Matroid: Any set of size ≤ k (→ Activity selection works!)
- 🟡 Partition Matroid: At most kᵢ elements from each group
- 🔴 Linear Matroid: Linearly independent vectors Matroid Intersection: Find max weight set that is independent in two different matroids simultaneously. Solved in O(r² · |S|) using augmenting paths on an exchange graph. Used for: bipartite matching, arborescences, colorful spanning trees.

```text
Matroid Intersection Algorithm:
1. Build exchange graph D(M1, M2, I):
   - For x ∈ I, y ∉ I: add edge x→y if (I-x+y) ∈ M1
   - For x ∈ I, y ∉ I: add edge y→x if (I-x+y) ∈ M2
2. Find augmenting path from X1 to X2
   (X1 = elements addable to I in M1, X2 = elements addable to I in M2)
3. Augment along path (symmetric difference)
4. Repeat until no augmenting path
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/12_MatroidGreedy.cpp`

```cpp file="Greedy/Exercises/12_MatroidGreedy.cpp"
```

### 13. Rearrange String (No Two Adjacent Same)

**Theory:** Rearrange a string so no two adjacent characters are identical. Greedy: always place the most frequent remaining character that is different from the previous one. Use max-heap by frequency. If max frequency > (n+1)/2, impossible.

```cpp
string rearrangeString(string s) {
    int freq[26]={};
    for(char c:s) freq[c-'a']++;
    priority_queue<pair<int,char>> pq;
    for(int i=0;i<26;i++) if(freq[i]) pq.push({freq[i],'a'+i});
    string res="";
    while(pq.size()>1){
        auto[f1,c1]=pq.top(); pq.pop();
        auto[f2,c2]=pq.top(); pq.pop();
        res+=c1; res+=c2;
        if(f1-1) pq.push({f1-1,c1});
        if(f2-1) pq.push({f2-1,c2});
    }
    if(!pq.empty()){
        if(pq.top().first>1) return ""; // impossible
        res+=pq.top().second;
    }
    return res;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/13_RearrangeString.cpp`

```cpp file="Greedy/Exercises/13_RearrangeString.cpp"
```

#### 🎤 Interview Q&A

**❓ When can a string be rearranged so that no two equal characters are adjacent?**

Exactly when the most frequent character appears at most (N + 1) / 2 times. If it appears more often, there are not enough other characters to separate its copies. If the condition holds, a construction exists: place the most frequent character at even positions 0, 2, 4 and so on, then fill the remaining even and odd positions with the others. The heap version always takes the most frequent character that is different from the last one, in O(N log 26).

### 14. Police and Thieves (Two Pointers Greedy)

**Theory:** Given police and thieves on a line, each police can catch a thief within distance k. Maximize number of catches. Greedy with two pointers: match the leftmost unmatched police with the leftmost catchable thief. If gap > k, advance the pointer that is lagging.

```cpp
int policeThieves(vector<char>& arr, int k) {
    vector<int> police, thieves;
    for(int i=0;i<arr.size();i++){
        if(arr[i]=='P') police.push_back(i);
        else thieves.push_back(i);
    }
    int cnt=0, p=0, t=0;
    while(p<police.size() && t<thieves.size()){
        if(abs(police[p]-thieves[t]) <= k){ cnt++; p++; t++; }
        else if(police[p] < thieves[t]) p++; // police too far left
        else t++; // thief too far left
    }
    return cnt;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/14_PoliceAndThieves.cpp`

```cpp file="Greedy/Exercises/14_PoliceAndThieves.cpp"
```

### 15. Smallest Number (Digit Construction)

**Theory:** Construct the smallest number of exactly n digits whose digit sum equals s. Greedy: fill from the rightmost digit first — assign as large a digit as possible (min of 9 and remaining sum), keeping leftmost digits small (to ensure smallest number). Then reverse.

```cpp
string smallestNumber(int n, int s) {
    if(s > 9*n || s < 1) return "-1"; // impossible
    string res(n, '0');
    for(int i = n-1; i >= 0; i--) {
        int d = min(9, s - i); // leave at least 1 for each remaining position (except i=0 can take all)
        // Actually: at pos i, remaining positions = i, so leave at least i for them
        // But if i=0 (leftmost), minimum digit is 1
        res[i] = '0' + d;
        s -= d;
    }
    // Ensure leftmost digit is at least 1
    return res;
}
```

**Cleaner approach:**

```cpp
string res = "";
for(int i = 0; i < n; i++) {
    int rem = n - i - 1;        // remaining digits after this
    int d = max(0, s - 9*rem);  // minimum digit needed here
    if(i==0) d = max(1, d);     // leading digit ≥ 1
    res += ('0'+d); s -= d;
}
return (s==0) ? res : "-1";
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/15_SmallestLargestNumber.cpp`

```cpp file="Greedy/Exercises/15_SmallestLargestNumber.cpp"
```

## 🟣 OPTIMIZATION

### 16. Stock Buy and Sell (Maximum Profit)

**Theory:** Given daily prices, maximize profit with unlimited transactions. Greedy: capture every upward slope. Buy whenever tomorrow is higher than today, sell tomorrow. Equivalent to summing all positive consecutive differences. O(n), O(1) space.

```cpp
// Multiple transactions allowed
int maxProfit(vector<int>& prices) {
    int profit = 0;
    for(int i = 1; i < prices.size(); i++)
        profit += max(0, prices[i] - prices[i-1]); // capture every rise
    return profit;
}

// Single transaction (buy once, sell once)
int maxProfitSingle(vector<int>& prices) {
    int minPrice = INT_MAX, maxProfit = 0;
    for(int p : prices) {
        minPrice = min(minPrice, p);
        maxProfit = max(maxProfit, p - minPrice);
    }
    return maxProfit;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/16_StockBuySell.cpp`

```cpp file="Greedy/Exercises/16_StockBuySell.cpp"
```

#### 🎤 Interview Q&A

**❓ Why does adding all positive differences give the maximum profit with unlimited transactions?**

Any profit from buying on day i and selling on day j equals the sum of the daily changes between them. The best we can do is to include every positive change and to skip every negative one, and holding the share exactly on those days does this. Consecutive positive days are one transaction. This argument fails with a fee, a cooldown or a limit on transactions, since then days are no longer independent, and a small state DP is needed.

### 17. Greedy as Binary Search Check Function 🔥

**Theory:** Many optimization problems have the form: "Find the minimum/maximum value X such that some condition holds." Binary search on X, and use a greedy algorithm as the feasibility checker — check(X) = "is it possible to achieve value X?" Greedy often naturally solves the feasibility version.

```cpp
// Pattern: Binary search on answer, greedy check
// Example: Allocate minimum pages (split books into k groups, minimize max group sum)
bool canAllocate(vector<int>& pages, int k, int maxPages) {
    int students = 1, curr = 0;
    for(int p : pages) {
        if(p > maxPages) return false;
        if(curr + p > maxPages) { students++; curr = 0; }
        curr += p;
    }
    return students <= k;
}
int allocateBooks(vector<int>& pages, int k) {
    int lo = *max_element(pages.begin(),pages.end());
    int hi = accumulate(pages.begin(),pages.end(),0), ans = hi;
    while(lo <= hi) {
        int mid = lo + (hi-lo)/2;
        if(canAllocate(pages, k, mid)) { ans=mid; hi=mid-1; }
        else lo = mid+1;
    }
    return ans;
}
```

> 🔥 This pattern solves: Minimize max/Maximize min problems, splitting arrays, placing elements with constraints, capacity problems. The greedy check is always O(n), binary search is O(log(range)) → total O(n log(range)).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Greedy/Exercises/17_BinarySearchGreedyCheck.cpp`

```cpp file="Greedy/Exercises/17_BinarySearchGreedyCheck.cpp"
```

## ⚡ Cheat Sheet — Master Reference Table

| Algorithm | Greedy Choice | Complexity | Key Condition |
|---|---|---|---|
| Activity Selection | Earliest finish time | O(n log n) | Maximize count |
| Fractional Knapsack | Best value/weight ratio | O(n log n) | Fractions allowed |
| Huffman Coding | Merge two smallest freq | O(n log n) | Prefix-free codes |
| Kruskal's MST | Cheapest non- cycle edge | O(E log E) | Sorted edges + DSU |
| Prim's MST | Cheapest cut- crossing edge | O(E log V) | Min-heap |
| Borůvka's MST | Cheapest per component | O(E log V) | Parallel phases |
| Dijkstra | Nearest unvisited node | O((V+E) log V) | No negative edges |
| Job Sequencing | Highest profit first | O(n log n) | Unit time jobs |
| Gas Station | Reset start on negative | O(n) | Total gas ≥ total cost |
| Optimal Merge | Merge two smallest | O(n log n) | Min-heap |
| Egyptian Fractions | Largest unit fraction | O(p·q) | Always terminates |
| Rearrange String | Most frequent ≠ prev | O(n log n) | freq ≤ (n+1)/2 |
| Police & Thieves | Match leftmost pair | O(n) | Two pointers |
| Stock Buy/Sell | Every upward slope | O(n) | Unlimited trades |
| BS + Greedy Check | Binary search + feasibility | O(n log range) | Monotone condition |

## ⚡ Greedy Correctness Proof Techniques

```text
1. 🔵 Exchange Argument:
   Assume OPT differs from greedy at some step.
   Show swapping OPT's choice with greedy's choice doesn't worsen OPT.
   → Greedy is at least as good as OPT → Greedy IS optimal.

2. 🟢 Greedy Stays Ahead:
   Show that after each step, greedy's partial solution
   is at least as good as any other algorithm's partial solution.
   → By induction, greedy leads to optimal final solution.

3. 🟡 Matroid Framework:
   Model problem as maximizing weight over independent sets of a matroid.
   → Greedy is provably optimal for matroids.

4. 🔴 When Greedy FAILS → Use DP:
   - 0/1 Knapsack (can't take fractions)
   - Weighted Activity Selection (need DP on intervals)
   - Coin change with arbitrary denominations
   - Shortest path with negative edges
```

