# 📘 Greedy Algorithms — Complete Theory

> 🎯 After these notes you can decide if greedy is safe, prove it with an exchange or a stays-ahead argument, and solve the standard interval, scheduling and heap problems.

> ⚠️ Corrected in this edition: The job sequencing order and the boats trace were recalculated.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Greedy choice property"] --> B["Prove it"]
  B --> C["Sort + scan"]
  B --> D["Heap"]
  B --> E["Two pointers / stack"]
  C --> F["Intervals, jobs"]
  D --> G["Huffman, ropes, MST, Dijkstra"]
```

## 🧠 1. What IS a Greedy Algorithm, Really?

A greedy algorithm is one that makes the locally optimal choice at each step with the hope — and proof — that this leads to a globally optimal solution.

At every decision point, a greedy algorithm asks: "What is the best choice I can make RIGHT NOW, considering only the current state?" It never looks back, never reconsiders past decisions, and never explores alternatives.

```text
Problem: Make change for 36 cents using minimum coins
Coins available: 25, 10, 5, 1

Greedy approach:
Step 1: Largest coin ≤ 36 is 25. Take it. Remaining = 11.
Step 2: Largest coin ≤ 11 is 10. Take it. Remaining = 1.
Step 3: Largest coin ≤ 1  is 1.  Take it. Remaining = 0.
Answer: 3 coins [25, 10, 1] ✅
```

The critical distinction from other paradigms:

```text
Brute Force:  Try ALL possibilities → guaranteed optimal but exponential time
DP:           Break into subproblems, reuse overlapping solutions → polynomial time
Greedy:       Make ONE locally optimal choice → linear or near-linear time
              (works only when local optimum = global optimum)
```

**The single most important idea:** Greedy works when a locally optimal choice never needs to be revised — when taking the best immediate option is provably always part of some globally optimal solution.

## 🔢 2. When Does Greedy Work? The Two Properties

For a greedy algorithm to be correct, the problem must have:

### 🔵 Property 1 — Greedy Choice Property

A globally optimal solution can be constructed by making locally optimal (greedy) choices. Making the greedy choice at step k doesn't eliminate the possibility of achieving the global optimum.

**Formal statement:** There exists an optimal solution that includes the greedy choice. So we can always assume the greedy choice is made without losing optimality.

### 🔵 Property 2 — Optimal Substructure

After making the greedy choice, the remaining subproblem has the same structure as the original problem, and the optimal solution to the original problem contains optimal solutions to its subproblems.

```text
Activity Selection:
Greedy choice: pick the activity that finishes earliest.

Greedy choice property: There is always an optimal solution that includes the earliest-finishing activity.

Optimal substructure: After removing that activity and all activities conflicting with it, the remaining problem is the same — pick from remaining activities to maximize count.
```

## 🔴 3. When Does Greedy FAIL? — Critical Understanding

Greedy fails when a locally optimal choice closes off paths to the global optimum.

```text
Coin change for 6 cents using {1, 3, 4}:

Greedy: 4 + 1 + 1 = 3 coins  ← greedy picks 4 first
Optimal: 3 + 3   = 2 coins  ← greedy MISSES this

The greedy choice (take 4) eliminated the 3+3 possibility.
→ Greedy is WRONG here. Use DP.
```

**Classic greedy failures:**

- Coin change with arbitrary denominations
- 0/1 Knapsack (fractional knapsack is greedy, 0/1 is DP)
- Shortest path with negative weights (greedy = Dijkstra fails)
- General TSP (Traveling Salesman)
- Matrix chain multiplication

**How to know if greedy is wrong:** Try a counterexample. If you can construct a small case where the greedy choice leads to a suboptimal solution, greedy is incorrect.

### 📊 Diagram

➕ A quick way to decide:

```mermaid
flowchart TD
  A["Local rule found"] --> B{"Small counterexample?"}
  B -->|"yes"| C["Use DP or search"]
  B -->|"no"| D{"Exchange argument works?"}
  D -->|"yes"| E["Greedy is correct"]
  D -->|"no"| C
```

### 🎤 Interview Q&A

**❓ Give an example where greedy fails and explain what goes wrong.**

Coin change with coins 1, 3 and 4 and amount 6. Greedy takes 4 first and then needs 1 + 1, three coins, while 3 + 3 uses two. The first choice looked best, but it left a remainder that is expensive to fill, and greedy never reconsiders. With coins such as 1, 5, 10, 25 greedy is correct, because the structure of the coin system guarantees that a larger coin never hurts. So the rule "take the largest coin" is not wrong in general, it needs a proof for the given input, and without one I use DP.

## 📦 4. Proving Greedy Correctness — Two Methods

### 🔵 Method 1 — Exchange Argument

**Structure:** Assume an optimal solution that doesn't include the greedy choice. Show that you can swap the greedy choice in (and the non-greedy choice out) without worsening the solution.

```text
Proof for Activity Selection (greedy = pick earliest finish):

Let OPT = optimal solution NOT starting with earliest finish activity.
Let a1 = earliest finishing activity, a2 = first activity in OPT.

