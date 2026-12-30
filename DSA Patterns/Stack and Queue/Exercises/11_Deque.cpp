/*
=============================================================================
QUESTION:
    Implement a Deque (Double-Ended Queue) supporting O(1) insert/delete
    at both front and back. Apply it to:
    1. Palindrome checking using deque
    2. Sliding window maximum using deque
    3. LRU Cache simulation using deque + map

INTUITION:
    A DEQUE combines a stack (LIFO from one end) and a queue (FIFO) into
    one structure. Both ends are equally accessible.

    OPERATIONS (all O(1)):
      pushFront(x)   → add at front
      pushBack(x)    → add at back
      popFront()     → remove from front
      popBack()      → remove from back
      peekFront()    → view front
      peekBack()     → view back

    PALINDROME CHECK:
      Push all characters. Then pop one from front and one from back.
      They must match. Continue until deque has 0 or 1 elements.

    SLIDING WINDOW MAXIMUM (key application):
      Window size k. Find max in each window of size k.
      MONOTONIC DEQUE: maintain a deque of indices with DECREASING values.
        New element x at index i:
          Remove from BACK all indices j where arr[j] <= arr[i] (x dominates them).
          Push i to BACK.
          Remove from FRONT any index j that is out of window (j < i - k + 1).
        deque.front() = index of the maximum in current window.

      WHY DEQUE (not stack)?
        We need to remove old elements from FRONT (out of window).
        We need to remove dominated elements from BACK.
        → Need both-end access.

    AMORTIZED O(1) per element:
      Each element is pushed and popped at most once → O(n) total.

TC: pushFront/Back, popFront/Back → O(1) | Sliding window max → O(n)
SC: O(k) for window | O(n) for deque
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Custom Deque using circular array
struct MyDeque {
    vector<int> arr;
    int front_idx, rear_idx, cnt, cap;

    MyDeque(int cap) : arr(cap * 2), front_idx(cap), rear_idx(cap - 1), cnt(0), cap(cap * 2) {}

    bool isEmpty() { return cnt == 0; }

    void pushFront(int x) {
        front_idx = (front_idx - 1 + cap) % cap;
        arr[front_idx] = x;
        cnt++;
    }
    void pushBack(int x) {
        rear_idx = (rear_idx + 1) % cap;
        arr[rear_idx] = x;
        cnt++;
    }
    void popFront() { if (!isEmpty()) { front_idx = (front_idx + 1) % cap; cnt--; } }
    void popBack()  { if (!isEmpty()) { rear_idx = (rear_idx - 1 + cap) % cap; cnt--; } }
    int  peekFront(){ return arr[front_idx]; }
    int  peekBack() { return arr[rear_idx]; }
    int  size()     { return cnt; }
};

// 1. Palindrome check using deque
bool isPalindrome(const string& s) {
    deque<char> dq;
    for (int i = 0; i < (int)s.size(); i++) dq.push_back(s[i]);

    while (dq.size() > 1) {
        if (dq.front() != dq.back()) return false;
        dq.pop_front();
        dq.pop_back();
    }
    return true;
}

// 2. Sliding Window Maximum using monotonic deque
vector<int> slidingWindowMax(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> result;
    deque<int> dq;   // stores INDICES, values are DECREASING

    for (int i = 0; i < n; i++) {
        // Remove indices out of window from front
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();
        // Remove smaller elements from back (nums[i] dominates them)
        while (!dq.empty() && nums[dq.back()] <= nums[i])
            dq.pop_back();
        dq.push_back(i);
        // Record result once we have our first full window
        if (i >= k - 1)
            result.push_back(nums[dq.front()]);
    }
    return result;
}

// 3. Sliding Window Minimum (same, but opposite comparison)
vector<int> slidingWindowMin(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> result;
    deque<int> dq;   // stores INDICES, values are INCREASING

    for (int i = 0; i < n; i++) {
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();
        while (!dq.empty() && nums[dq.back()] >= nums[i])
            dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1)
            result.push_back(nums[dq.front()]);
    }
    return result;
}

// 4. Maximum of all subarrays of size k
// (same as sliding window max — just labelled differently)
void printVec(const string& name, vector<int>& v) {
    cout << "  " << name << ": ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

int main() {
    cout << "=== Deque Operations ===\n";
    deque<int> dq;
    dq.push_back(1);  dq.push_back(2);  dq.push_back(3);
    dq.push_front(0); dq.push_front(-1);
    cout << "  Deque (front→back): ";
    for (int x : dq) cout << x << " ";
    cout << "\n";
    cout << "  pop_front → " << dq.front(); dq.pop_front(); cout << "\n";
    cout << "  pop_back  → " << dq.back();  dq.pop_back();  cout << "\n";

    cout << "\n=== Palindrome Check ===\n";
    vector<string> words = {"racecar", "hello", "madam", "level", "world"};
    for (const string& w : words)
        cout << "  \"" << w << "\" → " << (isPalindrome(w) ? "PALINDROME" : "NOT") << "\n";

    cout << "\n=== Sliding Window Maximum ===\n";
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    cout << "  Array: ";
    for (int x : nums) cout << x << " ";
    cout << "\n";
    for (int k = 1; k <= 4; k++) {
        auto res = slidingWindowMax(nums, k);
        cout << "  k=" << k << " max: ";
        for (int x : res) cout << x << " ";
        cout << "\n";
    }
    // k=3: 3 3 5 5 6 7

    cout << "\n=== Sliding Window Minimum ===\n";
    vector<int> nums2 = {8, 5, 10, 7, 9, 4, 15, 12, 90, 13};
    auto minRes = slidingWindowMin(nums2, 4);
    printVec("k=4 min", minRes); // 5 5 7 4 4 4 12

    return 0;
}
