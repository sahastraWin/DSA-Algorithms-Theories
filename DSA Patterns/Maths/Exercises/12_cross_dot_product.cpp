/*
=============================================================================
  CROSS PRODUCT / DOT PRODUCT / ORIENTATION TEST
=============================================================================
  INTUITION:
  Given vectors OA = (ax, ay) and OB = (bx, by):

  DOT PRODUCT: a · b = ax*bx + ay*by
    = |a| * |b| * cos(θ)
    > 0 → angle < 90° (acute)
    = 0 → perpendicular
    < 0 → angle > 90° (obtuse)

  CROSS PRODUCT (2D): a × b = ax*by - ay*bx
    = |a| * |b| * sin(θ)  (signed area of parallelogram)
    > 0 → B is to the LEFT of OA (counter-clockwise turn)
    = 0 → A, O, B are collinear
    < 0 → B is to the RIGHT of OA (clockwise turn)

  ORIENTATION TEST: given three points P, Q, R:
    cross(Q-P, R-P) > 0 → counter-clockwise (left turn)
    cross(Q-P, R-P) < 0 → clockwise (right turn)
    cross(Q-P, R-P) = 0 → collinear

  Think: cross product tells you "which side" a point is on relative to a line.
  Essential for convex hull, line intersection, polygon tests.

  TC: O(1)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P2 { ll x, y; };

ll dot(P2 a, P2 b) { return a.x * b.x + a.y * b.y; }
ll cross(P2 a, P2 b) { return a.x * b.y - a.y * b.x; }

// Cross product of vectors (b-a) and (c-a)
ll orientation(P2 a, P2 b, P2 c) {
    return cross({b.x - a.x, b.y - a.y}, {c.x - a.x, c.y - a.y});
}
// Returns: >0 CCW, <0 CW, =0 collinear

// Area of triangle from three points (using cross product)
double triangleArea(P2 a, P2 b, P2 c) {
    return abs(orientation(a, b, c)) / 2.0;
}

// Distance squared between two points (integer, no precision loss)
ll dist2(P2 a, P2 b) {
    return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y);
}

// Check if point P lies on segment AB
bool onSegment(P2 a, P2 b, P2 p) {
    if (orientation(a, b, p) != 0) return false;
    return min(a.x,b.x) <= p.x && p.x <= max(a.x,b.x)
        && min(a.y,b.y) <= p.y && p.y <= max(a.y,b.y);
}

// Check if segments AB and CD intersect
bool segmentsIntersect(P2 a, P2 b, P2 c, P2 d) {
    ll d1 = orientation(c, d, a);
    ll d2 = orientation(c, d, b);
    ll d3 = orientation(a, b, c);
    ll d4 = orientation(a, b, d);
    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) &&
        ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0))) return true;
    if (d1 == 0 && onSegment(c, d, a)) return true;
    if (d2 == 0 && onSegment(c, d, b)) return true;
    if (d3 == 0 && onSegment(a, b, c)) return true;
    if (d4 == 0 && onSegment(a, b, d)) return true;
    return false;
}

// Check if point P is inside convex polygon (CCW ordered vertices)
bool pointInConvexPolygon(vector<P2>& poly, P2 p) {
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        if (orientation(poly[i], poly[(i+1)%n], p) < 0) return false;
    }
    return true;
}

int main() {
    cout << "===== Dot Product =====\n";
    P2 a={3,0}, b={0,3}, c={1,1};
    cout << "dot((3,0),(0,3)) = " << dot(a,b) << " (perpendicular → 0)\n";
    cout << "dot((3,0),(1,1)) = " << dot(a,c) << " (acute → positive)\n";
    cout << "dot((3,0),(-1,0)) = " << dot(a,{-1,0}) << " (obtuse → negative)\n";

    cout << "\n===== Cross Product =====\n";
    cout << "cross((3,0),(0,3)) = " << cross(a,b) << " (CCW → positive)\n";
    cout << "cross((0,3),(3,0)) = " << cross(b,a) << " (CW → negative)\n";
    cout << "cross((1,1),(2,2)) = " << cross({1,1},{2,2}) << " (collinear → 0)\n";

    cout << "\n===== Orientation Test =====\n";
    P2 O={0,0}, A={4,0}, B={4,4}, C={2,-1};
    cout << "O(0,0), A(4,0), B(4,4): orient = " << orientation(O,A,B)
         << (orientation(O,A,B)>0 ? " (CCW)" : orientation(O,A,B)<0 ? " (CW)" : " (collinear)") << "\n";
    cout << "O(0,0), A(4,0), C(2,-1): orient = " << orientation(O,A,C)
         << (orientation(O,A,C)<0 ? " (CW, C is right of OA)" : " ") << "\n";

    cout << "\n===== Triangle Area =====\n";
    P2 p1={0,0}, p2={4,0}, p3={0,3};
    cout << "Area of triangle (0,0),(4,0),(0,3) = " << triangleArea(p1,p2,p3) << "\n"; // 6

    cout << "\n===== Point on Segment =====\n";
    P2 seg_a={0,0}, seg_b={10,10};
    cout << "(5,5) on segment (0,0)-(10,10): " << (onSegment(seg_a,seg_b,{5,5}) ? "Yes":"No") << "\n";
    cout << "(5,6) on segment (0,0)-(10,10): " << (onSegment(seg_a,seg_b,{5,6}) ? "Yes":"No") << "\n";

    cout << "\n===== Segment Intersection =====\n";
    // (0,0)-(4,4) and (0,4)-(4,0) cross at (2,2)
    cout << "(0,0)-(4,4) and (0,4)-(4,0): "
         << (segmentsIntersect({0,0},{4,4},{0,4},{4,0}) ? "Intersect" : "No") << "\n";
    // (0,0)-(1,1) and (2,2)-(3,3) are parallel, no intersection
    cout << "(0,0)-(1,1) and (2,2)-(3,3): "
         << (segmentsIntersect({0,0},{1,1},{2,2},{3,3}) ? "Intersect" : "No") << "\n";

    cout << "\n===== Point in Convex Polygon =====\n";
    vector<P2> square = {{0,0},{4,0},{4,4},{0,4}};
    cout << "(2,2) in square: " << (pointInConvexPolygon(square,{2,2}) ? "Yes":"No") << "\n";
    cout << "(5,5) in square: " << (pointInConvexPolygon(square,{5,5}) ? "Yes":"No") << "\n";

    return 0;
}