Since a1 finishes ≤ a2 finishes:
  Replace a2 with a1 in OPT → still valid (a1 ends no later than a2)
  |new OPT| = |OPT| (same size)

So there IS an optimal solution including a1.
Greedy choice is safe. ✅
```

### 🔵 Method 2 — Greedy Stays Ahead

**Structure:** Show that after every step, the greedy solution is at least as good as any other solution (leads as far or further toward the optimum).

```text
Proof for Fractional Knapsack:

At each step, greedy picks item with highest value/weight ratio.
After k items chosen by greedy vs k items chosen by OPT:
  greedy's total value/weight ratio ≥ OPT's ratio at every step.
  → greedy never falls behind OPT.
  → greedy solution is at least as good as OPT. ✅
```

### 🎤 Interview Q&A

**❓ Show a complete exchange argument for activity selection.**

Let g be the activity that ends first, and take any optimal solution whose first activity is a, with a different from g. Since g ends no later than a, replacing a by g cannot create an overlap with the following activities, which all start after a ends. The number of activities stays the same, so the new solution is also optimal and contains g. After choosing g, the remaining problem is the same kind of problem on the activities that start after g ends. By induction the greedy solution is optimal.

## ⚡ 5. Activity Selection — The Canonical Greedy Problem

**Problem:** Given n activities with start and end times, select the maximum number of non-overlapping activities.

```text
Activities: [(1,4), (3,5), (0,6), (5,7), (3,8), (5,9), (6,10), (8,11), (8,12), (2,13), (12,14)]

Greedy: Sort by END TIME. Always pick the activity that ends earliest
        among those compatible with the last selected activity.

Sorted by end: [(1,4), (3,5), (0,6), (5,7), (3,8), (5,9), (6,10), (8,11), (8,12), (2,13), (12,14)]

Step 1: Pick (1,4). lastEnd = 4.
Step 2: (3,5) starts at 3 < 4 → skip.
Step 3: (0,6) starts at 0 < 4 → skip.
Step 4: (5,7) starts at 5 ≥ 4 → pick. lastEnd = 7.
Step 5: (3,8) starts at 3 < 7 → skip.
Step 6: (5,9) starts at 5 < 7 → skip.
Step 7: (6,10) starts at 6 < 7 → skip.
Step 8: (8,11) starts at 8 ≥ 7 → pick. lastEnd = 11.
Step 9: (8,12) starts at 8 < 11 → skip.
Step 10: (2,13) starts at 2 < 11 → skip.
Step 11: (12,14) starts at 12 ≥ 11 → pick. lastEnd = 14.

Answer: 4 activities selected ✅
```

```cpp
int activitySelection(vector<pair<int,int>>& activities) {
    // Sort by end time
    sort(activities.begin(), activities.end(), [](auto& a, auto& b) {
        return a.second < b.second;
    });

    int count = 1;
    int lastEnd = activities[0].second;

    for (int i = 1; i < (int)activities.size(); i++) {
        if (activities[i].first >= lastEnd) {
            count++;
            lastEnd = activities[i].second;
        }
    }

    return count;
}
// Time: O(n log n) for sort + O(n) for scan = O(n log n)
// Space: O(1) extra
```

Why sort by END time and not START time or duration?

Sorting by end time gives the activity that "frees up" the timeline the earliest, leaving maximum room for future activities.

```text
Counterexample for start time: activities (0,100), (1,2), (3,4)
  By start: pick (0,100) → only 1 activity
  By end:   pick (1,2), (3,4) → 2 activities ✅

Counterexample for duration: activities (0,2), (1,3), (2,4)
  By duration: (0,2) and (2,4) → 2 activities
  But this happens to be correct by coincidence.
  Counter: (1,4), (0,2), (3,5)
  By duration: (0,2) → (3,5) → 2 ✅, same as by end time
  Harder counter: (0,10), (1,3), (4,6), (7,9)
  By duration: (1,3) → (4,6) → (7,9) → 3 ✅ (same result)
  General counterexample for duration is hard but they exist.
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/01_Activity_Selection.cpp`

## 🌿 6. Fractional Knapsack — Greedy Beats DP Here

**Problem:** Given items with weights and values and a knapsack of capacity W, maximize total value. Items CAN be fractionally included.

```text
Items: [(value=60, weight=10), (value=100, weight=20), (value=120, weight=30)]
Capacity W = 50

Value per unit weight:
  Item 1: 60/10 = 6
  Item 2: 100/20 = 5
  Item 3: 120/30 = 4

Greedy: sort by value/weight ratio (highest first)
  Take all of item 1: weight=10, value=60. Remaining W=40.
  Take all of item 2: weight=20, value=100. Remaining W=20.
  Take 20/30 of item 3: weight=20, value=120×(20/30)=80.
Remaining W=0.

