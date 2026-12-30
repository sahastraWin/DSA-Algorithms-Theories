/*
=============================================================================
    DP PATTERN 17: DUNGEON GAME
    Category: Grid & Matrix
    State: Bottom-Up Grid DP
=============================================================================
INTUITION:
  A knight starts at top-left of a dungeon grid and must reach bottom-right.
  Each cell has a value (negative = damage, positive = health gained).
  The knight dies if health drops to 0 or below.
  Find the minimum initial health needed.

  WHY BOTTOM-UP (from destination)?
    We need to ensure health > 0 at every step. Working forward is tricky
    because we don't know future damage. Working BACKWARD from destination
    lets us compute: "what's the minimum health I need entering cell (i,j)?"

  RECURRENCE (fill from bottom-right to top-left):
    need[i][j] = min health needed at (i,j) to survive:
      right = need[i][j+1]  (if moving right)
      down  = need[i+1][j]  (if moving down)
      best_next = min(right, down)
      need[i][j] = max(1, best_next - dungeon[i][j])
        (ensure at least 1 health; subtract cell gain or add damage)

  BASE: need[m-1][n-1] = max(1, 1 - dungeon[m-1][n-1])

  TC: O(m*n)   SC: O(m*n) or O(n) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int calculateMinimumHP(vector<vector<int>>& dungeon) {
    int m = dungeon.size(), n = dungeon[0].size();
    vector<vector<int>> need(m + 1, vector<int>(n + 1, INF));

    // Boundary: beyond last row/col needs 1 health
    need[m][n-1] = need[m-1][n] = 1;

    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            int best_next = min(need[i+1][j], need[i][j+1]);
            need[i][j] = max(1, best_next - dungeon[i][j]);
        }
    }
    return need[0][0];
}

int main() {
    cout << "Dungeon Game (min initial health):\n";

    // -2 (damage), -3 (damage), 3 (health)
    // -5 (damage), -10 (damage), 1 (health)
    //  10 (health), 30 (health), -5 (damage at princess room)
    vector<vector<int>> dungeon1 = {{-2,-3,3},{-5,-10,1},{10,30,-5}};
    cout << "  Dungeon 3x3: " << calculateMinimumHP(dungeon1) << "\n"; // Expected: 7

    vector<vector<int>> dungeon2 = {{0}};
    cout << "  Single cell 0: " << calculateMinimumHP(dungeon2) << "\n"; // Expected: 1

    vector<vector<int>> dungeon3 = {{-3,5}};
    cout << "  1x2 [-3, 5]: " << calculateMinimumHP(dungeon3) << "\n"; // Expected: 4

    return 0;
}
