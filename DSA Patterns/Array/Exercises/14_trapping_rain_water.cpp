/*
=============================================================================
  TRAPPING RAIN WATER
=============================================================================
  INTUITION:
  Water above a bar at position i is determined by:
    min(maxLeft[i], maxRight[i]) - height[i]
  (The water level is capped by the shorter wall on either side.)

  Two-pointer approach (O(1) space):
  Keep lo and hi pointers. Track maxLeft and maxRight.
  At each step, process the side with the SHORTER maximum boundary,
  because the water level there is determined by that side.
    - If maxLeft <= maxRight → water at lo = maxLeft - height[lo]; lo++
    - Else                   → water at hi = maxRight - height[hi]; hi--

  Think: water can only be trapped as high as the shorter surrounding wall.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int trapRainWater(vector<int> &height)
{
    int lo = 0, hi = height.size() - 1;
    int maxLeft = 0, maxRight = 0, water = 0;

    while (lo < hi)
    {
        if (height[lo] <= height[hi])
        {
            if (height[lo] >= maxLeft)
                maxLeft = height[lo];
            else
                water += maxLeft - height[lo];
            lo++;
        }
        else
        {
            if (height[hi] >= maxRight)
                maxRight = height[hi];
            else
                water += maxRight - height[hi];
            hi--;
        }
    }
    return water;
}

int main()
{
    vector<int> height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    cout << "Height map: ";
    for (int x : height) cout << x << " ";
    cout << "\n";
    cout << "Water trapped: " << trapRainWater(height) << "\n";
    // Expected: 6

    vector<int> height2 = {4, 2, 0, 3, 2, 5};
    cout << "\nHeight map: ";
    for (int x : height2) cout << x << " ";
    cout << "\n";
    cout << "Water trapped: " << trapRainWater(height2) << "\n";
    // Expected: 9

    return 0;
}