Total value = 60 + 100 + 80 = 240 ✅
```

```cpp
double fractionalKnapsack(vector<pair<int,int>>& items, int W) {
    // items[i] = {value, weight}
    // Sort by value/weight ratio descending
    sort(items.begin(), items.end(), [](auto& a, auto& b) {
        return (double)a.first / a.second > (double)b.first / b.second;
    });

    double totalValue = 0.0;
    int remaining = W;

    for (auto& [val, wt] : items) {
        if (remaining <= 0) break;

        if (wt <= remaining) {
            totalValue += val;          // take whole item
            remaining -= wt;
        } else {
            totalValue += (double)val * remaining / wt;  // take fraction
            remaining = 0;
        }
    }

    return totalValue;
}
// Time: O(n log n)
// Space: O(1) extra
```

Why fractional works but 0/1 doesn't with greedy: With fractions, you can always "fill up" the remaining capacity perfectly. With 0/1, taking a high-ratio item might leave awkward leftover capacity that could have been better utilized by a combination of lower-ratio items.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/02_Fractional_Knapsack.cpp`

## 🔢 7. Job Scheduling — Maximize Profit with Deadlines

**Problem:** Given jobs with deadlines and profits, schedule jobs (each takes 1 unit time) to maximize profit. Only one job can run at a time.

```text
Jobs: [('a', deadline=2, profit=100), ('b', deadline=1, profit=19),
       ('c', deadline=2, profit=27),  ('d', deadline=1, profit=25),
       ('e', deadline=3, profit=15)]

Greedy: Sort by profit descending.
        For each job, assign it to the latest available slot ≤ deadline.

Sorted: [a(d=2,p=100), c(d=2,p=27), d(d=1,p=25), b(d=1,p=19), e(d=3,p=15)]

Slots: [_, _, _]  (indices 1, 2, 3)

a (deadline=2, profit=100): Assign to slot 2. Slots: [_, a, _]
c (deadline=2, profit=27):  Slot 2 taken. Try slot 1. Assign.
Slots: [c, a, _]
d (deadline=1, profit=25):  Slot 1 taken. No earlier slot. Skip.
b (deadline=1, profit=19):  Slot 1 taken. Skip.
e (deadline=3, profit=15):  Assign to slot 3. Slots: [c, a, e]

Total profit = 27 + 100 + 15 = 142
```

```cpp
int jobScheduling(vector<tuple<int,int,int>>& jobs) {
    // jobs[i] = {profit, deadline, id}
    // Sort by profit descending
    sort(jobs.begin(), jobs.end(), greater<>());

    int maxDeadline = 0;
    for (auto& [p, d, id] : jobs)
        maxDeadline = max(maxDeadline, d);

    vector<int> slots(maxDeadline + 1, -1);  // -1 = empty
    int totalProfit = 0;

    for (auto& [profit, deadline, id] : jobs) {
        // Find latest available slot ≤ deadline
        for (int slot = deadline; slot >= 1; slot--) {
            if (slots[slot] == -1) {
                slots[slot] = id;
                totalProfit += profit;
                break;
            }
        }
    }

    return totalProfit;
}
// Time: O(n log n + n × maxDeadline)
// Optimal with DSU: O(n log n)
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/03_Job_Scheduling.cpp`

## 🏗️ 8. Huffman Encoding — Greedy Tree Building

**Problem:** Given character frequencies, build an optimal prefix-free binary encoding (minimum total encoded length).

**Greedy rule:** Always merge the two nodes with the smallest frequencies.

```text
Characters: {a:5, b:9, c:12, d:13, e:16, f:45}

Step 1: Merge a(5) + b(9) = ab(14)
        Heap: {c:12, d:13, ab:14, e:16, f:45}

Step 2: Merge c(12) + d(13) = cd(25)
        Heap: {ab:14, e:16, cd:25, f:45}

Step 3: Merge ab(14) + e(16) = abe(30)
        Heap: {cd:25, abe:30, f:45}

Step 4: Merge cd(25) + abe(30) = cdabe(55)
        Heap: {f:45, cdabe:55}

Step 5: Merge f(45) + cdabe(55) = root(100)

Huffman tree:
         root(100)
        /          \
      f(45)      cdabe(55)
                 /        \
              cd(25)      abe(30)
             /    \       /    \
           c(12) d(13)  ab(14) e(16)
                        /    \
                       a(5)  b(9)

Encodings: f=0, c=100, d=101, a=1100, b=1101, e=111
Weighted length = 45×1 + 12×3 + 13×3 + 5×4 + 9×4 + 16×3 = 224 bits ✅
```

```cpp
int huffmanCoding(vector<pair<char,int>>& chars) {
    // min-heap: {frequency, node_id}
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> minPQ;

    for (auto& [c, freq] : chars)
        minPQ.push({freq, c});

    int totalCost = 0;

    while (minPQ.size() > 1) {
        auto [f1, n1] = minPQ.top(); minPQ.pop();
        auto [f2, n2] = minPQ.top(); minPQ.pop();

        int merged = f1 + f2;
        totalCost += merged;        // cost = sum of all internal node values
        minPQ.push({merged, n1});   // push merged node
    }

    return totalCost;
    // The Huffman-encoded total bits = sum of all internal node frequencies
}
// Time: O(n log n)
// Space: O(n)
```

