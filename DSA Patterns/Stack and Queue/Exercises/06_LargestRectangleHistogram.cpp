/*
=============================================================================
QUESTION:
    Given an array of non-negative integers representing bar heights in a
    histogram (each bar has width 1), find the area of the LARGEST RECTANGLE
    that can be formed within the histogram.
    Also solve: Maximal Rectangle in a binary matrix (LeetCode 85).

INTUITION:
    LARGEST RECTANGLE IN HISTOGRAM:
      For each bar at index i with height h[i], the widest rectangle
      using h[i] as the limiting height extends:
        LEFT  until we hit a bar shorter than h[i]
        RIGHT until we hit a bar shorter than h[i]
      Area = h[i] * (right_boundary - left_boundary - 1).

    MONOTONIC STACK APPROACH (O(n)):
      Maintain an INCREASING stack of indices (heights are non-decreasing).
      When we encounter h[i] < h[stack.top()]:
        The top bar cannot extend further right (blocked by h[i]).
        Pop index k. Its:
          right boundary = i
          left boundary  = new stack.top() (or -1 if stack empty)
          width          = right - left - 1
          area           = h[k] * width
      Push i after popping.

      After the loop, remaining bars in stack extend all the way to the right.
      Process them similarly with right_boundary = n.

    TRICK: Append a 0-height bar at the end to flush all remaining bars.

    MAXIMAL RECTANGLE IN BINARY MATRIX:
      For each row, build a "histogram" where each column's height is the
      number of consecutive 1s ending at that row (0 resets the count).
      Then apply largestRectangleHistogram on each row's histogram.

    WATER TRAPPING (bonus — same monotonic stack idea):
      Traps water between taller bars.

TC: Histogram → O(n) | Matrix → O(R*C)
SC: O(n) stack
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Largest Rectangle in Histogram
int largestRectangleHistogram(vector<int>& heights) {
    int n = heights.size();
    stack<int> st;   // increasing stack of indices
    int maxArea = 0;

    for (int i = 0; i <= n; i++) {
        // Sentinel: when i == n, treat height as 0 to flush all bars
        int curH = (i == n) ? 0 : heights[i];

        while (!st.empty() && heights[st.top()] > curH) {
            int h   = heights[st.top()]; st.pop();
            int left  = st.empty() ? -1 : st.top();
            int width = i - left - 1;
            maxArea = max(maxArea, h * width);
        }
        st.push(i);
    }
    return maxArea;
}

// Maximal Rectangle in Binary Matrix
int maximalRectangle(vector<vector<char>>& matrix) {
    if (matrix.empty()) return 0;
    int R = matrix.size(), C = matrix[0].size();
    vector<int> heights(C, 0);
    int maxArea = 0;

    for (int i = 0; i < R; i++) {
        // Build histogram for this row
        for (int j = 0; j < C; j++) {
            heights[j] = (matrix[i][j] == '1') ? heights[j] + 1 : 0;
        }
        maxArea = max(maxArea, largestRectangleHistogram(heights));
    }
    return maxArea;
}

// Trapping Rain Water (bonus — monotonic stack variant)
int trapWater(vector<int>& height) {
    int n = height.size();
    stack<int> st;
    int water = 0;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && height[st.top()] < height[i]) {
            int bottom = height[st.top()]; st.pop();
            if (st.empty()) break;
            int left  = st.top();
            int h     = min(height[left], height[i]) - bottom;
            int w     = i - left - 1;
            water += h * w;
        }
        st.push(i);
    }
    return water;
}

// Alternative: Two-pointer for rain water (O(1) space)
int trapWaterTwoPtr(vector<int>& height) {
    int left = 0, right = (int)height.size() - 1;
    int leftMax = 0, rightMax = 0, water = 0;

    while (left < right) {
        if (height[left] < height[right]) {
            if (height[left] >= leftMax) leftMax = height[left];
            else water += leftMax - height[left];
            left++;
        } else {
            if (height[right] >= rightMax) rightMax = height[right];
            else water += rightMax - height[right];
            right--;
        }
    }
    return water;
}

int main() {
    cout << "=== Largest Rectangle in Histogram ===\n";
    vector<vector<int>> histograms = {
        {2, 1, 5, 6, 2, 3},
        {2, 4},
        {1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1},
        {0, 0, 0, 0}
    };
    vector<int> expected = {10, 4, 9, 9, 0};

    for (int i = 0; i < (int)histograms.size(); i++) {
        cout << "  Heights: ";
        for (int x : histograms[i]) cout << x << " ";
        cout << "→ max area = " << largestRectangleHistogram(histograms[i])
             << "  (expected " << expected[i] << ")\n";
    }

    cout << "\n=== Maximal Rectangle in Binary Matrix ===\n";
    vector<vector<char>> mat = {
        {'1','0','1','0','0'},
        {'1','0','1','1','1'},
        {'1','1','1','1','1'},
        {'1','0','0','1','0'}
    };
    cout << "  Matrix 4x5 → max rectangle = " << maximalRectangle(mat) << "\n"; // 6

    cout << "\n=== Trapping Rain Water ===\n";
    vector<vector<int>> waters = {
        {0,1,0,2,1,0,1,3,2,1,2,1},
        {4,2,0,3,2,5}
    };
    for (auto& h : waters) {
        cout << "  Heights: ";
        for (int x : h) cout << x << " ";
        cout << "\n  → Stack:   " << trapWater(h)
             << "\n  → TwoPtr: " << trapWaterTwoPtr(h) << "\n";
    }
    // Expected: 6, 9

    return 0;
}
