/*
===========================================================
PROBLEM:
BFS on an implicit graph where nodes are STATES (not
explicitly stored) and edges are generated on-the-fly.

Patterns covered:
1. Minimum steps to reach target state (general template)
2. Sequence transformation (e.g., steps to reach n from 1)
3. Game states BFS (find winning positions)
4. Bidirectional BFS (meet in the middle — faster for long paths)

KEY DIFFERENCE from explicit graph:
- Nodes are states (strings, numbers, tuples)
- Neighbors are computed from a "transition function"
- Use unordered_map/unordered_set for visited (not array)

===========================================================
INTUITION (How to think):

STANDARD IMPLICIT BFS:
- Define: what is a STATE? (e.g., (value, flags), string config)
- Define: what are valid TRANSITIONS from a state?
- BFS guarantees shortest path (fewest transitions).
- Key: how to efficiently check if state is visited?
  → hash map for complex states; array for integer states.

BIDIRECTIONAL BFS:
- Standard BFS from source: O(b^d) where b=branching, d=depth.
- Bidirectional: O(b^(d/2)) — meet in the middle.
- Start BFS from BOTH source and target simultaneously.
- At each step, expand the SMALLER frontier.
- Stop when a node appears in both frontiers.
- Great for word ladder, knight moves, etc.

WHEN TO USE:
- Target state is known (can BFS from both ends).
- State space is large but paths are long.
- b^d is too slow but b^(d/2) is feasible.

===========================================================
TIME  COMPLEXITY:
  Standard: O(b^d * state_hash_cost)
  Bidirectional: O(b^(d/2) * state_hash_cost)
SPACE COMPLEXITY: O(b^(d/2)) for bidirectional
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== 1. GENERAL IMPLICIT BFS TEMPLATE ==========
// State = int, transitions defined by lambda
// Returns min steps from start to end, -1 if unreachable
int implicitBFS(int start, int end, int maxState,
                function<vector<int>(int)> getNeighbors) {
    if (start == end) return 0;
    vector<int> dist(maxState + 1, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int cur = q.front(); q.pop();
        for (int nb : getNeighbors(cur)) {
            if (nb < 0 || nb > maxState) continue;
            if (dist[nb] == -1) {
                dist[nb] = dist[cur] + 1;
                if (nb == end) return dist[nb];
                q.push(nb);
            }
        }
    }
    return -1;
}

// ========== 2. MINIMUM STEPS: +1, -1, *2 TO REACH TARGET ==========
int minStepsToTarget(int start, int target) {
    if (start == target) return 0;
    int maxVal = 2 * target; // no need to go beyond 2*target
    unordered_set<int> visited;
    queue<pair<int,int>> q;
    q.push({start, 0});
    visited.insert(start);

    while (!q.empty()) {
        auto [cur, steps] = q.front(); q.pop();

        // Transitions: +1, -1, *2
        vector<int> nexts = {cur+1, cur-1, cur*2};
        for (int nx : nexts) {
            if (nx == target) return steps + 1;
            if (nx > 0 && nx <= maxVal && !visited.count(nx)) {
                visited.insert(nx);
                q.push({nx, steps+1});
            }
        }
    }
    return -1;
}

// ========== 3. KNIGHT MOVES ON CHESSBOARD ==========
// Min moves for knight to go from (r1,c1) to (r2,c2) on N×N board
int knightMoves(int N, int r1, int c1, int r2, int c2) {
    if (r1 == r2 && c1 == c2) return 0;
    vector<vector<int>> dist(N, vector<int>(N, -1));
    queue<pair<int,int>> q;
    dist[r1][c1] = 0;
    q.push({r1, c1});

    int dr[] = {-2,-2,-1,-1,1,1,2,2};
    int dc[] = {-1,1,-2,2,-2,2,-1,1};

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int i = 0; i < 8; i++) {
            int nr = r+dr[i], nc = c+dc[i];
            if (nr>=0 && nr<N && nc>=0 && nc<N && dist[nr][nc]==-1) {
                dist[nr][nc] = dist[r][c]+1;
                if (nr==r2 && nc==c2) return dist[nr][nc];
                q.push({nr,nc});
            }
        }
    }
    return dist[r2][c2];
}

// ========== 4. BIDIRECTIONAL BFS ==========
// Word ladder using bidirectional BFS
int wordLadderBidirectional(string begin, string end, vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if (!dict.count(end)) return 0;

    unordered_set<string> front = {begin}, back = {end};
    unordered_set<string> visited;
    int steps = 1;

    while (!front.empty() && !back.empty()) {
        // Always expand the smaller set
        if (front.size() > back.size()) swap(front, back);

        unordered_set<string> nextFront;
        for (string word : front) {
            int L = word.size();
            for (int i = 0; i < L; i++) {
                char orig = word[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    word[i] = c;
                    if (back.count(word)) return steps + 1; // met!
                    if (dict.count(word) && !visited.count(word)) {
                        visited.insert(word);
                        nextFront.insert(word);
                    }
                    word[i] = orig;
                }
            }
        }
        front = nextFront;
        steps++;
    }
    return 0;
}

// ========== 5. GAME STATES BFS ==========
// Nim-like: two players, state = (piles). Find if current state is winning.
// Simple version: from state n, can remove 1,2,3 stones. Who wins?
// BFS to label all states as W(winning) or L(losing)
vector<int> gameStateBFS(int maxN) {
    // 0 = losing position (previous player wins by moving to 0)
    // Win/lose labels: 0=L, 1=W
    vector<int> label(maxN + 1, -1);
    queue<int> q;
    label[0] = 0; // 0 stones = current player loses
    q.push(0);

    // Build reverse graph: if from state s you can reach a losing state → s is winning
    // Direct approach: label[i] = W if any move leads to L; L if all moves lead to W
    label.assign(maxN+1, -1);
    for (int i = 0; i <= maxN; i++) {
        bool canMovToL = false;
        for (int take : {1,2,3}) {
            if (i-take >= 0 && (i-take == 0 || label[i-take] == 0)) {
                canMovToL = true; break;
            }
        }
        label[i] = canMovToL ? 1 : 0;
    }
    return label;
}

int main() {
    // General implicit BFS: reach 12 from 5 using +1, -1, *2
    {
        auto neighbors = [](int x) -> vector<int> { return {x+1, x-1, x*2}; };
        cout << "Steps 5→12: " << implicitBFS(5, 12, 100, neighbors) << "\n";
    }

    // Min steps transitions
    {
        cout << "Steps 3→10: " << minStepsToTarget(3, 10) << "\n";
    }

    // Knight moves
    {
        cout << "Knight (8x8) (0,0)→(7,7): " << knightMoves(8,0,0,7,7) << "\n";
        cout << "Knight (8x8) (0,0)→(1,2): " << knightMoves(8,0,0,1,2) << "\n";
    }

    // Bidirectional BFS word ladder
    {
        vector<string> wordList = {"hot","dot","dog","lot","log","cog"};
        cout << "Word ladder hit→cog: "
             << wordLadderBidirectional("hit","cog",wordList) << "\n";
    }

    // Game states
    {
        auto label = gameStateBFS(10);
        cout << "Game states (W=1,L=0): ";
        for (int i = 0; i <= 10; i++) cout << i << ":" << label[i] << " ";
        cout << "\n";
    }

    return 0;
}