Why always merge the two smallest? Frequently used characters should have short codes (near the root). Infrequently used characters can have long codes (deep in tree). Merging smallest first ensures rarely used characters get pushed deeper, never the frequently used ones.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/04_Huffman_Coding.cpp`

## 🎯 9. Interval Problems — The Greedy Sweet Spot

Interval problems are where greedy shines brightest. The key insight is always about ordering — sort by start, end, or some derived property.

### 🔵 Minimum Intervals to Cover a Range

```cpp
// Given intervals, find minimum number to cover [start, end]
int minIntervalsToCover(vector<pair<int,int>>& intervals, int start, int end) {
    sort(intervals.begin(), intervals.end()); // sort by start
    int count = 0, curr = start;
    int i = 0, n = intervals.size();

    while (curr < end) {
        int farthest = curr;

        // Among all intervals that start ≤ curr, pick the one that ends farthest
        while (i < n && intervals[i].first <= curr) {
            farthest = max(farthest, intervals[i].second);
            i++;
        }

        if (farthest == curr) return -1;  // can't extend — gap exists

        curr = farthest;
        count++;
    }

    return count;
}
```

### 🔵 Minimum Number of Arrows to Burst Balloons

```cpp
// Balloons = intervals [xstart, xend]. Arrow at x bursts all balloons where xstart ≤ x ≤ xend
// Find minimum arrows.

int findMinArrowShots(vector<vector<int>>& points) {
    if (points.empty()) return 0;

    // Sort by end coordinate
    sort(points.begin(), points.end(), [](auto& a, auto& b) {
        return a[1] < b[1];
    });

    int arrows = 1;
    int arrowPos = points[0][1];  // shoot at end of first balloon

    for (int i = 1; i < (int)points.size(); i++) {
        // If current balloon starts AFTER the arrow position, need new arrow
        if (points[i][0] > arrowPos) {
            arrows++;
            arrowPos = points[i][1];  // shoot at end of this balloon
        }
        // Else: current arrow already bursts this balloon
    }

    return arrows;
}
// [1,6],[2,8],[7,12],[10,16] → 2 arrows (at 6 and 12)
```

### 🔵 Non-Overlapping Intervals (Remove Minimum to Make Non-Overlapping)

```cpp
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // Sort by end time — same as activity selection
    sort(intervals.begin(), intervals.end(), [](auto& a, auto& b) {
        return a[1] < b[1];
    });

    int removed = 0;
    int lastEnd = intervals[0][1];

    for (int i = 1; i < (int)intervals.size(); i++) {
        if (intervals[i][0] < lastEnd) {
            // Overlap! Remove the one with later end (current one — since sorted by end,
            // we keep the earlier-ending one which is already recorded in lastEnd)
            removed++;
            // Don't update lastEnd — we're keeping the earlier-ending interval
        } else {
            lastEnd = intervals[i][1];
        }
    }

    return removed;
}
// Answer = total intervals - maximum non-overlapping intervals (Activity Selection)
```

### 🔵 Meeting Rooms II — Minimum Rooms Needed

```cpp
int minMeetingRooms(vector<vector<int>>& intervals) {
    vector<int> starts, ends;

    for (auto& iv : intervals) {
        starts.push_back(iv[0]);
        ends.push_back(iv[1]);
    }

    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());

    int rooms = 0, maxRooms = 0;
    int i = 0, j = 0;
    int n = intervals.size();

    while (i < n) {
        if (starts[i] < ends[j]) {
            rooms++;           // new meeting starts before any ends → need new room
            i++;
        } else {
            rooms--;           // a meeting ends before next starts → free a room
            j++;
        }
        maxRooms = max(maxRooms, rooms);
    }

    return maxRooms;
}
// [[0,30],[5,10],[15,20]] → 2 rooms
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/05_Interval_Problems.cpp`

### 🎤 Interview Q&A

**❓ Some interval problems sort by start and others by end. How do you choose?**

If I keep as many non-overlapping intervals as possible, or place the fewest arrows, I sort by end, because the earliest end leaves the most room. If I merge intervals or cover a range, I sort by start, since I need to see which intervals begin before the current reach and then extend it as far as possible. For the number of rooms, I sweep over time: sort starts and ends separately, or keep a min-heap of end times. The question to ask is which quantity describes the state after processing a prefix.

## 🌊 10. Jump Game Variants — Greedy on Arrays

### 🔵 Jump Game I — Can You Reach the End?

```cpp
bool canJump(vector<int>& nums) {
    int maxReach = 0;  // farthest index reachable so far

    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > maxReach) return false;  // can't reach index i
        maxReach = max(maxReach, i + nums[i]);
    }

    return true;
}
// nums = [2,3,1,1,4] → true
// nums = [3,2,1,0,4] → false (stuck at index 3)
```

**Why greedy works:** At each index, we don't need to decide which jump to make — we just track the farthest we CAN reach. If at any point our position exceeds our reach, we're stuck.

### 🔵 Jump Game II — Minimum Jumps to Reach End

```cpp
int jump(vector<int>& nums) {
    int n = nums.size();
    int jumps = 0;
    int currEnd = 0;   // end of current jump's reach
    int farthest = 0;  // farthest reachable in next jump

    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + nums[i]);

        if (i == currEnd) {
            // We've exhausted current jump's range — must jump
            jumps++;
            currEnd = farthest;

            if (currEnd >= n - 1) break;
        }
    }

    return jumps;
}
// nums = [2,3,1,1,4] → 2 jumps
// Dry run:
// i=0: farthest=max(0,0+2)=2. i==currEnd(0) → jump! jumps=1, currEnd=2
// i=1: farthest=max(2,1+3)=4. i≠currEnd
// i=2: farthest=max(4,2+1)=4. i==currEnd(2) → jump! jumps=2, currEnd=4 ≥ 4 → break
// Answer: 2 ✅
```

**The key greedy invariant:** Within each jump, we look at all reachable positions and find the one that takes us farthest. This is the "best next landing zone" — greedy at each step.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/06_Jump_Game.cpp`

