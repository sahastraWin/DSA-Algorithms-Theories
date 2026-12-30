/*
=============================================================================
  XOR PREFIX SUM — Range XOR Queries in O(1)
=============================================================================
  INTUITION:
  Prefix XOR works just like prefix sum but with XOR instead of addition.

  Define prefix[i] = arr[0] ^ arr[1] ^ ... ^ arr[i-1]  (prefix[0] = 0).

  RANGE XOR query [l, r]:
    XOR of arr[l..r] = prefix[r+1] ^ prefix[l]

  WHY? prefix[r+1] ^ prefix[l]
       = (arr[0]^...^arr[r]) ^ (arr[0]^...^arr[l-1])
    The common prefix arr[0]..arr[l-1] cancels (X^X=0),
    leaving arr[l]..arr[r].

  Think: prefix XOR "accumulates" XOR from the left.
  To query a range, XOR two prefix values — the common part cancels out.
  It's the exact same idea as prefix sums but using XOR as the "addition."

  Build: TC: O(n), SC: O(n)
  Query: TC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct XORPrefixSum {
    vector<int> prefix;

    XORPrefixSum(vector<int>& arr) {
        int n = arr.size();
        prefix.resize(n + 1, 0);
        for (int i = 0; i < n; i++)
            prefix[i + 1] = prefix[i] ^ arr[i];
    }

    // Range XOR [l, r] inclusive, 0-indexed
    int query(int l, int r) {
        return prefix[r + 1] ^ prefix[l];
    }

    // XOR of entire array
    int total() {
        return prefix.back();
    }

    // Check if XOR of subarray [l, r] equals target
    bool hasXOR(int l, int r, int target) {
        return query(l, r) == target;
    }
};

// Count subarrays with XOR equal to k
int countSubarraysWithXOR(vector<int>& arr, int k) {
    unordered_map<int, int> freq;
    freq[0] = 1;
    int xorSoFar = 0, count = 0;
    for (int x : arr) {
        xorSoFar ^= x;
        // If xorSoFar ^ k = some previous prefix → subarray XOR = k
        count += freq[xorSoFar ^ k];
        freq[xorSoFar]++;
    }
    return count;
}

// Longest subarray with XOR = k
int longestSubarrayWithXOR(vector<int>& arr, int k) {
    unordered_map<int, int> firstOccurrence;
    firstOccurrence[0] = -1;
    int xorSoFar = 0, maxLen = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        xorSoFar ^= arr[i];
        int needed = xorSoFar ^ k;
        if (firstOccurrence.count(needed))
            maxLen = max(maxLen, i - firstOccurrence[needed]);
        if (!firstOccurrence.count(xorSoFar))
            firstOccurrence[xorSoFar] = i;
    }
    return maxLen;
}

int main() {
    vector<int> arr = {1, 5, 3, 7, 2, 8, 4};
    XORPrefixSum xps(arr);

    cout << "Array: ";
    for (int x : arr) cout << x << " "; cout << "\n";
    cout << "Prefix XOR: ";
    for (int p : xps.prefix) cout << p << " "; cout << "\n\n";

    cout << "===== Range XOR Queries =====\n";
    // All pairs
    int n = arr.size();
    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            int xorVal = xps.query(l, r);
            // Verify
            int expected = 0;
            for (int i = l; i <= r; i++) expected ^= arr[i];
            cout << "XOR[" << l << ".." << r << "] = " << xorVal;
            if (xorVal != expected) cout << " ERROR!";
            cout << "\n";
        }
    }

    cout << "\n===== Total XOR =====\n";
    cout << "XOR of entire array = " << xps.total() << "\n";

    cout << "\n===== Count Subarrays with XOR = k =====\n";
    vector<int> arr2 = {4, 2, 2, 6, 4};
    int k = 6;
    cout << "Array: "; for (int x : arr2) cout << x << " "; cout << "\n";
    cout << "Subarrays with XOR=" << k << ": " << countSubarraysWithXOR(arr2, k) << "\n"; // 4

    cout << "\n===== Longest Subarray with XOR = k =====\n";
    vector<int> arr3 = {1, 2, 3, 2, 1};
    k = 3;
    cout << "Array: "; for (int x : arr3) cout << x << " "; cout << "\n";
    cout << "Longest subarray with XOR=" << k << ": length="
         << longestSubarrayWithXOR(arr3, k) << "\n";

    return 0;
}
