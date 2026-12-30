/*
 * Trapping Rain Water - Another Iconic Stack Problem
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int trapStack(vector<int>& height) {
    int n = height.size();
    stack<int> st;  // monotonic decreasing stack of indices
    int water = 0;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && height[i] > height[st.top()]) {
            int bottom = st.top(); st.pop();  // the "valley" floor

            if (st.empty()) break;  // no left wall

            int left = st.top();    // left wall
            int right = i;          // right wall

            int width = right - left - 1;
            int boundedHeight = min(height[left], height[right]) - height[bottom];
            water += width * boundedHeight;
        }
        st.push(i);
    }

    return water;
}

int trapTwoPointer(vector<int>& height) {
    int lo = 0, hi = (int)height.size() - 1;
    int leftMax = 0, rightMax = 0;
    int water = 0;

    while (lo <= hi) {
        if (height[lo] <= height[hi]) {
            if (height[lo] >= leftMax)
                leftMax = height[lo];
            else
                water += leftMax - height[lo];
            lo++;
        } else {
            if (height[hi] >= rightMax)
                rightMax = height[hi];
            else
                water += rightMax - height[hi];
            hi--;
        }
    }

    return water;
}

int main() {
    vector<int> h = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    assert(trapStack(h) == 6 && trapTwoPointer(h) == 6);
    cout << "Trapping Rain Water: all checks passed\n";
    return 0;
}