## 💰 11. Candy Problem — Two-Pass Greedy

**Problem:** n children in a row with ratings. Each child must get ≥ 1 candy. Children with higher rating than adjacent neighbor get more candy. Minimize total candies.

```cpp
int candy(vector<int>& ratings) {
    int n = ratings.size();
    vector<int> candies(n, 1);  // everyone gets at least 1

    // Left pass: if rating[i] > rating[i-1], give one more than left neighbor
    for (int i = 1; i < n; i++)
        if (ratings[i] > ratings[i - 1])
            candies[i] = candies[i - 1] + 1;

    // Right pass: if rating[i] > rating[i+1], ensure more than right neighbor
    for (int i = n - 2; i >= 0; i--)
        if (ratings[i] > ratings[i + 1])
            candies[i] = max(candies[i], candies[i + 1] + 1);

    return accumulate(candies.begin(), candies.end(), 0);
}
// ratings = [1,0,2] → [2,1,2] → total = 5
// ratings = [1,2,2] → [1,2,1] → total = 4
```

Why two passes? One left-to-right pass handles the left neighbor constraint. One right-to-left pass handles the right neighbor constraint. Taking the max at each position satisfies both simultaneously.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/07_Candy.cpp`

## 🚀 12. Gas Station — Circular Greedy

**Problem:** n gas stations in a circle. gas[i] = gas available at station i, cost[i] = gas needed to reach station i+1. Find the starting station to complete the circuit, or return -1.

```cpp
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int totalGas = 0, currentGas = 0, startStation = 0;

    for (int i = 0; i < (int)gas.size(); i++) {
        int net = gas[i] - cost[i];
        totalGas += net;
        currentGas += net;

        // If we can't reach the next station, reset and try starting from i+1
        if (currentGas < 0) {
            startStation = i + 1;
            currentGas = 0;
        }
    }

    // If total gas < total cost, no solution exists
    return totalGas >= 0 ? startStation : -1;
}
// gas=[1,2,3,4,5], cost=[3,4,5,1,2] → start at station 3
```

**Why this works:**

- If totalGas < 0: total gas < total cost → impossible to complete circuit from anywhere.
- If totalGas ≥ 0: a solution exists. The greedy insight — when we run out of gas before station i+1, none of the stations from startStation to i can be valid starting points (they'd fail even earlier). So reset to i+1.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/08_Gas_Station.cpp`

### 🎤 Interview Q&A

**❓ Prove that the gas station solution needs only one pass.**

If the total gas is less than the total cost, no start works. Otherwise, suppose we start at s and run out of gas first at station i. Any start between s and i is also bad: we arrived there from s with a tank of at least 0, so starting there with an empty tank can only be worse and also fails at i. So the next possible start is i + 1, and no station has to be tested twice. When the scan ends, the last candidate must work, because a total surplus exists and every other start has been ruled out.

## 🔄 13. Task Scheduling — Greedy with Cooldown

