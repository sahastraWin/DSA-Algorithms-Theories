/*
 * Problem: Given a 2^k × 2^k board with ONE cell missing,
 * tile the rest with L-shaped trominos (each covers 3 cells in L-shape).
 * Count is always possible and unique for any missing cell.
 * Find and print the tiling (assign each tromino a unique ID).
 *
 * Input: k=2 (4×4 board), missing cell = (0, 0)
 *
 * Output: Tiling assignment grid
 *
 * Intuition (Divide and Conquer + Greedy placement):
 * - Key insight: ANY 2^k × 2^k board with one missing cell
 *   can be tiled by L-trominos
 * - DIVIDE: Split board into 4 quadrants of size 2^(k-1) × 2^(k-1)
 * - The missing cell is in exactly ONE quadrant
 * - Place ONE L-tromino at the CENTER covering one cell from each
 *   of the OTHER three quadrants → each quadrant now has exactly one missing cell
 * - CONQUER: Recursively tile each quadrant
 * - This is NOT DP but shows tiling problems often use recursion
 *
 * This is a classic recursive construction, not DP.
 * However it demonstrates the THINKING behind tiling problems:
 * break into subproblems, place tiles at boundaries.
 *
 * TC: O(4^k) = O(N^2) where N = 2^k (board size)
 * SC: O(4^k) for the board + O(k) recursion stack
 */

#include <bits/stdc++.h>
using namespace std;

int board[1025][1025];
int trominoID = 0;

// Tile a 2^k x 2^k board with top-left corner (r,c)
// The missing cell is at (mr, mc)
void tileTromino(int r, int c, int mr, int mc, int size) {
    if (size == 1) return;  // base: 1x1 board (the missing cell itself)

    int half = size / 2;
    int id = ++trominoID;

    // Determine which quadrant contains the missing cell
    int midR = r + half, midC = c + half;

    // Place L-tromino at center covering 3 quadrants (not the one with missing)
    // Top-left quadrant: missing if (mr < midR && mc < midC)
    if (mr < midR && mc < midC) {
        // Missing in top-left: place tromino at center covering other 3
        board[midR-1][midC]   = id;  // top-right quadrant corner
        board[midR][midC-1]   = id;  // bottom-left quadrant corner
        board[midR][midC]     = id;  // bottom-right quadrant corner
        tileTromino(r,     c,     mr, mc,    half);  // top-left (has missing)
        tileTromino(r,     midC,  midR-1, midC, half);  // top-right
        tileTromino(midR,  c,     midR, midC-1, half);  // bottom-left
        tileTromino(midR,  midC,  midR, midC,   half);  // bottom-right
    }
    else if (mr < midR && mc >= midC) {
        // Missing in top-right
        board[midR-1][midC-1] = id;
        board[midR][midC-1]   = id;
        board[midR][midC]     = id;
        tileTromino(r,    c,     midR-1, midC-1, half);
        tileTromino(r,    midC,  mr, mc,          half);
        tileTromino(midR, c,     midR, midC-1,    half);
        tileTromino(midR, midC,  midR, midC,      half);
    }
    else if (mr >= midR && mc < midC) {
        // Missing in bottom-left
        board[midR-1][midC-1] = id;
        board[midR-1][midC]   = id;
        board[midR][midC]     = id;
        tileTromino(r,    c,     midR-1, midC-1, half);
        tileTromino(r,    midC,  midR-1, midC,   half);
        tileTromino(midR, c,     mr, mc,          half);
        tileTromino(midR, midC,  midR, midC,      half);
    }
    else {
        // Missing in bottom-right
        board[midR-1][midC-1] = id;
        board[midR-1][midC]   = id;
        board[midR][midC-1]   = id;
        tileTromino(r,    c,     midR-1, midC-1, half);
        tileTromino(r,    midC,  midR-1, midC,   half);
        tileTromino(midR, c,     midR, midC-1,   half);
        tileTromino(midR, midC,  mr, mc,          half);
    }
}

int main() {
    int k, mr, mc;
    cin >> k >> mr >> mc;
    int size = (1 << k);

    memset(board, 0, sizeof(board));
    board[mr][mc] = -1;  // mark missing cell

    tileTromino(0, 0, mr, mc, size);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            cout << board[i][j] << "\t";
        cout << "\n";
    }

    /*
     * TC: O(4^k) = O(N^2) where N = 2^k
     * SC: O(N^2) board + O(k) stack
     */
}
