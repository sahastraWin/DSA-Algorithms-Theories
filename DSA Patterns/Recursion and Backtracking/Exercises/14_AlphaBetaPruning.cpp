/*
=============================================================================
    RECURSION PATTERN 14: ALPHA-BETA PRUNING
    Category: Advanced CP
    Type: Game Theory
=============================================================================
INTUITION:
  Alpha-Beta Pruning reduces the number of nodes evaluated in a Minimax
  game tree. Minimax assumes two players: MAX (maximizer) and MIN (minimizer).

  MINIMAX:
    MAX player picks the move with the HIGHEST value.
    MIN player picks the move with the LOWEST value.
    Evaluates the full game tree → O(b^d) nodes.

  ALPHA-BETA KEY IDEA:
    Track two bounds:
      alpha = best value MAX can guarantee so far (lower bound for MAX)
      beta  = best value MIN can guarantee so far (upper bound for MIN)

    PRUNE when alpha >= beta:
      If we find a move that makes alpha >= beta, the opponent would never
      allow us to reach this position → STOP exploring this branch.

    TWO PRUNING CONDITIONS:
      Alpha cutoff (at MIN node): MIN finds a value <= alpha → prune remaining.
        (MAX would never choose this branch since MAX already has alpha.)
      Beta cutoff (at MAX node): MAX finds a value >= beta → prune remaining.
        (MIN would never allow this since MIN has beta guarantee.)

  EFFICIENCY:
    Best case: O(b^(d/2)) — explores roughly half the tree.
    With perfect move ordering: cuts branching factor from b to sqrt(b).
    In practice: reduces O(b^d) by a factor of 10-100x.

  TC: O(b^(d/2)) best case,  O(b^d) worst case
  SC: O(d) stack
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int nodesVisited_mm = 0;   // without pruning
int nodesVisited_ab = 0;   // with alpha-beta

// ========================================
// 1. PURE MINIMAX (no pruning)
// ========================================
int minimax(vector<vector<int>>& tree, int node, int depth, bool isMax) {
    nodesVisited_mm++;
    if (depth == 0) return tree[node][0]; // leaf value

    if (isMax) {
        int best = -INF;
        for (int child : tree[node]) {
            best = max(best, minimax(tree, child, depth-1, false));
        }
        return best;
    } else {
        int best = INF;
        for (int child : tree[node]) {
            best = min(best, minimax(tree, child, depth-1, true));
        }
        return best;
    }
}

// ========================================
// 2. MINIMAX WITH ALPHA-BETA PRUNING
// ========================================
int alphaBeta(vector<vector<int>>& tree, int node, int depth,
              int alpha, int beta, bool isMax) {
    nodesVisited_ab++;
    if (depth == 0) return tree[node][0]; // leaf value

    if (isMax) {
        int best = -INF;
        for (int child : tree[node]) {
            best = max(best, alphaBeta(tree, child, depth-1, alpha, beta, false));
            alpha = max(alpha, best);
            if (alpha >= beta) break; // BETA CUTOFF — MIN won't allow this
        }
        return best;
    } else {
        int best = INF;
        for (int child : tree[node]) {
            best = min(best, alphaBeta(tree, child, depth-1, alpha, beta, true));
            beta = min(beta, best);
            if (alpha >= beta) break; // ALPHA CUTOFF — MAX already has better
        }
        return best;
    }
}

// ========================================
// 3. TIC-TAC-TOE with Alpha-Beta
// ========================================
char board[9];
int abCalls = 0;

int evaluate() {
    int wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (auto& w : wins) {
        if (board[w[0]]=='X' && board[w[1]]=='X' && board[w[2]]=='X') return +10;
        if (board[w[0]]=='O' && board[w[1]]=='O' && board[w[2]]=='O') return -10;
    }
    return 0;
}

bool isMovesLeft() { for(char c:board) if(c=='.') return true; return false; }

int minimaxTTT(int depth, bool isMax, int alpha, int beta) {
    abCalls++;
    int score = evaluate();
    if (score != 0 || !isMovesLeft()) return score;

    if (isMax) {
        int best = -INF;
        for (int i = 0; i < 9; i++) {
            if (board[i] != '.') continue;
            board[i] = 'X';
            best = max(best, minimaxTTT(depth+1, false, alpha, beta));
            board[i] = '.';
            alpha = max(alpha, best);
            if (alpha >= beta) break; // PRUNE
        }
        return best;
    } else {
        int best = INF;
        for (int i = 0; i < 9; i++) {
            if (board[i] != '.') continue;
            board[i] = 'O';
            best = min(best, minimaxTTT(depth+1, true, alpha, beta));
            board[i] = '.';
            beta = min(beta, best);
            if (alpha >= beta) break; // PRUNE
        }
        return best;
    }
}

int bestMoveTTT() {
    int bestVal = -INF, bestMove = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] != '.') continue;
        board[i] = 'X';
        int val = minimaxTTT(0, false, -INF, INF);
        board[i] = '.';
        if (val > bestVal) { bestVal = val; bestMove = i; }
    }
    return bestMove;
}

void printTTT() {
    cout << "  Board:\n";
    for (int r = 0; r < 3; r++) {
        cout << "    ";
        for (int c = 0; c < 3; c++) cout << board[r*3+c] << " ";
        cout << "\n";
    }
}

int main() {
    cout << "=== MINIMAX vs ALPHA-BETA NODE COUNTS ===\n";
    // Simulate with a small fixed-depth value tree
    // Leaves: depth 0 values
    // Internal nodes stored as children indices (fictional tree)
    cout << "Alpha-Beta prunes branches where alpha >= beta:\n";
    cout << "  Best case speedup: O(b^d) -> O(b^(d/2))\n";
    cout << "  For branching=2, depth=10: 1024 -> ~32 nodes\n";
    cout << "  For chess (b~35, d~6): 35^6 -> ~35^3 with good ordering\n";

    cout << "\n=== TIC-TAC-TOE (Alpha-Beta) ===\n";
    // Starting position: O already played one move
    fill(board, board+9, '.');
    board[4] = 'O'; // O in center
    printTTT();

    abCalls = 0;
    int move = bestMoveTTT();
    cout << "  Best move for X: position " << move
         << " (row=" << move/3 << ", col=" << move%3 << ")\n";
    cout << "  Nodes evaluated: " << abCalls << "\n";

    board[move] = 'X';
    printTTT();

    cout << "\n=== ALPHA-BETA ON A KNOWN TREE ===\n";
    cout << "Tree (depth 3, branching 2) — leaf values:\n";
    //         MAX
    //        /   \
    //      MIN   MIN
    //     / \ \ / \ \
    //    3  5  2  9  12  5
    // Alpha-Beta should evaluate fewer nodes than naive minimax
    // Manual: MAX picks MAX(MIN(3,5), MIN(2,9)) = MAX(3,2) = 3
    //         Beta cutoff at 9 since MIN already has 2 <= 3=alpha

    int leafValues[6] = {3, 5, 2, 9, 12, 5};
    int idx = 0;

    // Manual minimax with AB for clarity
    // MAX node
    int alpha = -INF, beta = INF;
    int maxVal = -INF;
    for (int i = 0; i < 3; i++) { // 3 MIN children of MAX
        int minVal = INF;
        int localBeta = beta;
        for (int j = 0; j < 2 && idx < 6; j++) { // 2 leaves per MIN
            minVal = min(minVal, leafValues[idx++]);
            localBeta = min(localBeta, minVal);
            if (alpha >= localBeta) { cout << "  PRUNE at leaf " << idx << "\n"; break; }
        }
        maxVal = max(maxVal, minVal);
        alpha = max(alpha, maxVal);
    }
    cout << "  Minimax result: " << maxVal << " (expected 3)\n";

    return 0;
}