**Problem:** Given tasks with a cooldown period n (same task can't run within n intervals), find minimum intervals needed.

```cpp
int leastInterval(vector<char>& tasks, int n) {
    int freq[26] = {0};
    for (char t : tasks) freq[t - 'A']++;

    sort(freq, freq + 26, greater<int>());
    int maxFreq = freq[0];

    // Count how many tasks have the maximum frequency
    int maxCount = 0;
    for (int i = 0; i < 26 && freq[i] == maxFreq; i++)
        maxCount++;

    // Formula: max(tasks.size(), (maxFreq-1)*(n+1) + maxCount)
    // (maxFreq-1)*(n+1): fill chunks of (n+1) for maxFreq-1 complete rounds
    // + maxCount: the last partial chunk
    int result = max((int)tasks.size(), (maxFreq - 1) * (n + 1) + maxCount);
    return result;
}
// tasks=['A','A','A','B','B','B'], n=2 → 8
// Arrangement: A B _ A B _ A B
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/09_Task_Scheduler.cpp`

## 🏆 14. Largest Number — Custom Comparator Greedy

**Problem:** Given a list of non-negative integers, arrange them to form the largest number.

```cpp
string largestNumber(vector<int>& nums) {
    vector<string> strs;
    for (int n : nums) strs.push_back(to_string(n));

    // Greedy comparator: a before b if a+b > b+a (as strings)
    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;
    });

    // Edge case: all zeros
    if (strs[0] == "0") return "0";

    string result = "";
    for (string& s : strs) result += s;
    return result;
}
// [3,30,34,5,9] → "9534330"
// Why: "9">"5">"34">"3">"30" using the comparator
// Compare "3" vs "30": "330" > "303" → "3" goes first ✅
```

**Why this comparator is correct:** For two numbers a and b, a should come before b iff ab > ba (where ab means string concatenation). This is a valid total ordering because the relation is transitive.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/10_Largest_Number.cpp`

## 💸 15. Assign Cookies — Simple Greedy

```cpp
int findContentChildren(vector<int>& greedFactor, vector<int>& cookieSize) {
    sort(greedFactor.begin(), greedFactor.end());
    sort(cookieSize.begin(), cookieSize.end());

    int child = 0, cookie = 0;

    while (child < (int)greedFactor.size() && cookie < (int)cookieSize.size()) {
        if (cookieSize[cookie] >= greedFactor[child])
            child++;   // this cookie satisfies this child
        cookie++;      // try next cookie regardless
    }

    return child;  // number of satisfied children
}
// greedFactor=[1,2,3], cookieSize=[1,1] → 1
// greedFactor=[1,2], cookieSize=[1,2,3] → 2
```

Why sort both? Greedily assign the smallest sufficient cookie to the least greedy child. This wastes the least "cookie capacity" — larger cookies remain available for greedier children.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/11_Assign_Cookies.cpp`

## 🧩 16. Partition Labels

**Problem:** Partition string so that each letter appears in at most one part. Maximize number of parts.

```cpp
vector<int> partitionLabels(string s) {
    // Last occurrence of each character
    int lastOccur[26];
    for (int i = 0; i < (int)s.size(); i++)
        lastOccur[s[i] - 'a'] = i;

    vector<int> result;
    int start = 0, end = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        end = max(end, lastOccur[s[i] - 'a']);  // extend partition to include all occurrences

        if (i == end) {
            result.push_back(end - start + 1);
            start = i + 1;
        }
    }

    return result;
}
// s = "ababcbacadefegdehijhklij"
// → [9, 7, 8]  (partitions: "ababcbaca", "defegde", "hijhklij")
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/12_Partition_Labels.cpp`

## 🔢 17. Minimum Cost to Connect Ropes

**Problem:** Given n ropes of different lengths, connect all ropes into one. Cost of connecting two ropes = sum of their lengths. Minimize total cost.

```cpp
// This is exactly Huffman Coding!
int connectRopes(vector<int>& ropes) {
    priority_queue<int, vector<int>, greater<int>> minPQ(
        ropes.begin(), ropes.end()
    );

    int totalCost = 0;

    while (minPQ.size() > 1) {
        int first = minPQ.top(); minPQ.pop();
        int second = minPQ.top(); minPQ.pop();
        int cost = first + second;
        totalCost += cost;
        minPQ.push(cost);
    }

    return totalCost;
}
// ropes = [4, 3, 2, 6] → 29
// Step 1: connect 2+3=5. cost=5. ropes=[4,5,6]
// Step 2: connect 4+5=9. cost=9. ropes=[6,9]
// Step 3: connect 6+9=15. cost=15.
// Total = 5 + 9 + 15 = 29 ✅
```

Why always merge the two smallest? The more times a rope is used in a merge, the more its length is counted in total cost. The smallest ropes should be merged first so they're added fewer times at larger intermediate sizes.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/13_Connect_Ropes.cpp`

## 🌾 18. Boat Problem — Two Pointers Greedy

**Problem:** People with weights want to board boats. Each boat can carry at most 2 people with total weight ≤ limit. Minimum boats needed.

```cpp
int numRescueBoats(vector<int>& people, int limit) {
    sort(people.begin(), people.end());
    int lo = 0, hi = (int)people.size() - 1;
    int boats = 0;

    while (lo <= hi) {
        if (people[lo] + people[hi] <= limit)
            lo++;   // lightest person can pair with heaviest
        hi--;       // heaviest person always takes a boat
        boats++;
    }

    return boats;
}
// people=[1,2,2,3], limit=3 → 3 boats
// Sorted: [1,2,2,3]
// lo=0(1), hi=3(3). 1+3=4>3 → the 3 goes alone, hi-- → boats=1. hi=2.
// lo=0(1), hi=2(2). 1+2=3≤3 → lo++, hi-- → boats=2. lo=1, hi=1.
// lo=1(2), hi=1(2). same element → hi-- → boats=3. lo=1>hi=0.
// Answer: 3 ✅
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/14_Rescue_Boats.cpp`

## 🔤 19. Remove K Digits — Monotonic Stack Greedy

```cpp
string removeKdigits(string num, int k) {
    vector<char> st;  // acts as stack

    for (char c : num) {
        // Remove digits from stack that are larger than current digit
        while (k > 0 && !st.empty() && st.back() > c) {
            st.pop_back();
            k--;
        }
        st.push_back(c);
    }

    // If k removals still remain, remove from end (largest at end of monotonic stack)
    while (k > 0) {
        st.pop_back();
        k--;
    }

    // Remove leading zeros
    string result = "";
    bool leadingZero = true;
    for (char c : st) {
        if (leadingZero && c == '0') continue;
        leadingZero = false;
        result += c;
    }

    return result.empty() ? "0" : result;
}
// num="1432219", k=3 → "1219"
// num="10200", k=1 → "200" → "200" (after removing leading zeros → "200")
// num="10", k=2 → "0"
```

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/15_Remove_K_Digits.cpp`

## 🎲 20. Greedy on Graphs — Key Algorithms

### 🔵 Prim's MST — Greedy Edge Selection

```cpp
int primMST(vector<vector<pair<int,int>>>& adj, int n) {
    vector<int> minCost(n, INT_MAX);
    vector<bool> inMST(n, false);
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<>> pq;

    minCost[0] = 0;
    pq.push({0, 0});   // {cost, node}
    int totalCost = 0;

    while (!pq.empty()) {
        auto [cost, node] = pq.top(); pq.pop();

        if (inMST[node]) continue;
        inMST[node] = true;
        totalCost += cost;

        for (auto [neighbor, weight] : adj[node]) {
            if (!inMST[neighbor] && weight < minCost[neighbor]) {
                minCost[neighbor] = weight;
                pq.push({weight, neighbor});
            }
        }
    }

    return totalCost;
}
```

**Greedy choice:** Always add the cheapest edge connecting the current MST to a new vertex.

### 🔵 Kruskal's MST — Greedy Sort + DSU

```cpp
int kruskalMST(vector<tuple<int,int,int>>& edges, int n) {
    // edges = {weight, u, v}
    sort(edges.begin(), edges.end());  // sort by weight — greedy!

    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);

    function<int(int)> find = [&](int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };

    int totalCost = 0, edgesAdded = 0;

    for (auto& [w, u, v] : edges) {
        int pu = find(u), pv = find(v);
        if (pu != pv) {
            parent[pu] = pv;
            totalCost += w;
            edgesAdded++;
            if (edgesAdded == n - 1) break;
        }
    }

    return totalCost;
}
```

**Greedy choice:** Always add the globally cheapest edge that doesn't form a cycle.

### 🔵 Dijkstra — Greedy Shortest Path

```cpp
vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src, int n) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;   // stale entry

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}
```

**Greedy choice:** Always process the unvisited node with the smallest current distance.

> 📁 Runnable file: `DSA Patterns/Greedy/Theory/16_Greedy_on_Graphs.cpp`

### 🎤 Interview Q&A

**❓ Why does Dijkstra fail with negative edges although it looks similar to Prim?**

Dijkstra finalises the node with the smallest distance and assumes that no later path can improve it, because any other path already is at least as long and edges only add to it. A negative edge breaks this assumption: a longer partial path could become shorter later. Prim only compares single edge weights that cross the cut between tree and rest, and the cut property holds for any weights. So Prim works with negative weights and Dijkstra does not; use Bellman-Ford there.

## 🔴 21. Edge Cases and Common Pitfalls

🔴 Greedy on wrong sorting criterion: The most common mistake — sorting by the wrong property.

```cpp
// Activity selection — WRONG: sort by start time
sort(activities.begin(), activities.end());  // sorts by start
// This doesn't work! Long activities starting early block everything.

