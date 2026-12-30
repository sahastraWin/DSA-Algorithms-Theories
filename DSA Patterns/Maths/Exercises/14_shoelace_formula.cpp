/*
=============================================================================
  SHOELACE FORMULA (Polygon Area) + PICK'S THEOREM
=============================================================================
  INTUITION:
  Given vertices of a polygon in ORDER (clockwise or counter-clockwise),
  compute its area.

  Shoelace Formula:
    2 * Area = |Σ (x_i * y_{i+1} - x_{i+1} * y_i)|  for i = 0..n-1 (mod n)

  This is the sum of signed areas of triangles from the origin to each edge.
  The absolute value removes the sign (direction doesn't matter).
  Divide by 2 (since cross product gives 2x area of each triangle).

  Works for ANY simple (non-self-intersecting) polygon.

  PICK'S THEOREM (integer coordinate lattice polygons):
    Area = I + B/2 - 1
  where:
    I = number of interior lattice points
    B = number of boundary lattice points

  If you know Area and B, you can find I = Area - B/2 + 1.
  Boundary points on segment (x1,y1)-(x2,y2) = gcd(|dx|, |dy|).

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P2
{
    ll x, y;
};

// Returns 2 * area (integer, avoids floating point)
ll shoelaceArea2(vector<P2> &poly)
{
    ll area = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        area += poly[i].x * poly[j].y;
        area -= poly[j].x * poly[i].y;
    }
    return abs(area); // 2 * area
}

double shoelaceArea(vector<P2> &poly)
{
    return shoelaceArea2(poly) / 2.0;
}

ll gcd(ll a, ll b)
{
    while (b)
    {
        a %= b;
        swap(a, b);
    }
    return a;
}

// Count boundary lattice points of polygon
ll boundaryPoints(vector<P2> &poly)
{
    ll count = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        ll dx = abs(poly[j].x - poly[i].x);
        ll dy = abs(poly[j].y - poly[i].y);
        count += gcd(dx, dy); // lattice points on this edge (excluding endpoint)
    }
    return count;
}

// Pick's Theorem: Area = I + B/2 - 1
// → Interior points I = Area - B/2 + 1 = (2*Area - B + 2) / 2
ll interiorPoints(vector<P2> &poly)
{
    ll twoA = shoelaceArea2(poly);
    ll B = boundaryPoints(poly);
    return (twoA - B + 2) / 2;
}

// Check if a polygon is convex (all cross products same sign)
bool isConvex(vector<P2> &poly)
{
    int n = poly.size();
    ll sign = 0;
    for (int i = 0; i < n; i++)
    {
        P2 a = poly[i], b = poly[(i + 1) % n], c = poly[(i + 2) % n];
        ll cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
        if (cross != 0)
        {
            if (sign == 0)
                sign = (cross > 0) ? 1 : -1;
            else if ((cross > 0) != (sign > 0))
                return false;
        }
    }
    return true;
}

int main()
{
    cout << fixed << setprecision(1);

    cout << "===== Shoelace Formula =====\n";

    vector<P2> square = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    cout << "4x4 square area = " << shoelaceArea(square) << "\n"; // 16

    vector<P2> tri = {{0, 0}, {6, 0}, {0, 4}};
    cout << "Triangle (0,0),(6,0),(0,4) area = " << shoelaceArea(tri) << "\n"; // 12

    vector<P2> pentagon = {{2, 0}, {4, 1}, {5, 3}, {3, 5}, {1, 3}};
    cout << "Pentagon area = " << shoelaceArea(pentagon) << "\n";

    // Clockwise input also works (abs takes care of sign)
    vector<P2> squareCW = {{0, 0}, {0, 4}, {4, 4}, {4, 0}};
    cout << "4x4 square (CW) area = " << shoelaceArea(squareCW) << "\n"; // 16

    cout << "\n===== Pick's Theorem =====\n";
    // Square with vertices at corners: I = 9, B = 12
    vector<P2> s = {{0, 0}, {3, 0}, {3, 3}, {0, 3}};
    ll B = boundaryPoints(s);
    ll I = interiorPoints(s);
    cout << "3x3 square:\n";
    cout << "  Area = " << shoelaceArea(s) << "\n";                       // 9
    cout << "  Boundary pts B = " << B << "\n";                           // 12
    cout << "  Interior pts I = " << I << "\n";                           // 4
    cout << "  Pick's verify: I + B/2 - 1 = " << I + B / 2.0 - 1 << "\n"; // 9

    // Triangle
    vector<P2> t = {{0, 0}, {4, 0}, {0, 3}};
    B = boundaryPoints(t);
    I = interiorPoints(t);
    cout << "\nTriangle (0,0),(4,0),(0,3):\n";
    cout << "  Area = " << shoelaceArea(t) << "\n";
    cout << "  Boundary pts B = " << B << "\n";
    cout << "  Interior pts I = " << I << "\n";
    cout << "  Pick's verify: I + B/2 - 1 = " << I + B / 2.0 - 1 << "\n";

    cout << "\n===== Convexity Check =====\n";
    cout << "Square convex? " << (isConvex(square) ? "Yes" : "No") << "\n";
    vector<P2> concave = {{0, 0}, {4, 0}, {4, 4}, {2, 2}, {0, 4}};
    cout << "Concave polygon convex? " << (isConvex(concave) ? "Yes" : "No") << "\n";

    return 0;
}
