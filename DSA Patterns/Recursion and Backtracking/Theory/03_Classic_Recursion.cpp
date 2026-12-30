/*
 * Classic Recursion Problems
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Naive: O(n) multiplications
long long powerNaive(long long base, int exp) {
    if (exp == 0) return 1;
    return base * powerNaive(base, exp - 1);
}

// Fast: O(log n) using divide and conquer
long long power(long long base, int exp, long long mod) {
    if (exp == 0) return 1;

    if (exp % 2 == 0) {
        long long half = power(base, exp / 2, mod);
        return (half * half) % mod;          // even: base^n = (base^(n/2))^2
    } else {
        return (base * power(base, exp - 1, mod)) % mod;
// odd: base^n = base × base^(n-1)
    }
}
// Time: O(log n)  Space: O(log n)

void hanoi(int n, char from, char to, char aux) {
    if (n == 0) return;                           // base: no disks to move

    hanoi(n - 1, from, aux, to);                 // move n-1 disks to auxiliary
    cout << "Move disk " << n << " from " << from << " to " << to << "\n";
    hanoi(n - 1, aux, to, from);                 // move n-1 disks from aux to destination
}
// hanoi(3, 'A', 'C', 'B')
// Total moves = 2^n - 1
// Time: O(2^n)

void merge(vector<int>& arr, int lo, int mid, int hi) {
    vector<int> temp;
    int i = lo, j = mid + 1;

    while (i <= mid && j <= hi) {
        if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
        else                   temp.push_back(arr[j++]);
    }
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= hi)  temp.push_back(arr[j++]);

    for (int k = lo; k <= hi; k++)
        arr[k] = temp[k - lo];
}

void mergeSort(vector<int>& arr, int lo, int hi) {
    if (lo >= hi) return;                         // base case: 0 or 1 element

    int mid = lo + (hi - lo) / 2;
    mergeSort(arr, lo, mid);                      // sort left half
    mergeSort(arr, mid + 1, hi);                  // sort right half
    merge(arr, lo, mid, hi);                      // merge sorted halves
}
// Time: O(n log n), Space: O(n) merge + O(log n) stack

int binarySearch(vector<int>& arr, int target, int lo, int hi) {
    if (lo > hi) return -1;                       // base: search space empty

    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] < target) return binarySearch(arr, target, mid + 1, hi);
    return binarySearch(arr, target, lo, mid - 1);
}
// Time: O(log n), Space: O(log n) stack

void floodFill(vector<vector<int>>& image, int r, int c,
               int oldColor, int newColor) {
    int rows = image.size(), cols = image[0].size();

    // Base cases
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;  // out of bounds
    if (image[r][c] != oldColor) return;                    // wrong color
    if (image[r][c] == newColor) return;                    // already filled

    image[r][c] = newColor;                                 // fill current cell

    floodFill(image, r + 1, c, oldColor, newColor);
    floodFill(image, r - 1, c, oldColor, newColor);
    floodFill(image, r, c + 1, oldColor, newColor);
    floodFill(image, r, c - 1, oldColor, newColor);
}
// Time: O(rows × cols), Space: O(rows × cols) stack in worst case

int main() {
    assert(powerNaive(2, 10) == 1024 && power(2, 10, 1000) == 24);
    hanoi(2, 'A', 'C', 'B');
    vector<int> a = {5, 2, 4, 1, 3};
    mergeSort(a, 0, 4);
    assert((a == vector<int>{1, 2, 3, 4, 5}));
    assert(binarySearch(a, 4, 0, 4) == 3 && binarySearch(a, 9, 0, 4) == -1);
    cout << "Classic Recursion Problems: all checks passed\n";
    return 0;
}
