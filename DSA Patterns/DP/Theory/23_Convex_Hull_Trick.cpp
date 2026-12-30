/*
 * Convex Hull Trick
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Convex Hull Trick — lines y = m*x + b, query minimum at x
struct Line {
    long long m, b;
    long long eval(long long x) { return m * x + b; }
};

struct CHT {
    deque<Line> hull;

    bool bad(Line l1, Line l2, Line l3) {
        // l2 is never optimal if intersection of l1,l3 is below l2
        return (__int128)(l3.b - l1.b) * (l1.m - l2.m)
             <= (__int128)(l2.b - l1.b) * (l1.m - l3.m);
    }

    void addLine(long long m, long long b) {
        Line l = {m, b};
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull[hull.size()-1], l))
            hull.pop_back();
        hull.push_back(l);
    }

    // Query minimum (for monotone x — use pointer trick)
    long long queryMin(long long x) {
        while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x))
            hull.pop_front();
        return hull[0].eval(x);
    }
};

int main() {
    CHT h;                                  // slopes decreasing, queries increasing
    h.addLine(5, 0); h.addLine(3, 4); h.addLine(1, 20);
    assert(h.queryMin(1) == 5 && h.queryMin(4) == 16 && h.queryMin(10) == 30);
    cout << "Convex Hull Trick: all checks passed\n";
    return 0;
}
