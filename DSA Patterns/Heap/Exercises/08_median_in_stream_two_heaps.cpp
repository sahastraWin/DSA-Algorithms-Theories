/*
=============================================================================
  MEDIAN IN A STREAM — Two-Heap Technique
=============================================================================
  Category      : Advanced CP
  Function      : Maintain the running median as elements are inserted.
  Algorithm Type: Two-Heap Logic

  INTUITION:
  Split the data into two halves:
    MAX-HEAP (lo): stores the LOWER half  → top = max of lower half
    MIN-HEAP (hi): stores the UPPER half  → top = min of upper half

  INVARIANTS:
    1. lo.size() == hi.size()  OR  lo.size() == hi.size() + 1
       (lo always has equal or one more element)
    2. lo.top() <= hi.top()
       (every element in lower half ≤ every element in upper half)

  MEDIAN:
    If sizes equal:  (lo.top() + hi.top()) / 2.0
    If lo is bigger: lo.top()

  INSERT x:
    Push to lo first (for easy comparison).
    Balance: if lo.top() > hi.top() → move lo's max to hi.
    Rebalance sizes if needed.

  TC: O(log n) per insert, O(1) for median
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct MedianFinder {
    priority_queue<int>                          lo; // max-heap: lower half
    priority_queue<int, vector<int>, greater<int>> hi; // min-heap: upper half

    void addNum(int num) {
        lo.push(num);
        // Maintain invariant: lo.top() <= hi.top()
        if (!hi.empty() && lo.top() > hi.top()) {
            hi.push(lo.top());
            lo.pop();
        }
        // Rebalance sizes: lo can have at most 1 more than hi
        if ((int)lo.size() > (int)hi.size() + 1) {
            hi.push(lo.top());
            lo.pop();
        } else if ((int)hi.size() > (int)lo.size()) {
            lo.push(hi.top());
            hi.pop();
        }
    }

    double findMedian() const {
        if (lo.size() == hi.size())
            return (lo.top() + hi.top()) / 2.0;
        return lo.top(); // lo has one extra
    }

    void print() const {
        cout << "  lo(max-heap): ";
        auto lo2 = lo;
        while (!lo2.empty()) { cout << lo2.top() << " "; lo2.pop(); }
        cout << "\n  hi(min-heap): ";
        auto hi2 = hi;
        while (!hi2.empty()) { cout << hi2.top() << " "; hi2.pop(); }
        cout << "\n";
    }
};

// Sliding Window Median
vector<double> slidingWindowMedian(vector<int>& nums, int k) {
    multiset<int> lo_set, hi_set; // sorted sets as balanced halves
    vector<double> result;

    auto rebalance = [&]() {
        while (lo_set.size() > hi_set.size() + 1) {
            hi_set.insert(*lo_set.rbegin());
            lo_set.erase(lo_set.find(*lo_set.rbegin()));
        }
        while (hi_set.size() > lo_set.size()) {
            lo_set.insert(*hi_set.begin());
            hi_set.erase(hi_set.begin());
        }
        if (!lo_set.empty() && !hi_set.empty() && *lo_set.rbegin() > *hi_set.begin()) {
            int lv = *lo_set.rbegin(), hv = *hi_set.begin();
            lo_set.erase(lo_set.find(lv));
            hi_set.erase(hi_set.begin());
            lo_set.insert(hv);
            hi_set.insert(lv);
        }
    };

    auto getMedian = [&]() -> double {
        if (lo_set.size() == hi_set.size())
            return (*lo_set.rbegin() + *hi_set.begin()) / 2.0;
        return *lo_set.rbegin();
    };

    for (int i = 0; i < (int)nums.size(); i++) {
        // Add new element
        if (lo_set.empty() || nums[i] <= *lo_set.rbegin())
            lo_set.insert(nums[i]);
        else
            hi_set.insert(nums[i]);
        rebalance();

        // Remove outgoing element if window full
        if (i >= k) {
            int out = nums[i - k];
            if (lo_set.count(out)) lo_set.erase(lo_set.find(out));
            else                   hi_set.erase(hi_set.find(out));
            rebalance();
        }

        if (i >= k - 1) result.push_back(getMedian());
    }
    return result;
}

int main() {
    cout << "===== Median in a Stream =====\n";
    MedianFinder mf;
    vector<int> stream = {5, 3, 8, 4, 9, 1, 6, 2, 7};
    for (int x : stream) {
        mf.addNum(x);
        cout << "add(" << x << ") → median=" << fixed << setprecision(1)
             << mf.findMedian() << "\n";
    }

    cout << "\n===== Heap State Visualization =====\n";
    MedianFinder mf2;
    for (int x : {2, 3, 4, 1, 5}) {
        mf2.addNum(x);
        cout << "After add(" << x << "):\n";
        mf2.print();
        cout << "  Median = " << fixed << setprecision(1) << mf2.findMedian() << "\n";
    }

    cout << "\n===== Even vs Odd Count =====\n";
    MedianFinder mf3;
    vector<int> data = {1, 7, 3, 9, 5};
    cout << "Inserting: ";
    for (int x : data) {
        mf3.addNum(x);
        cout << x << " ";
    }
    cout << "\n";
    cout << "5 elements (odd) → median = " << mf3.findMedian() << " (expect 5)\n";
    mf3.addNum(4);
    cout << "6 elements (even, added 4) → median = " << mf3.findMedian() << " (expect 4.5)\n";

    cout << "\n===== Sliding Window Median =====\n";
    vector<int> arr = {1, 3, -1, -3, 5, 3, 6, 7};
    auto medians = slidingWindowMedian(arr, 3);
    cout << "Array: "; for (int x : arr) cout << x << " "; cout << "\n";
    cout << "Window medians (k=3): ";
    for (double m : medians) cout << fixed << setprecision(1) << m << " ";
    cout << "\n(expect: 1.0 -1.0 -1.0 3.0 5.0 6.0)\n";

    cout << "\n===== Stress Test =====\n";
    MedianFinder mfStress;
    vector<int> sorted_check;
    for (int x : {4,2,6,1,5,3,7}) {
        mfStress.addNum(x);
        sorted_check.push_back(x);
        sort(sorted_check.begin(), sorted_check.end());
        int n = sorted_check.size();
        double expected = (n % 2 == 1)
            ? sorted_check[n/2]
            : (sorted_check[n/2-1] + sorted_check[n/2]) / 2.0;
        double got = mfStress.findMedian();
        cout << "add(" << x << "): got=" << got << " expected=" << expected
             << (abs(got-expected) < 1e-9 ? " ✓" : " ✗") << "\n";
    }

    return 0;
}
