/*
===========================================================
PROBLEM:
In many problems, the graph is not given explicitly —
nodes are STATES and edges are TRANSITIONS between states.
Classic examples:
  - Word Ladder: find minimum transformations from word A to word B
    (change one letter at a time, must be a valid dictionary word)
  - Sliding puzzle (8-puzzle): find minimum moves to reach goal state
  - Lock combination puzzle

WORD LADDER EXAMPLE:
  dict = {hot, dot, dog, lot, log, cog}
  start = "hit", end = "cog"
  Answer: hit → hot → dot → dog → cog (4 steps)

===========================================================
INTUITION (How to think):
- We never store the full graph; instead, from each state
  we GENERATE neighbors on the fly.
- BFS guarantees shortest path in unweighted implicit graphs.
- Use a hash map (visited/distance) instead of array since
  states may be strings or complex types.
- Key trick for word ladder: try changing each character
  to 'a'-'z' and check if result is in dictionary.
  This avoids O(|dict|) neighbor search per state.
- State must be hashable (string, int encoding, tuple).
- Early termination: stop BFS as soon as we reach goal.

===========================================================
TIME  COMPLEXITY: O(N * L * 26) — N=dict size, L=word length
                  Each word: L positions × 26 possible chars
SPACE COMPLEXITY: O(N * L) — visited map + BFS queue
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== WORD LADDER (MIN STEPS) ==========
int wordLadder(string start, string end, vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if (dict.find(end) == dict.end()) return 0;

    unordered_map<string, int> dist;
    queue<string> q;
    dist[start] = 1;
    q.push(start);

    while (!q.empty()) {
        string word = q.front();
        q.pop();

        for (int i = 0; i < (int)word.size(); i++) {
            char orig = word[i];
            for (char c = 'a'; c <= 'z'; c++) {
                if (c == orig) continue;
                word[i] = c;
                if (word == end) return dist[q.front().size() ? word : end] + 1;
                // Actually:
                if (dict.count(word) && !dist.count(word)) {
                    dist[word] = dist[word.substr(0, i) + orig + word.substr(i+1)] + 1;
                    // Simpler: track properly below
                }
                word[i] = orig; // restore
            }
        }
    }
    return 0;
}

// Clean version of word ladder
int wordLadderClean(string begin, string end, vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if (!dict.count(end)) return 0;

    queue<pair<string,int>> q;
    q.push({begin, 1});
    unordered_set<string> visited;
    visited.insert(begin);

    while (!q.empty()) {
        auto [word, steps] = q.front();
        q.pop();

        int L = word.size();
        for (int i = 0; i < L; i++) {
            string next = word;
            for (char c = 'a'; c <= 'z'; c++) {
                next[i] = c;
                if (next == end) return steps + 1;
                if (dict.count(next) && !visited.count(next)) {
                    visited.insert(next);
                    q.push({next, steps + 1});
                }
            }
        }
    }
    return 0;
}

// ========== SLIDING PUZZLE (8-PUZZLE / 15-PUZZLE) ==========
// State encoded as string "012345678", goal = "012345678"
// 0 represents blank cell
int slidingPuzzle(vector<vector<int>>& board) {
    int R = board.size(), C = board[0].size();
    string start = "", goal = "";

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            start += (char)('0' + board[i][j]);

    for (int i = 0; i < R * C; i++) goal += (char)('0' + i);

    if (start == goal) return 0;

    // Neighbors of each position in flattened grid (for 2x3)
    // Generic: compute manually
    vector<vector<int>> neighbors(R * C);
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int pos = i * C + j;
            for (int d = 0; d < 4; d++) {
                int ni = i + dr[d], nj = j + dc[d];
                if (ni >= 0 && ni < R && nj >= 0 && nj < C)
                    neighbors[pos].push_back(ni * C + nj);
            }
        }
    }

    unordered_map<string, int> dist;
    queue<string> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        string state = q.front();
        q.pop();

        int zeroPos = state.find('0');

        for (int nb : neighbors[zeroPos]) {
            string next = state;
            swap(next[zeroPos], next[nb]);
            if (!dist.count(next)) {
                dist[next] = dist[state] + 1;
                if (next == goal) return dist[next];
                q.push(next);
            }
        }
    }
    return -1; // unsolvable
}

// ========== LOCK COMBINATION (simple implicit BFS) ==========
// Find min turns to open lock from "0000" to target
// Dead ends = forbidden combinations
int openLock(vector<string>& deadends, string target) {
    unordered_set<string> dead(deadends.begin(), deadends.end());
    string start = "0000";
    if (dead.count(start)) return -1;
    if (start == target) return 0;

    unordered_set<string> visited;
    queue<pair<string,int>> q;
    q.push({start, 0});
    visited.insert(start);

    while (!q.empty()) {
        auto [state, steps] = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            for (int d : {1, -1}) { // turn up or down
                string next = state;
                next[i] = (char)(((state[i] - '0') + d + 10) % 10 + '0');
                if (next == target) return steps + 1;
                if (!visited.count(next) && !dead.count(next)) {
                    visited.insert(next);
                    q.push({next, steps + 1});
                }
            }
        }
    }
    return -1;
}

int main() {
    // Word Ladder
    vector<string> wordList = {"hot","dot","dog","lot","log","cog"};
    cout << "Word Ladder hit→cog: " << wordLadderClean("hit", "cog", wordList) << "\n";

    // Sliding Puzzle
    vector<vector<int>> board = {{1,2,3},{4,0,5}};
    cout << "Sliding Puzzle: " << slidingPuzzle(board) << " moves\n";

    // Lock
    vector<string> dead = {"0201","0101","0102","1212","2002"};
    cout << "Open Lock to 0202: " << openLock(dead, "0202") << " steps\n";

    return 0;
}