// CORRECT: sort by END time
sort(activities.begin(), activities.end(), [](auto& a, auto& b) {
    return a.second < b.second;
});
```

🔴 Applying greedy to 0/1 Knapsack: Fractional knapsack → greedy (value/weight ratio). 0/1 knapsack → must use DP. Confusing these is a classic error.

🔴 Greedy for arbitrary coin denominations: {1, 3, 4} with target 6: greedy gives 4+1+1=3 coins, DP gives 3+3=2 coins.

🔴 Ignoring tie-breaking in comparator:

```cpp
// WRONG — undefined behavior for equal elements:
sort(arr.begin(), arr.end(), [](auto& a, auto& b) {
    return a.end <= b.end;   // ≤ violates strict weak ordering!
});

// CORRECT — use strict <:
sort(arr.begin(), arr.end(), [](auto& a, auto& b) {
    return a.end < b.end;
});
```

🔴 Not handling empty input: Always check if the input array/container is empty before accessing [0] or calling .top().

```cpp
if (activities.empty()) return 0;
int lastEnd = activities[0].second;  // safe now
```

🔴 Off-by-one in jump game: The loop should go to n - 1 (not n) because we don't need to jump FROM the last position.

```cpp
// CORRECT:
for (int i = 0; i < n - 1; i++)   // n-1 not n
```

🔴 Integer overflow in ratio comparison:

```cpp
// WRONG — integer division loses precision:
sort(items.begin(), items.end(), [](auto& a, auto& b) {
    return a.val / a.wt > b.val / b.wt;   // integer division!
});

