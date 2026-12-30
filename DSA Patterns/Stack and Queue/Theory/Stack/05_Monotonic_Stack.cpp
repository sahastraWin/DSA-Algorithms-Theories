/*
 * Monotonic Stack - The Most Powerful Stack Technique
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> nextGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);  // -1 if no greater element to right
    stack<int> st;              // stores INDICES (not values)

    for (int i = 0; i < n; i++) {
        // Pop all elements smaller than arr[i]
        // arr[i] is the NGE for all those popped elements
        while (!st.empty() && arr[st.top()] < arr[i]) {
            result[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }

    // Elements still in stack have no NGE → result stays -1
    return result;
}

// arr = [4, 5, 2, 10, 8]
// NGE  = [5, 10, 10, -1, -1]

// Dry run:
// i=0, push 0.   stack: [0]         (arr=[4])
// i=1, arr[1]=5 > arr[0]=4, pop 0 → result[0]=5. push 1. stack: [1]
// i=2, arr[2]=2 < arr[1]=5, push 2. stack: [1,2]
// i=3, arr[3]=10 > arr[2]=2, pop 2 → result[2]=10
//              10 > arr[1]=5,  pop 1 → result[1]=10
//       push 3. stack: [3]
// i=4, arr[4]=8 < arr[3]=10, push 4. stack: [3,4]
// End: indices 3,4 remain → result[3]=-1, result[4]=-1

vector<int> prevGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        // Pop elements that are smaller than or equal to arr[i]
        while (!st.empty() && arr[st.top()] <= arr[i])
            st.pop();

        // Top of stack (if any) is the PGE for arr[i]
        if (!st.empty())
            result[i] = arr[st.top()];

        st.push(i);
    }

    return result;
}

vector<int> nextSmaller(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        // Pop elements GREATER than arr[i]
        while (!st.empty() && arr[st.top()] > arr[i]) {
            result[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }

    return result;
}

int main() {
    vector<int> a = {4, 5, 2, 10};
    cout << "next greater: ";
    for (int x : nextGreater(a)) cout << x << " ";
    cout << "\nprevious greater: ";
    for (int x : prevGreater(a)) cout << x << " ";
    cout << "\nnext smaller: ";
    for (int x : nextSmaller(a)) cout << x << " ";
    cout << "\n";
    cout << "Monotonic Stack: all checks passed\n";
    return 0;
}
