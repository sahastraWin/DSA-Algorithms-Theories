# 📘 Bit Manipulation — Algorithms and Programs

> 🎯 After these notes you can code 17 bit algorithms, from popcount to the linear basis, SOS DP and the Walsh-Hadamard transform.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Basic: 1-4"] --> B["Masks: 5-8"]
  A --> C["XOR: 9-11"]
  B --> D["SOS, FWHT: 12-13"]
  C --> D
  A --> E["Gray code, built-ins, power: 14-17"]
```

## 🟡 BASIC OPERATIONS

### 1. Set / Get / Clear / Toggle a Bit

**Theory:** The four fundamental bit operations. Every bit manipulation problem reduces to these. i = 0-based bit position from right.

- Set: Force bit i to 1 → OR with mask
- Get: Read bit i → AND with mask, check if non-zero
- Clear: Force bit i to 0 → AND with inverted mask
- Toggle: Flip bit i → XOR with mask

```cpp
int setBit(int n, int i)    { return n | (1 << i); }
int getBit(int n, int i)    { return (n >> i) & 1; }
int clearBit(int n, int i)  { return n & ~(1 << i); }
int toggleBit(int n, int i) { return n ^ (1 << i); }
```

🟡 1 << i creates a mask with only bit i set. All 4 ops are O(1).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/01_set_get_clear_toggle_bit.cpp`

```cpp file="Bit Manipulation/Exercises/01_set_get_clear_toggle_bit.cpp"
```

### 2. Check Power of 2

**Theory:** A power of 2 has exactly one bit set in binary (e.g. 8 = 1000). Then n-1 flips all bits below it (e.g. 7 = 0111). So n & (n-1) clears the lowest set bit — if result is 0, only one bit was set → power of 2.

```cpp
bool isPow2(int n) { return n > 0 && (n & (n-1)) == 0; }
```

> ⚠ Must check n > 0 — 0 passes the trick but is not a power of 2.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/02_check_power_of_two.cpp`

```cpp file="Bit Manipulation/Exercises/02_check_power_of_two.cpp"
```

### 3. Count Set Bits (Popcount)

**Theory:** Two approaches:

Brian Kernighan's Algorithm: Each n & (n-1) strips the lowest set bit. Loop runs exactly as many times as there are set bits. O(set bits).

```cpp
int countBits(int n) {
    int cnt = 0;
    while(n) { n &= (n-1); cnt++; }
    return cnt;
}
```

**Built-in (fastest):**

```cpp
int cnt = __builtin_popcount(n);   // int
int cnt = __builtin_popcountll(n); // long long
```

> 💡 \_\_builtin\_popcount uses hardware POPCNT instruction — single CPU cycle.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/03_count_set_bits_popcount.cpp`

```cpp file="Bit Manipulation/Exercises/03_count_set_bits_popcount.cpp"
```

### 4. Lowest Set Bit (LSB)

**Theory:** n & (-n) isolates the rightmost set bit. Works because -n in two's complement = \~n + 1, which flips all bits then adds 1, causing a carry that preserves only the lowest set bit.

```cpp
int lsb = n & (-n);       // isolate lowest set bit
int lsbPos = __builtin_ctz(n); // position of lowest set bit (count trailing zeros)
n &= (n-1);               // CLEAR the lowest set bit
```

🟡 Example: n=12 (1100), -n=(0100), n&(-n) = 0100 = 4 ✅

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/04_lowest_set_bit_isolate_remove.cpp`

```cpp file="Bit Manipulation/Exercises/04_lowest_set_bit_isolate_remove.cpp"
```

## 🟠 BITMASKING

### 5. Subset Representation

**Theory:** Use an integer as a bitmask where bit i = 1 means element i is in the set. n elements → 2ⁿ possible subsets, each representable as an integer [0, 2ⁿ-1]. Foundation of bitmask DP.

```cpp
// Check if element i is in mask
bool has(int mask, int i) { return (mask >> i) & 1; }

