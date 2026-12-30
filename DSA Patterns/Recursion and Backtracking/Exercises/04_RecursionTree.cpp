/*
=============================================================================
    RECURSION PATTERN 4: RECURSION TREE
    Category: Recursion Basics
    Type: Analysis
=============================================================================
INTUITION:
  A Recursion Tree is a visual tool to analyze recursive algorithms:
  - Each NODE = one function call with its local cost f(n)
  - Each LEVEL = all calls at the same recursion depth
  - LEAVES = base cases
  - Total cost = sum of all node costs across all levels

  HOW TO ANALYZE:
    1. Draw the root with cost f(n)
    2. Add 'a' children each of size n/b with cost f(n/b)
    3. Repeat until base cases (leaves)
    4. Sum up costs per level, then across all levels

  KEY QUANTITIES:
    Tree height      = log_b(n)
    Number of leaves = a^(log_b n) = n^(log_b a)
    Cost at level k  = a^k * f(n / b^k)

  EXAMPLES:
    Merge Sort: T(n) = 2T(n/2) + cn
      Level 0: cn
      Level 1: 2 * c(n/2) = cn
      Level 2: 4 * c(n/4) = cn
      ...
      log2(n) levels, each costs cn → Total: cn*log(n) = O(n log n)

    Fibonacci (naive): T(n) = T(n-1) + T(n-2) + O(1)
      Binary tree of depth n → O(2^n) nodes → O(2^n)
*/

#include <bits/stdc++.h>
using namespace std;

// ---- Count actual recursive calls to illustrate branching ----

int callCount = 0;

// Merge Sort — recursion tree has log(n) levels, each level costs O(n)
void mergeSortCounted(vector<int>& arr, int lo, int hi, int depth = 0) {
    callCount++;
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortCounted(arr, lo, mid, depth + 1);
    mergeSortCounted(arr, mid+1, hi, depth + 1);
    // merge step (O(n) total per level)
    inplace_merge(arr.begin()+lo, arr.begin()+mid+1, arr.begin()+hi+1);
}

// Fibonacci naive — recursion tree has 2^n nodes
int fibCounted(int n, int depth = 0) {
    callCount++;
    if (n <= 1) return n;
    return fibCounted(n-1, depth+1) + fibCounted(n-2, depth+1);
}

// Binary Search — recursion tree is a single path, O(log n) nodes
int bsCounted(vector<int>& arr, int target, int lo, int hi) {
    callCount++;
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] < target) return bsCounted(arr, target, mid+1, hi);
    return bsCounted(arr, target, lo, mid-1);
}

// Print tree structure visually (small inputs)
void printRecursionTree(int n, int depth = 0, string prefix = "") {
    if (n <= 0) {
        cout << prefix << "leaf(0)\n";
        return;
    }
    cout << prefix << "fib(" << n << ") cost=O(1)\n";
    if (n > 1) {
        printRecursionTree(n-1, depth+1, prefix + "  L ");
        printRecursionTree(n-2, depth+1, prefix + "  R ");
    }
}

void printMergeSortTree(int n, int depth = 0, string prefix = "") {
    if (n <= 1) {
        cout << prefix << "[base n=" << n << "]\n";
        return;
    }
    int half = n / 2;
    cout << prefix << "mergeSort(n=" << n << ") merge cost=O(" << n << ")\n";
    printMergeSortTree(half, depth+1, prefix + "  L ");
    printMergeSortTree(n-half, depth+1, prefix + "  R ");
}

void analyzeRecurrences() {
    cout << "=== RECURRENCE ANALYSIS VIA TREE ===\n\n";

    cout << "1. T(n) = 2T(n/2) + O(n)  [Merge Sort]\n";
    cout << "   Levels: log2(n)    Cost per level: O(n)    Total: O(n log n)\n\n";

    cout << "2. T(n) = T(n-1) + T(n-2) + O(1)  [Fibonacci naive]\n";
    cout << "   Tree is exponential. Branching factor ~phi=1.618\n";
    cout << "   Total nodes ~phi^n → T(n) = O(phi^n) ≈ O(1.618^n)\n\n";

    cout << "3. T(n) = T(n/2) + O(1)  [Binary Search]\n";
    cout << "   Single path. Height = log2(n). Total: O(log n)\n\n";

    cout << "4. T(n) = 2T(n/2) + O(1)  [Binary Tree Traversal]\n";
    cout << "   Leaves = n. Level costs: O(1),O(2),O(4)... Total: O(n)\n\n";
}

int main() {
    analyzeRecurrences();

    cout << "=== CALL COUNTS (branching factor demo) ===\n\n";

    vector<int> arr8 = {5,2,8,1,9,3,7,4};
    callCount = 0;
    mergeSortCounted(arr8, 0, 7);
    cout << "Merge Sort (n=8): " << callCount << " recursive calls "
         << "(expected ~2n-1 = " << 2*8-1 << ")\n";

    for (int n = 1; n <= 10; n++) {
        callCount = 0;
        fibCounted(n);
        cout << "Fibonacci(" << n << "): " << callCount << " calls\n";
    }

    vector<int> sorted(16);
    iota(sorted.begin(), sorted.end(), 1);
    callCount = 0;
    bsCounted(sorted, 7, 0, 15);
    cout << "\nBinary Search (n=16): " << callCount << " calls "
         << "(expected log2(16)=" << (int)log2(16) << " or fewer)\n";

    cout << "\n=== VISUAL RECURSION TREE: fib(4) ===\n";
    printRecursionTree(4);

    cout << "\n=== VISUAL RECURSION TREE: mergeSort(n=8) ===\n";
    printMergeSortTree(8);

    return 0;
}
