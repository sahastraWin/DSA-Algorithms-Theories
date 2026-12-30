/*
=============================================================================
  BINARY SEARCH ON CONVEX HULL (Tangent Finding)
=============================================================================
  INTUITION:
  Given a convex polygon with vertices sorted by x-coordinate (or angle),
  we can binary search on it to find:
    - The vertex with maximum y (or dot product with a direction vector).
    - A tangent point from an external query point.
    - Intersection of a line with the hull.

  The key insight: on a convex hull, the cross product of consecutive edges
  changes monotonically. This gives a binary search condition.

  For finding the vertex with MAX dot product with direction d:
    Look at adjacent points: if hull[mid] < hull[mid+1] in dot product,
    the answer is to the right → lo = mid + 1.
    Otherwise, it could be at mid or left → hi = mid.

  Think: the convex hull is like a unimodal sequence of dot products when
  traversed — use binary search on it instead of linear scan.

  Build Hull:  TC: O(n log n), SC: O(n)
  BS on Hull:  TC: O(log n),   SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Point
{
    long long x, y;
    bool operator<(const Point &o) const
    {
        return x < o.x || (x == o.x && y < o.y);
    }
};

long long cross(Point O, Point A, Point B)
{
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

long long dot(Point &p, Point &d)
{
    return p.x * d.x + p.y * d.y;
}

// Build upper convex hull (sorted by x)
vector<Point> buildUpperHull(vector<Point> pts)
{
    sort(pts.begin(), pts.end());
    vector<Point> hull;
    for (auto &p : pts)
    {
        while (hull.size() >= 2 &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], p) >= 0)
            hull.pop_back();
        hull.push_back(p);
    }
    return hull;
}

// Build lower convex hull (sorted by x)
vector<Point> buildLowerHull(vector<Point> pts)
{
    sort(pts.begin(), pts.end());
    vector<Point> hull;
    for (auto &p : pts)
    {
        while (hull.size() >= 2 &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }
    return hull;
}

// Binary search: find point on hull with max dot product with direction d
int maxDotOnHull(vector<Point> &hull, Point d)
{
    int n = hull.size();
    if (n == 1)
        return 0;
    int lo = 0, hi = n - 1;
    while (lo < hi)
    {
        int mid = lo + (hi - lo) / 2;
        if (dot(hull[mid], d) < dot(hull[mid + 1], d))
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo;
}

// Find point on hull with maximum y-coordinate
int maxYOnHull(vector<Point> &hull)
{
    Point up = {0, 1};
    return maxDotOnHull(hull, up);
}

int main()
{
    vector<Point> pts = {{0, 0}, {1, 3}, {2, 4}, {3, 3}, {4, 0}, {2, 1}, {1, 1}};
    cout << "Points: ";
    for (auto &p : pts)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    auto upper = buildUpperHull(pts);
    cout << "\nUpper Hull: ";
    for (auto &p : upper)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    auto lower = buildLowerHull(pts);
    cout << "Lower Hull: ";
    for (auto &p : lower)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n\n";

    // Query: find max dot product with various directions
    vector<Point> directions = {{1, 0}, {0, 1}, {1, 1}, {-1, 1}};
    vector<string> dirNames = {"(1,0) right", "(0,1) up", "(1,1) diagonal", "(-1,1) upper-left"};
    for (int i = 0; i < (int)directions.size(); i++)
    {
        int idx = maxDotOnHull(upper, directions[i]);
        cout << "Max dot with " << dirNames[i] << ": point ("
             << upper[idx].x << "," << upper[idx].y << ")\n";
    }

    // Find highest point
    int topIdx = maxYOnHull(upper);
    cout << "\nHighest point on upper hull: ("
         << upper[topIdx].x << "," << upper[topIdx].y << ")\n";

    return 0;
}