// Add element i to mask
int addElem(int mask, int i) { return mask | (1 << i); }

// Remove element i from mask
int remElem(int mask, int i) { return mask & ~(1 << i); }

// Enumerate all subsets of n elements
for(int mask = 0; mask < (1 << n); mask++) { /* use mask */
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/05_subset_representation_bitmask.cpp`

```cpp file="Bit Manipulation/Exercises/05_subset_representation_bitmask.cpp"
```

### 6. Iterating Submasks

**Theory:** For a given mask, iterate over all its submasks (all subsets of set bits). The trick: start with sub = mask, go to sub = (sub-1) & mask — this clears one bit at a time while staying within the original mask. Total iterations across all masks = O(3ⁿ) (since each element can be: in mask but not sub / in mask and sub / not in mask).

```cpp
// All submasks of mask (including mask itself, excluding 0)
for(int sub = mask; sub > 0; sub = (sub-1) & mask) {
    // process submask `sub`
}
// If you need empty set too, add processing after loop for sub=0
```

> ⚡ This is O(3ⁿ) total across all masks — crucial for SOS DP and subset enumeration.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/06_iterating_submasks.cpp`

```cpp file="Bit Manipulation/Exercises/06_iterating_submasks.cpp"
```

### 7. Bitmask DP

**Theory:** Use bitmask as DP state to represent which elements have been used/visited. Classic for TSP: dp[mask][i] = min cost to visit all nodes in mask, ending at node i. State space = 2ⁿ × n, transitions = O(n) → Total O(2ⁿ × n²).

```cpp
// TSP-style bitmask DP
int dp[1<<n][n];
// dp[mask][i] = min cost, visited set=mask, currently at i
dp[1][0] = 0; // start at node 0, mask = {0}
for(int mask = 1; mask < (1<<n); mask++)
    for(int u = 0; u < n; u++) if(mask >> u & 1)
        for(int v = 0; v < n; v++) if(!(mask >> v & 1))
            dp[mask|(1<<v)][v] = min(dp[mask|(1<<v)][v], dp[mask][u] + dist[u][v]);
```

> ⚠ Only feasible for n ≤ 20-22. Beyond that → heuristics.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/07_bitmask_dp.cpp`

```cpp file="Bit Manipulation/Exercises/07_bitmask_dp.cpp"
```

### 8. Gosper's Hack

**Theory:** Iterate through all integers with exactly k bits set in increasing order. Given a number x with k bits, compute the next number with same popcount. Uses the pattern: find lowest set bit, propagate carry, fix lower bits. O(1) per step.

```cpp
int gosper(int x) {
    int c = x & (-x);           // lowest set bit
    int r = x + c;              // ripple carry
    return (((r ^ x) >> 2) / c) | r;
}
// Enumerate all n-bit numbers with exactly k bits set:
int x = (1 << k) - 1; // smallest k-bit number: 000...0111
while(x < (1 << n)) {
    // process x
    x = gosper(x);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/08_gospers_hack_k_bit_subsets.cpp`

```cpp file="Bit Manipulation/Exercises/08_gospers_hack_k_bit_subsets.cpp"
```

#### 🎤 Interview Q&A

**❓ What does Gosper's hack do, and how does it work?**

It gives the next larger number with the same number of set bits, so we can list all subsets of size K directly and not filter all 2^N masks. Let c be the lowest set bit and r = x + c. The addition moves the lowest block of ones: its top one is carried one place up, and the rest of the block is cleared. The remaining ones must go back to the lowest positions, which ((r ^ x) >> 2) / c computes. Starting with (1 << K) − 1 and stopping at 1 << N visits exactly C(N, K) masks.

## 🔵 XOR PROPERTIES

### 9. XOR Unique Element

**Theory:** XOR is self-inverse: a ^ a = 0, and identity: a ^ 0 = a. XOR all elements together → all duplicates cancel out, leaving only the unique element. O(n) time, O(1) space — brilliant!

```cpp
// Find single non-repeating element (all others appear twice)
int findUnique(vector<int>& a) {
    int res = 0;
    for(int x : a) res ^= x;
    return res;
}
```

> 🔥 Extension: Two unique elements → XOR all, find any set bit, split into two groups, XOR each group separately.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/09_xor_unique_element.cpp`

```cpp file="Bit Manipulation/Exercises/09_xor_unique_element.cpp"
```

### 10. XOR Prefix Sum

**Theory:** Build prefix XOR array: pre[i] = a[0] ^ a[1] ^ ... ^ a[i]. Then XOR of range [l, r] = pre[r] ^ pre[l-1]. Works because (a^b) ^ b = a — XOR cancels itself.

```cpp
vector<int> pre(n+1, 0);
for(int i = 0; i < n; i++) pre[i+1] = pre[i] ^ a[i];

// Range XOR query [l, r] (0-indexed):
auto query = [&](int l, int r) { return pre[r+1] ^ pre[l]; };
```

> 💡 Also useful: a ^ b ^ ... ^ n (XOR from 1 to n) has a cycle of 4 → O(1) formula.

```cpp
// XOR from 1 to n:
int xorUpTo(int n) {
    if(n%4==0) return n;
    if(n%4==1) return 1;
    if(n%4==2) return n+1;
    return 0;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/10_xor_prefix_sum_range_query.cpp`

```cpp file="Bit Manipulation/Exercises/10_xor_prefix_sum_range_query.cpp"
```

### 11. Linear Basis (XOR Basis) 🔥

**Theory:** A linear basis is a minimal set of numbers that can generate all possible XOR values of a given set via XOR combinations. Size ≤ 30 (for 30-bit numbers). Built greedily: insert number by reducing with existing basis elements (like Gaussian elimination). Used for max/min XOR subarray, XOR spanning sets.

```cpp
int basis[30] = {};
void insert(int x) {
    for(int i = 29; i >= 0; i--) {
        if(!((x >> i) & 1)) continue;
        if(!basis[i]) { basis[i] = x; return; }
        x ^= basis[i];
    }
}
int maxXOR() {
    int res = 0;
    for(int i = 29; i >= 0; i--)
        res = max(res, res ^ basis[i]);
    return res;
}
```

🟡 Basis has at most log(MAX) elements. Finding max XOR of any subset = O(log MAX).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/11_linear_basis_xor_basis.cpp`

```cpp file="Bit Manipulation/Exercises/11_linear_basis_xor_basis.cpp"
```

#### 🎤 Interview Q&A

**❓ What is a linear basis and which questions does it answer?**

It is a small set of numbers whose XOR combinations are exactly the XOR values of all subsets of the input. Each basis vector has its own highest bit. To insert x, I go from the top bit down: if x has the bit and a vector for it exists, XOR x with it; if not, store x there. If x becomes 0, it was already representable. The basis has at most 60 elements for 60-bit numbers. It answers the maximum subset XOR, greedily from the top bit, the number of different XOR values, 2^size, and whether a value is reachable.

## 🔴 ADVANCED CP

### 12. SOS DP (Sum Over Subsets) 🔥

**Theory:** Compute f[mask] = sum of g[sub] for all submasks sub of mask. Naively O(3ⁿ). SOS DP does it in O(n · 2ⁿ) using DP over bits: for each bit position i, if bit i is set in mask, add contribution from mask with bit i cleared.

```cpp
// f[mask] = sum of g[sub] for all sub ⊆ mask
vector<int> f = g; // copy g into f
for(int i = 0; i < n; i++)          // for each bit
    for(int mask = 0; mask < (1<<n); mask++)  // for each mask
        if(mask >> i & 1)            // if bit i is set
            f[mask] += f[mask ^ (1<<i)]; // add subset without bit i
```

> 🔥 Used in: AND/OR/XOR convolutions, competitive programming with subsets, counting.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/12_sos_dp_sum_over_subsets.cpp`

```cpp file="Bit Manipulation/Exercises/12_sos_dp_sum_over_subsets.cpp"
```

#### 🎤 Interview Q&A

**❓ Why is the bit loop outside the mask loop in SOS DP?**

After processing bits 0 to i, F[mask] is the sum over submasks that may differ from the mask only in those bits. For bit i, a mask with the bit set adds F[mask without the bit], which already includes the differences in the lower bits. Every submask is therefore counted once. If the mask loop were outside, a submask that differs in two bits would be reached by two different orders and be counted twice.

### 13. FWHT (Fast Walsh-Hadamard Transform)

**Theory:** Like FFT but for bitwise convolutions (AND/OR/XOR). Transforms arrays so pointwise multiplication = convolution. O(n log n) where n = 2^k. Used when you need: c[k] = Σ a[i] \* b[j] where i op j = k (op = AND/OR/XOR).

```cpp
// XOR convolution using FWHT
void fwht(vector<int>& a, bool inv) {
    int n = a.size();
    for(int len = 1; len < n; len <<= 1)
        for(int i = 0; i < n; i += len<<1)
            for(int j = 0; j < len; j++) {
                int u = a[i+j], v = a[i+j+len];
                a[i+j] = u+v; a[i+j+len] = u-v;
            }
    if(inv) for(int& x : a) x /= n;
}
// XOR conv: fwht(a), fwht(b), pointwise multiply, fwht(c, true)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/13_fwht_xor_and_or_convolution.cpp`

```cpp file="Bit Manipulation/Exercises/13_fwht_xor_and_or_convolution.cpp"
```

### 14. Gray Code

**Theory:** Sequence of binary strings where adjacent codes differ by exactly 1 bit. n-bit Gray code has 2ⁿ strings. Formula: gray(i) = i ^ (i >> 1). Used in error correction, rotary encoders, Hamiltonian cycles on hypercubes.

```cpp
// i-th Gray code (0-indexed)
int gray(int i) { return i ^ (i >> 1); }

// Inverse: Gray code back to index
int grayInv(int g) {
    int n = 0;
    for(; g; g >>= 1) n ^= g;
    return n;
}

// Generate all n-bit Gray codes:
for(int i = 0; i < (1<<n); i++) cout << gray(i) << " ";
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/14_gray_code_encode_decode.cpp`

```cpp file="Bit Manipulation/Exercises/14_gray_code_encode_decode.cpp"
```

### 15. Built-in Functions

**Theory:** Hardware-optimized intrinsics that map to single CPU instructions. Much faster than manual bit loops.

```cpp
// Count set bits (popcount)
__builtin_popcount(n)    // int
__builtin_popcountll(n)  // long long

// Count trailing zeros (position of lowest set bit) __builtin_ctz(n)    // e.g. n=12(1100) → 2
__builtin_ctzll(n)

// Count leading zeros (from MSB)
__builtin_clz(n)    // e.g. n=1 → 31 (for 32-bit) __builtin_clzll(n)

// Find First Set (= ctz + 1, but 1-indexed)
__builtin_ffs(n)

// Parity (1 if odd number of set bits)
__builtin_parity(n)
```

> ⚡ All O(1) — single CPU instruction on modern hardware.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/15_builtin_bit_functions.cpp`

```cpp file="Bit Manipulation/Exercises/15_builtin_bit_functions.cpp"
```

## 🟣 MISCELLANEOUS

### 16. Binary Exponentiation (Fast Power) 🔥

**Theory:** Compute aᵇ mod m in O(log b) instead of O(b). Key insight: if bit i of b is set, multiply result by a^(2^i). Square a for each bit regardless. Total multiplications = number of bits in b = log b.

```cpp
long long binpow(long long a, long long b, long long mod) {
    long long res = 1; a %= mod;
    while(b > 0) {
        if(b & 1) res = res * a % mod;  // if current bit set
        a = a * a % mod;                // square the base
        b >>= 1;                        // move to next bit
    }
    return res;
}
```

🟡 Same idea extends to: matrix exponentiation, XOR exponentiation, graph exponentiation.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/16_binary_exponentiation_fast_power.cpp`

```cpp file="Bit Manipulation/Exercises/16_binary_exponentiation_fast_power.cpp"
```

### 17. Branchless Swap & Absolute Value

**Theory:** Avoid branch misprediction penalties using pure bit tricks.

XOR Swap — no temp variable needed:

```cpp
// XOR swap (works only if a and b are DIFFERENT variables/addresses!)
a ^= b;
b ^= a;  // b = original a
a ^= b;  // a = original b
```

**Branchless Absolute Value:**

```cpp
// Get sign mask: all 1s if negative, all 0s if positive
int branchlessAbs(int n) {
    int mask = n >> 31;      // arithmetic right shift: -1 if neg, 0 if pos
    return (n + mask) ^ mask; // equivalent to: neg→flip bits+1, pos→unchanged
}
```

**Branchless Min/Max:**

```cpp
int branchlessMin(int a, int b) { return b + ((a-b) & ((a-b) >> 31)); }
int branchlessMax(int a, int b) { return a - ((a-b) & ((a-b) >> 31)); }
```

> ⚠ XOR swap is mostly a curiosity now — compilers optimize regular swap better. But branchless abs/min/max is genuinely useful in hot loops.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Bit Manipulation/Exercises/17_branchless_operations_swap_abs_min_max.cpp`

```cpp file="Bit Manipulation/Exercises/17_branchless_operations_swap_abs_min_max.cpp"
```

#### 🎤 Interview Q&A

**❓ When is branchless code really faster?**

A branch is cheap when the processor predicts it correctly, and costs about 15 cycles when it does not. So branchless code helps when the condition is random, for example in partitioning random data or in binary search over a large array. When the branch is predictable, the normal version is equally fast and easier to read. Compilers already produce conditional moves for min, max and simple selections, so I measure before using such tricks.

## 📊 Master Reference Table

| Topic | Key Trick | Complexity |
|---|---|---|
| Set/Get/Clear/Toggle | OR / AND / AND\~ / XOR with mask | O(1) |
| Power of 2 | n & (n-1) == 0 | O(1) |
| Count set bits | Brian Kernighan / \_\_builtin\_popcount | O(k) / O(1) |
| Lowest set bit | n & (-n) | O(1) |
| Subset representation | bits as presence flags | O(1) per op |
| Iterate submasks | sub = (sub-1) & mask | O(3ⁿ) total |
| Bitmask DP | state = which items used | O(2ⁿ · n²) |
| Gosper's Hack | next k-bit number | O(1) per step |
| XOR unique element | XOR all → duplicates cancel | O(n) |
| XOR prefix sum | pre[r] ^ pre[l-1] | O(1) query |
| Linear Basis | Gaussian elim on bits | O(n log MAX) |
| SOS DP | O(n · 2ⁿ) subset sums | O(n · 2ⁿ) |
| FWHT | bitwise convolution | O(n log n) |
| Gray Code | i ^ (i>>1) | O(1) |
| Binary Exponentiation | square + multiply on bits | O(log b) |
| Branchless ops | arithmetic right shift trick | O(1) |

## ⚡ Essential Bit Tricks Cheat Sheet

```cpp
n & (n-1)      // clear lowest set bit
n & (-n)       // isolate lowest set bit
n | (n-1)      // set all bits below lowest set bit
~n & (n-1)     // bits below lowest set bit
(n >> i) & 1   // get bit i
n ^ (n-1)      // ones from bit 0 to lowest set bit (inclusive) n & ~(n-1)     // same as n & (-n)
!(n & (n-1))   // is power of 2
n >> 31        // sign mask (32-bit): -1 if neg, 0 if pos
(1LL << 62)    // use LL suffix to avoid overflow for bit 31+
```

