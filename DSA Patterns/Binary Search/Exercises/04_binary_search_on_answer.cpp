/*
=============================================================================
  BINARY SEARCH ON ANSWER
=============================================================================
  INTUITION:
  Instead of searching for a value IN an array, we binary search on the
  ANSWER SPACE (the range of possible answers).

  Pattern: "Can we achieve X?" is monotone:
    - If X is feasible, then any X' <= X (for minimize) is also feasible.
    - Binary search on X to find the MINIMUM feasible value.

  Classic example: "Allocate minimum pages" / "Painters partition" problem.
    Minimize the maximum pages any student reads, given K students and N books.

  Check function: canDo(mid) = can we split books into K groups each ≤ mid?
    This is a greedy check: assign books greedily, start a new student when
    current sum would exceed mid.

  Think: instead of figuring out the answer directly, guess X and verify
  "is X possible?" If yes, try smaller. If no, try larger.
  The answer space [lo, hi] itself becomes your search space.

  TC: O(n log(sum)) — log(sum) iterations, each checks in O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Check if we can divide books into at most k groups, each sum <= maxPages
bool canAllocate(vector<int>& books, int k, long long maxPages) {
    int students = 1;
    long long curSum = 0;
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i] > maxPages) return false; // single book exceeds limit
        if (curSum + books[i] > maxPages) {
            students++;
            curSum = books[i];
            if (students > k) return false;
        } else {
            curSum += books[i];
        }
    }
    return true;
}

int allocateBooks(vector<int>& books, int k) {
    long long lo = *max_element(books.begin(), books.end()); // at least max book
    long long hi = 0;
    for (int x : books) hi += x; // at most all books to one student
    int ans = (int)hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (canAllocate(books, k, mid)) {
            ans = (int)mid;
            hi = mid - 1; // try smaller
        } else {
            lo = mid + 1; // need larger
        }
    }
    return ans;
}

// Bonus: Koko eating bananas — find minimum speed k to finish in H hours
bool canFinish(vector<int>& piles, int speed, int H) {
    long long hours = 0;
    for (int p : piles) hours += (p + speed - 1) / speed; // ceil(p/speed)
    return hours <= H;
}

int kokoEating(vector<int>& piles, int H) {
    int lo = 1, hi = *max_element(piles.begin(), piles.end());
    int ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canFinish(piles, mid, H)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

int main() {
    cout << "===== Allocate Books =====\n";
    vector<int> books = {12, 34, 67, 90};
    cout << "Books: ";
    for (int x : books) cout << x << " ";
    cout << "\n";
    cout << "Min pages for 2 students: " << allocateBooks(books, 2) << "\n"; // 113
    cout << "Min pages for 3 students: " << allocateBooks(books, 3) << "\n"; // 101

    cout << "\n===== Koko Eating Bananas =====\n";
    vector<int> piles = {3, 6, 7, 11};
    int H = 8;
    cout << "Piles: ";
    for (int x : piles) cout << x << " ";
    cout << "\n";
    cout << "Min speed to finish in " << H << " hours: "
         << kokoEating(piles, H) << "\n"; // 4

    return 0;
}