// CORRECT — use cross multiplication or double:
sort(items.begin(), items.end(), [](auto& a, auto& b) {
    return (long long)a.val * b.wt > (long long)b.val * a.wt;
});
```

## 📐 22. Complexity Summary

| Problem | Time | Space | Greedy Key |
|---|---|---|---|
| Activity Selection | O(n log n) | O(1) | Sort by end time |
| Fractional Knapsack | O(n log n) | O(1) | Sort by value/weight |
| Job Scheduling | O(n log n) | O(n) | Sort by profit desc |
| Huffman Encoding | O(n log n) | O(n) | Min-heap merge |
| Interval Cover | O(n log n) | O(1) | Sort by start |
| Min Arrows | O(n log n) | O(1) | Sort by end |
| Jump Game II | O(n) | O(1) | Farthest reach |
| Gas Station | O(n) | O(1) | Reset on failure |
| Candy | O(n) | O(n) | Two-pass LR/RL |
| Prim's MST | O((V+E) log V) | O(V) | Min-heap |
| Kruskal's MST | O(E log E) | O(V) | Sort edges |
| Dijkstra | O((V+E) log V) | O(V) | Min-heap |

## 🎓 23. The Questions You Should Answer Cold

**❓ What are the two necessary properties for greedy to work?**

Greedy choice property (locally optimal = globally optimal safe) and optimal substructure (optimal solution contains optimal solutions to subproblems). Both must hold simultaneously.

**❓ How do you prove a greedy algorithm correct?**

Two methods: (1) Exchange argument — show any optimal solution can be modified to include the greedy choice without worsening it. (2) Greedy stays ahead — show by induction that after each step, greedy is at least as good as any other solution.

**❓ Why does fractional knapsack work with greedy but 0/1 knapsack doesn't?**

In fractional knapsack, taking the highest ratio item and filling the rest is always optimal because you can take exactly as much as needed. In 0/1 knapsack, taking an item blocks out alternatives and might leave awkward remaining capacity that sub-optimal items could have filled better. The inability to fractionate removes the guarantee that local optimality leads to global optimality.

**❓ Why sort by end time (not start time or duration) in activity selection?**

Sorting by end time ensures we pick the activity that "frees up" the timeline earliest, leaving maximum room for future activities. Sorting by start time could pick long activities that block many others. Sorting by duration fails because a short activity might block two non-overlapping medium activities.

**❓ What is the exchange argument and how is it used?**

Assume there's an optimal solution OPT that doesn't include the greedy choice g. Construct OPT' by replacing OPT's conflicting choice with g. Show OPT' is no worse than OPT. This proves there's always an optimal solution including g, so making g greedily is safe.

**❓ When does sorting solve the problem?**

When the problem has optimal substructure AND the right sorted order ensures that processing elements sequentially makes the right greedy choice at each step. Examples: activity selection (sort by end), fractional knapsack (sort by ratio), Huffman (sort by frequency).

**❓ What is the difference between Prim's and Kruskal's — both are greedy?**

Both greedily build an MST but differ in HOW. Prim's grows one connected tree by always adding the cheapest edge connecting the tree to a new node — greedy on nodes. Kruskal's sorts all edges globally and adds the cheapest non-cycle-forming edge — greedy on edges. Both produce the same MST (or one of equal weight if multiple exist). Prim's is better for dense graphs, Kruskal's for sparse ones.

## 🏁 Summary — The Core Mental Model

A greedy algorithm is a commitment device — at each step, it makes an irreversible locally optimal decision and never looks back. Its correctness depends entirely on whether local optimality implies global optimality for the specific problem.

**The four pillars of greedy thinking:**

1. Identify the greedy choice — what is the "best" local decision? Sort by end time, take highest ratio, merge smallest, extend farthest — the right choice is problem-specific.
2. Prove the greedy choice is safe — exchange argument or greedy stays ahead. Without proof, a greedy algorithm is just a heuristic.
3. Prove optimal substructure — after making the greedy choice, the remaining subproblem has the same structure and optimal solutions compose correctly.
4. Identify when greedy fails — find a counterexample. If greedy fails, fall back to DP (overlapping subproblems) or other techniques.

**The greedy problem spectrum:**

- Pure greedy — O(n) after sorting: jump game, gas station, candy
- Sort + scan — O(n log n): activity selection, interval problems, fractional knapsack
- Greedy + heap — O(n log n): Huffman, connect ropes, task scheduling
- Greedy + DSU — O(n log n): Kruskal's MST
- Greedy + priority queue — O((V+E) log V): Prim's, Dijkstra

Everything in greedy theory — from the elegance of the exchange argument proving activity selection, to the min-heap driving Huffman encoding, to the two-pointer gas station insight — flows from one fact: when the problem structure guarantees that the best immediate choice is always part of some globally optimal solution, you never need to explore alternatives and can solve in one deterministic pass. 🚀

## ⚡ Cheat Sheet

| Problem | Greedy choice | Time |
|---|---|---|
| Activity selection | earliest end | O(N log N) |
| Fractional knapsack | best value / weight | O(N log N) |
| Job sequencing | highest profit, latest free slot | O(N log N) with DSU |
| Huffman, ropes | merge the two smallest | O(N log N) |
| Jump game | farthest reach | O(N) |
| Gas station | restart after failure | O(N) |
| Candy | left pass, right pass, take max | O(N) |
| Minimum rooms | min-heap of end times | O(N log N) |

> 🔑 No proof means no greedy. Try a tiny counterexample first.
