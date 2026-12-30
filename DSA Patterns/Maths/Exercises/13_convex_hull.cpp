/*
=============================================================================
  CONVEX HULL — ANDREW'S MONOTONE CHAIN
=============================================================================
  INTUITION:
  Convex Hull = smallest convex polygon containing all given points.

  Andrew's Monotone Chain:
    1. Sort points by (x, then y).
    2. Build LOWER hull (left to right):
       Add points one by one. If the last three points make a
       RIGHT TURN or are collinear → remove the middle point.
       (We want only LEFT turns = counter-clockwise.)
    3. Build UPPER hull (right to left): same idea.
    4. Combine lower + upper hull (remove duplicate endpoints).

  Why removing right turns works: the convex hull has only left turns.
  Any right turn means the middle point is inside (not on the hull boundary).

  Think: imagine stretching a rubber band around all the points and
  letting it snap — the band's outline IS the convex hull.

  TC: O(n log n)  — sorting dominates
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P2
{
    ll x, y;
    bool operator<(const P2 &o) const
    {
        return x < o.x || (x == o.x && y < o.y);
    }
    bool operator==(const P2 &o) const { return x == o.x && y == o.y; }
};

ll cross(P2 O, P2 A, P2 B)
{
    return (ll)(A.x - O.x) * (B.y - O.y) - (ll)(A.y - O.y) * (B.x - O.x);
}

// Convex Hull (CCW order). Set strict=false to include collinear boundary points.
vector<P2> convexHull(vector<P2> pts, bool strict = true)
{
    int n = pts.size();
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    n = pts.size();
    if (n < 2)
        return pts;

    vector<P2> hull;
    // Lower hull
    for (int i = 0; i < n; i++)
    {
        while (hull.size() >= 2)
        {
            ll c = cross(hull[hull.size() - 2], hull.back(), pts[i]);
            if (strict ? c <= 0 : c < 0)
                hull.pop_back();
            else
                break;
        }
        hull.push_back(pts[i]);
    }
    // Upper hull
    int lower_size = hull.size();
    for (int i = n - 2; i >= 0; i--)
    {
        while ((int)hull.size() > lower_size)
        {
            ll c = cross(hull[hull.size() - 2], hull.back(), pts[i]);
            if (strict ? c <= 0 : c < 0)
                hull.pop_back();
            else
                break;
        }
        hull.push_back(pts[i]);
    }
    hull.pop_back(); // remove duplicate start point
    return hull;
}

// Compute area of convex hull using shoelace
double hullArea(vector<P2> &hull)
{
    ll area = 0;
    int n = hull.size();
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        area += hull[i].x * hull[j].y;
        area -= hull[j].x * hull[i].y;
    }
    return abs(area) / 2.0;
}

// Diameter of convex hull (max distance between any two points)
// Using rotating calipers: O(n)
double hullDiameter(vector<P2> &hull)
{
    int n = hull.size();
    if (n == 1)
        return 0;
    if (n == 2)
    {
        auto [dx, dy] = make_pair(hull[0].x - hull[1].x, hull[0].y - hull[1].y);
        return sqrt(dx * dx + dy * dy);
    }
    double maxDist = 0;
    int j = 1;
    for (int i = 0; i < n; i++)
    {
        P2 a = hull[i], b = hull[(i + 1) % n];
        while (abs(cross(a, b, hull[(j + 1) % n])) > abs(cross(a, b, hull[j])))
            j = (j + 1) % n;
        auto dx = hull[i].x - hull[j].x;
        auto dy = hull[i].y - hull[j].y;
        maxDist = max(maxDist, sqrt((double)(dx * dx + dy * dy)));
        dx = hull[(i + 1) % n].x - hull[j].x;
        dy = hull[(i + 1) % n].y - hull[j].y;
        maxDist = max(maxDist, sqrt((double)(dx * dx + dy * dy)));
    }
    return maxDist;
}

int main()
{
    cout << "===== Basic Convex Hull =====\n";
    vector<P2> pts = {{0, 0}, {4, 0}, {4, 4}, {0, 4}, {2, 2}, {1, 1}, {3, 3}, {2, 0}};
    cout << "Points: ";
    for (auto &p : pts)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    auto hull = convexHull(pts);
    cout << "Hull (" << hull.size() << " vertices): ";
    for (auto &p : hull)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";
    cout << "Hull area: " << hullArea(hull) << "\n"; // 16

    cout << "\n===== Including Collinear Points =====\n";
    // (2,0) lies on edge of hull — include it with strict=false
    auto hull2 = convexHull(pts, false);
    cout << "Hull (with collinear): ";
    for (auto &p : hull2)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    cout << "\n===== Diameter of Hull =====\n";
    cout << "Diameter: " << fixed << setprecision(4)
         << hullDiameter(hull) << "\n"; // sqrt(32) ≈ 5.6569

    cout << "\n===== Edge Cases =====\n";
    // All collinear
    vector<P2> line = {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}};
    auto hullLine = convexHull(line);
    cout << "Collinear points hull: ";
    for (auto &p : hullLine)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    // Triangle
    vector<P2> tri = {{0, 0}, {5, 0}, {2, 4}};
    auto hullTri = convexHull(tri);
    cout << "Triangle hull: ";
    for (auto &p : hullTri)
        cout << "(" << p.x << "," << p.y << ") ";
    cout << ", area=" << hullArea(hullTri) << "\n"; // 10

    return 0;
}
