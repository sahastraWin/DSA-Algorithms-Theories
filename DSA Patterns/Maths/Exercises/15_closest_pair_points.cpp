/*
=============================================================================
  CLOSEST PAIR OF POINTS — DIVIDE & CONQUER
=============================================================================
  INTUITION:
  Naive: check all pairs → O(n^2).
  We want O(n log n).

  Divide & Conquer:
    1. Sort points by x-coordinate.
    2. Split into LEFT and RIGHT halves at mid.
    3. Recursively find minimum distance in each half: dL and dR.
    4. Let d = min(dL, dR).
    5. COMBINE: Check if any pair (one from each half) has distance < d.
       These pairs must both be within vertical strip [midX - d, midX + d].
       Sort strip points by y. For each point, check only the next ~7 points
       (because in a d x 2d rectangle, at most 8 points can fit with distance >= d).

  Step 5 is the key insight: the strip check is O(n) not O(n^2).

  Think: we already know d from the two halves. Only pairs straddling
  the dividing line and within distance d horizontally could beat d.
  Geometry guarantees at most 7 comparisons per point in the strip.

  TC: O(n log n)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P2 { ll x, y; };

double dist(P2 a, P2 b) {
    return sqrt((double)(a.x-b.x)*(a.x-b.x) + (double)(a.y-b.y)*(a.y-b.y));
}

ll dist2(P2 a, P2 b) {
    return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y);
}

// Returns the two closest points as well as the distance
pair<double, pair<P2,P2>> closestPairRec(vector<P2>& pts, int lo, int hi) {
    if (hi - lo <= 3) {
        double d = 1e18;
        pair<P2,P2> best;
        for (int i = lo; i < hi; i++)
            for (int j = i + 1; j < hi; j++) {
                double dd = dist(pts[i], pts[j]);
                if (dd < d) { d = dd; best = {pts[i], pts[j]}; }
            }
        sort(pts.begin() + lo, pts.begin() + hi,
             [](P2& a, P2& b){ return a.y < b.y; });
        return {d, best};
    }

    int mid = (lo + hi) / 2;
    ll midX = pts[mid].x;

    auto [dL, pL] = closestPairRec(pts, lo, mid);
    auto [dR, pR] = closestPairRec(pts, mid, hi);

    double d = dL;
    pair<P2,P2> best = pL;
    if (dR < d) { d = dR; best = pR; }

    // Merge by y
    vector<P2> merged(hi - lo), strip;
    merge(pts.begin()+lo, pts.begin()+mid,
          pts.begin()+mid, pts.begin()+hi,
          merged.begin(), [](P2& a, P2& b){ return a.y < b.y; });
    copy(merged.begin(), merged.end(), pts.begin()+lo);

    // Build strip
    for (int i = lo; i < hi; i++)
        if (abs(pts[i].x - midX) < d)
            strip.push_back(pts[i]);

    // Check strip: at most 7 comparisons per point
    for (int i = 0; i < (int)strip.size(); i++) {
        for (int j = i+1; j < (int)strip.size() && strip[j].y - strip[i].y < d; j++) {
            double dd = dist(strip[i], strip[j]);
            if (dd < d) { d = dd; best = {strip[i], strip[j]}; }
        }
    }
    return {d, best};
}

pair<double, pair<P2,P2>> closestPair(vector<P2> pts) {
    sort(pts.begin(), pts.end(), [](P2& a, P2& b){ return a.x < b.x; });
    return closestPairRec(pts, 0, pts.size());
}

// Brute force for verification
pair<double, pair<P2,P2>> closestPairBrute(vector<P2>& pts) {
    double d = 1e18;
    pair<P2,P2> best;
    for (int i = 0; i < (int)pts.size(); i++)
        for (int j = i+1; j < (int)pts.size(); j++) {
            double dd = dist(pts[i], pts[j]);
            if (dd < d) { d = dd; best = {pts[i], pts[j]}; }
        }
    return {d, best};
}

int main() {
    cout << fixed << setprecision(6);

    cout << "===== Basic Test =====\n";
    vector<P2> pts = {{2,3},{12,30},{40,50},{5,1},{12,10},{3,4}};
    cout << "Points: ";
    for (auto& p : pts) cout << "(" << p.x << "," << p.y << ") ";
    cout << "\n";

    auto [d1, pair1] = closestPair(pts);
    auto [d2, pair2] = closestPairBrute(pts);
    cout << "Closest pair (D&C):   distance = " << d1
         << " between (" << pair1.first.x << "," << pair1.first.y << ") and ("
         << pair1.second.x << "," << pair1.second.y << ")\n";
    cout << "Closest pair (Brute): distance = " << d2 << "\n";
    cout << "Match: " << (abs(d1-d2) < 1e-9 ? "Yes" : "No") << "\n";

    cout << "\n===== Known Distance =====\n";
    // Points (0,0) and (3,4): distance = 5
    vector<P2> pts2 = {{0,0},{3,4},{10,10},{100,100}};
    auto [dd, pp] = closestPair(pts2);
    cout << "Closest distance: " << dd << " (expected 5.0)\n";

    cout << "\n===== Large Random Test =====\n";
    srand(42);
    vector<P2> large;
    for (int i = 0; i < 1000; i++)
        large.push_back({rand() % 10000, rand() % 10000});
    auto [dDC, _] = closestPair(large);
    auto [dBF, __] = closestPairBrute(large);
    cout << "n=1000 random points:\n";
    cout << "D&C distance:   " << dDC << "\n";
    cout << "Brute distance: " << dBF << "\n";
    cout << "Match: " << (abs(dDC-dBF) < 1e-6 ? "Yes" : "No") << "\n";

    return 0;
}
