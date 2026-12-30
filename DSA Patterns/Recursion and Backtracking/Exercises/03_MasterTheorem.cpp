/*
=============================================================================
    RECURSION PATTERN 3: MASTER THEOREM
    Category: Recursion Basics
    Type: Theory
=============================================================================
INTUITION:
  The Master Theorem provides a cookbook for solving recurrences of the form:
    T(n) = a * T(n/b) + f(n)
  where:
    a  = number of subproblems (a >= 1)
    b  = factor by which problem size shrinks (b > 1)
    f(n) = cost of work done OUTSIDE recursive calls (divide + combine)

  THREE CASES (compare f(n) to n^(log_b a)):
    Let c = log_b(a)  [the "critical exponent"]

    CASE 1: f(n) = O(n^(c-ε)) for some ε > 0
      → Recursion DOMINATES: T(n) = Θ(n^c)
      Example: Binary search tree operations in full recursion

    CASE 2: f(n) = Θ(n^c * log^k n)  for k >= 0
      → BALANCED: T(n) = Θ(n^c * log^(k+1) n)
      Most common: k=0 → T(n) = Θ(n^c * log n)
      Example: Merge Sort: T(n)=2T(n/2)+O(n), c=1, T(n)=Θ(n log n)

    CASE 3: f(n) = Ω(n^(c+ε)) for some ε > 0, AND regularity condition
      → Work at ROOT DOMINATES: T(n) = Θ(f(n))
      Example: T(n) = T(n/2) + n → T(n) = Θ(n)

  COMMON RECURRENCES (memorize these):
    T(n) = 2T(n/2) + O(n)      → O(n log n)   [Merge Sort]
    T(n) = 2T(n/2) + O(1)      → O(n)         [Binary Tree traversal]
    T(n) = T(n/2)  + O(1)      → O(log n)     [Binary Search]
    T(n) = T(n/2)  + O(n)      → O(n)         [Quickselect avg]
    T(n) = 4T(n/2) + O(n)      → O(n^2)       [Karatsuba sub-optimal]
    T(n) = 3T(n/2) + O(n^1.58) → O(n^1.58)   [Karatsuba]
    T(n) = 8T(n/2) + O(n^2)    → O(n^3)       [Naive matrix multiply]
    T(n) = 7T(n/2) + O(n^2)    → O(n^2.81)    [Strassen]
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// DEMONSTRATED ALGORITHMS WITH THEIR MASTER THEOREM ANALYSIS
// ============================================================

// 1. BINARY SEARCH — T(n) = T(n/2) + O(1) → O(log n)
//    a=1, b=2, c=log2(1)=0, f(n)=O(1)=O(n^0) → Case 2 → O(log n)
int binarySearch(vector<int>& arr, int target, int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] < target) return binarySearch(arr, target, mid + 1, hi);
    return binarySearch(arr, target, lo, mid - 1);
}

// 2. MERGE SORT — T(n) = 2T(n/2) + O(n) → O(n log n)
//    a=2, b=2, c=log2(2)=1, f(n)=O(n)=O(n^1) → Case 2 → O(n log n)
void merge(vector<int>& arr, int lo, int mid, int hi) {
    vector<int> L(arr.begin()+lo, arr.begin()+mid+1);
    vector<int> R(arr.begin()+mid+1, arr.begin()+hi+1);
    int i=0, j=0, k=lo;
    while (i<(int)L.size() && j<(int)R.size())
        arr[k++] = (L[i]<=R[j]) ? L[i++] : R[j++];
    while (i<(int)L.size()) arr[k++] = L[i++];
    while (j<(int)R.size()) arr[k++] = R[j++];
}
void mergeSort(vector<int>& arr, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeSort(arr, lo, mid);
    mergeSort(arr, mid+1, hi);
    merge(arr, lo, mid, hi);
}

// 3. BINARY TREE TRAVERSAL — T(n) = 2T(n/2) + O(1) → O(n)
//    a=2, b=2, c=1, f(n)=O(1)=O(n^0) → Case 1 → O(n^1) = O(n)
struct TreeNode { int val; TreeNode *left, *right; TreeNode(int v):val(v),left(nullptr),right(nullptr){} };
int sumTree(TreeNode* node) {
    if (!node) return 0;
    return node->val + sumTree(node->left) + sumTree(node->right); // T(n)=2T(n/2)+O(1)
}

// 4. POWER FUNCTION — T(n) = T(n/2) + O(1) → O(log n)
long long fastPow(long long b, int e) {
    if (e == 0) return 1;
    long long half = fastPow(b, e/2);
    return (e%2 == 0) ? half*half : b*half*half;
}

// 5. KARATSUBA MULTIPLICATION — T(n) = 3T(n/2) + O(n) → O(n^1.585)
//    a=3, b=2, c=log2(3)≈1.585, f(n)=O(n) < O(n^1.585) → Case 1 → O(n^1.585)
long long karatsuba(long long x, long long y) {
    if (x < 10 || y < 10) return x * y;
    int n = max(to_string(x).size(), to_string(y).size());
    int half = n / 2;
    long long p = (long long)pow(10, half);
    long long a = x / p, b = x % p;
    long long c = y / p, d = y % p;
    long long ac = karatsuba(a, c);
    long long bd = karatsuba(b, d);
    long long abcd = karatsuba(a + b, c + d) - ac - bd;
    return ac * p * p + abcd * p + bd;
}

void printMasterTheoremSummary() {
    cout << "\n=== MASTER THEOREM REFERENCE ===\n";
    cout << "T(n) = a*T(n/b) + f(n)   where c = log_b(a)\n\n";
    cout << "  Algorithm             | Recurrence            | Case | TC\n";
    cout << "  ----------------------|-----------------------|------|------------------\n";
    cout << "  Binary Search         | T(n/2)   + O(1)       |  2   | O(log n)\n";
    cout << "  Merge Sort            | 2T(n/2)  + O(n)       |  2   | O(n log n)\n";
    cout << "  Quick Sort (avg)      | 2T(n/2)  + O(n)       |  2   | O(n log n)\n";
    cout << "  Binary Tree traversal | 2T(n/2)  + O(1)       |  1   | O(n)\n";
    cout << "  Naive Matrix Mul      | 8T(n/2)  + O(n^2)     |  1   | O(n^3)\n";
    cout << "  Strassen Matrix Mul   | 7T(n/2)  + O(n^2)     |  1   | O(n^2.807)\n";
    cout << "  Karatsuba             | 3T(n/2)  + O(n)       |  1   | O(n^1.585)\n";
    cout << "  Quick Select (avg)    | T(n/2)   + O(n)       |  3   | O(n)\n";
}

int main() {
    cout << "=== BINARY SEARCH — O(log n) ===\n";
    vector<int> arr = {1,3,5,7,9,11,13,15,17,19};
    cout << "  Search 7: index " << binarySearch(arr, 7, 0, arr.size()-1) << "\n"; // 3
    cout << "  Search 4: index " << binarySearch(arr, 4, 0, arr.size()-1) << "\n"; // -1

    cout << "\n=== MERGE SORT — O(n log n) ===\n";
    vector<int> v = {5,2,8,1,9,3,7,4,6};
    mergeSort(v, 0, v.size()-1);
    cout << "  Sorted: ";
    for (int x : v) cout << x << " ";
    cout << "\n";

    cout << "\n=== FAST POWER — O(log n) ===\n";
    cout << "  2^20 = " << fastPow(2, 20) << "\n"; // 1048576

    cout << "\n=== KARATSUBA — O(n^1.585) ===\n";
    cout << "  1234 * 5678 = " << karatsuba(1234, 5678) << "\n"; // 7006652

    printMasterTheoremSummary();

    return 0;
}
