/*
=============================================================================
  TERNARY SEARCH (Unimodal Function)
=============================================================================
  INTUITION:
  Binary search works on MONOTONE functions.
  Ternary search works on UNIMODAL functions — those that first increase
  then decrease (or vice versa), with exactly one peak/valley.

  Divide [lo, hi] into THREE parts using two midpoints:
    m1 = lo + (hi - lo) / 3
    m2 = hi - (hi - lo) / 3

  If f(m1) < f(m2) → peak is in [m1, hi], so lo = m1 + 1.
  If f(m1) > f(m2) → peak is in [lo, m2], so hi = m2 - 1.
  If f(m1) == f(m2) → peak is in [m1, m2], shrink both sides.

  Each step removes 1/3 of the search space.

  Think: you're on a hill looking for the summit. If the ground to your
  right (m2) is higher than to your left (m1), the summit is to your right.

  TC: O(log_{3/2}(n)) ≈ O(log n)  — each step removes 1/3
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Find index of maximum in a unimodal integer array
int ternarySearchMax(vector<int> &arr)
{
    int lo = 0, hi = (int)arr.size() - 1;
    while (hi - lo > 2)
    {
        int m1 = lo + (hi - lo) / 3;
        int m2 = hi - (hi - lo) / 3;
        if (arr[m1] < arr[m2])
            lo = m1 + 1;
        else if (arr[m1] > arr[m2])
            hi = m2 - 1;
        else
        {
            lo = m1 + 1;
            hi = m2 - 1;
        }
    }
    // Linear scan remaining 3 or fewer elements
    int best = lo;
    for (int i = lo + 1; i <= hi; i++)
        if (arr[i] > arr[best])
            best = i;
    return best;
}

// Find index of minimum in a unimodal integer array (valley)
int ternarySearchMin(vector<int> &arr)
{
    int lo = 0, hi = (int)arr.size() - 1;
    while (hi - lo > 2)
    {
        int m1 = lo + (hi - lo) / 3;
        int m2 = hi - (hi - lo) / 3;
        if (arr[m1] > arr[m2])
            lo = m1 + 1;
        else if (arr[m1] < arr[m2])
            hi = m2 - 1;
        else
        {
            lo = m1 + 1;
            hi = m2 - 1;
        }
    }
    int best = lo;
    for (int i = lo + 1; i <= hi; i++)
        if (arr[i] < arr[best])
            best = i;
    return best;
}

// Real-valued ternary search: find x in [lo, hi] maximizing f(x)
double ternarySearchReal(double lo, double hi, function<double(double)> f)
{
    for (int i = 0; i < 200; i++)
    {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (f(m1) < f(m2))
            lo = m1;
        else
            hi = m2;
    }
    return (lo + hi) / 2.0;
}

int main()
{
    cout << "===== Integer Ternary Search (Max) =====\n";
    vector<int> unimodal = {1, 3, 5, 9, 12, 10, 7, 4, 2}; // peak at index 4 (val=12)
    cout << "Array: ";
    for (int x : unimodal)
        cout << x << " ";
    cout << "\n";
    int peakIdx = ternarySearchMax(unimodal);
    cout << "Peak index: " << peakIdx << ", value: " << unimodal[peakIdx] << "\n"; // 4, 12

    cout << "\n===== Integer Ternary Search (Min) =====\n";
    vector<int> valley = {9, 7, 5, 2, 1, 3, 6, 8, 10}; // valley at index 4 (val=1)
    cout << "Array: ";
    for (int x : valley)
        cout << x << " ";
    cout << "\n";
    int valIdx = ternarySearchMin(valley);
    cout << "Valley index: " << valIdx << ", value: " << valley[valIdx] << "\n"; // 4, 1

    cout << fixed << setprecision(9);
    cout << "\n===== Real-valued Ternary Search =====\n";
    // f(x) = -(x-3)^2 + 10, peak at x=3
    auto f = [](double x)
    { return -(x - 3) * (x - 3) + 10; };
    double peak = ternarySearchReal(0.0, 10.0, f);
    cout << "Peak of -(x-3)^2+10: x = " << peak << "\n"; // ~3.0

    // f(x) = -(x-7.5)^2 + 20, peak at x=7.5
    auto f2 = [](double x)
    { return -(x - 7.5) * (x - 7.5) + 20; };
    double peak2 = ternarySearchReal(0.0, 15.0, f2);
    cout << "Peak of -(x-7.5)^2+20: x = " << peak2 << "\n"; // ~7.5

    return 0;
}
