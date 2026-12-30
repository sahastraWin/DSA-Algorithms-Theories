/*
 * Sliding Window Maximum - The Deque Masterpiece
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> maxSlidingWindow(vector<int>& arr, int k) {
    int n = arr.size();
    vector<int> result;
    deque<int> dq;  // stores INDICES, front = index of current maximum

    for (int i = 0; i < n; i++) {
        // ─────────────────────────────────────────
        // Remove elements outside the window
        // ─────────────────────────────────────────
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();

        // ─────────────────────────────────────────
        // Remove elements smaller than arr[i] from back
        // They can NEVER be the maximum of any future window
        // (arr[i] is newer AND larger — strictly dominates them)
        // ─────────────────────────────────────────
        while (!dq.empty() && arr[dq.back()] < arr[i])
            dq.pop_back();

        dq.push_back(i);

        // Window is full — record maximum (front of deque)
        if (i >= k - 1)
            result.push_back(arr[dq.front()]);
    }

    return result;
}

// arr = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
// res = [3,  3,  5,  5, 6, 7]

// Dry run:
// i=0: dq=[] → push 0. dq=[0]
// i=1: arr[1]=3 > arr[0]=1 → pop 0, push 1. dq=[1]
// i=2: arr[2]=-1 < arr[1]=3 → push 2. dq=[1,2]. window full → result=[3]
// i=3: arr[3]=-3 < arr[2]=-1 → push 3. dq=[1,2,3]. front=1 valid → result=[3,3]
// i=4: arr[4]=5 > arr[3]=-3 → pop 3
//              5 > arr[2]=-1 → pop 2
//              5 > arr[1]=3  → pop 1. push 4. dq=[4]. front=4 valid → result=[3,3,5]
// i=5: arr[5]=3 < arr[4]=5. push 5. dq=[4,5]. front=4 valid → result=[3,3,5,5]
// i=6: arr[6]=6 > arr[5]=3 → pop 5
//              6 > arr[4]=5 → pop 4. push 6. dq=[6]. result=[3,3,5,5,6]
// i=7: arr[7]=7 > arr[6]=6 → pop 6. push 7. dq=[7]. result=[3,3,5,5,6,7] ✅

vector<int> minSlidingWindow(vector<int>& arr, int k) {
    int n = arr.size();
    vector<int> result;
    deque<int> dq;  // monotonic INCREASING deque

    for (int i = 0; i < n; i++) {
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();

        // Pop elements LARGER than arr[i] (not the minimum anymore)
        while (!dq.empty() && arr[dq.back()] > arr[i])
            dq.pop_back();

        dq.push_back(i);

        if (i >= k - 1)
            result.push_back(arr[dq.front()]);
    }

    return result;
}

int main() {
    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    assert((maxSlidingWindow(a, 3) == vector<int>{3, 3, 5, 5, 6, 7}));
    assert((minSlidingWindow(a, 3) == vector<int>{-1, -3, -3, -3, 3, 3}));
    cout << "Sliding Window Maximum: all checks passed\n";
    return 0;
}
