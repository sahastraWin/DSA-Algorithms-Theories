/*
 * Largest Rectangle in Histogram - The Classic Hard Problem
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int largestRectangle(vector<int>& heights) {
    int n = heights.size();
    stack<int> st;
    int maxArea = 0;

    for (int i = 0; i <= n; i++) {
        // Use 0 as sentinel at the end to flush the stack
        int currHeight = (i == n) ? 0 : heights[i];

        while (!st.empty() && heights[st.top()] > currHeight) {
            int height = heights[st.top()];
            st.pop();

            // Width = distance between current PSE and NSE
            int width = st.empty() ? i : i - st.top() - 1;
            maxArea = max(maxArea, height * width);
        }

        st.push(i);
    }

    return maxArea;
}

// Dry run for [2, 1, 5, 6, 2, 3]:
// i=0: push 0.           stack: [0]
// i=1: h[1]=1 < h[0]=2, pop 0 → height=2, width=1(empty after pop? no, empty so width=1). area=2
//       push 1.           stack: [1]
// i=2: push 2.           stack: [1,2]
// i=3: push 3.           stack: [1,2,3]
// i=4: h[4]=2 < h[3]=6, pop 3 → height=6, width=4-2-1=1. area=6
//              h[4]=2 < h[2]=5, pop 2 → height=5, width=4-1-1=2. area=10 ✅
//       push 4.           stack: [1,4]
// i=5: push 5.           stack: [1,4,5]
// i=6 (sentinel 0):
//      pop 5 → height=3, width=6-4-1=1. area=3
//      pop 4 → height=2, width=6-1-1=4. area=8
//      pop 1 → height=1, width=6(empty). area=6
// maxArea = 10 ✅

int maximalRectangle(vector<vector<char>>& matrix) {
    if (matrix.empty()) return 0;
    int rows = matrix.size(), cols = matrix[0].size();
    vector<int> heights(cols, 0);
    int maxArea = 0;

    for (int r = 0; r < rows; r++) {
        // Build histogram heights for this row
        for (int c = 0; c < cols; c++) {
            heights[c] = (matrix[r][c] == '1') ? heights[c] + 1 : 0;
        }
        maxArea = max(maxArea, largestRectangle(heights));
    }

    return maxArea;
}

int main() {
    vector<int> h = {2, 1, 5, 6, 2, 3};
    assert(largestRectangle(h) == 10);
    vector<vector<char>> m = {{'1', '0', '1', '0', '0'}, {'1', '0', '1', '1', '1'}, {'1', '1', '1', '1', '1'}, {'1', '0', '0', '1', '0'}};
    assert(maximalRectangle(m) == 6);
    cout << "Largest Rectangle in Histogram: all checks passed\n";
    return 0;
}
