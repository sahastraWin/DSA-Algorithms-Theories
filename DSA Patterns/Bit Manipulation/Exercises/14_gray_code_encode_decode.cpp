/*
=============================================================================
  GRAY CODE — Reflected Binary Code
=============================================================================
  INTUITION:
  Gray code is a binary encoding where CONSECUTIVE numbers differ by
  EXACTLY ONE BIT. Also called "reflected binary code."

  ENCODING: gray(n) = n ^ (n >> 1)
    This simple formula produces the nth Gray code directly!

  Why it works: in binary, n and n+1 differ in several positions (due to
  carries). The XOR with n>>1 cleverly cancels all but the highest changed bit.

  DECODING: given Gray code g, recover original n.
    n = g ^ (g>>1) ^ (g>>2) ^ (g>>4) ^ ...
    Each XOR progressively "un-reflects" the code.

  APPLICATIONS:
    - Rotary encoders: only one bit changes per position → no ambiguous
      intermediate states when reading (prevents misreads at transitions).
    - Towers of Hanoi: each move corresponds to flipping one bit in Gray code.
    - Karnaugh map ordering (adjacent cells differ by one variable).
    - Board game states where consecutive positions differ by one move.

  Think: regular binary counting can change many bits at once (e.g., 0111→1000).
  Gray code ensures smooth single-bit transitions — like a dial that clicks
  one position at a time without ambiguous intermediate reads.

  Encode/Decode: TC: O(log n), SC: O(1)
  Generate all:  TC: O(2^n),   SC: O(2^n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int grayEncode(int n) {
    return n ^ (n >> 1);
}

int grayDecode(int g) {
    int n = g;
    n ^= (n >> 1);
    n ^= (n >> 2);
    n ^= (n >> 4);
    n ^= (n >> 8);
    n ^= (n >> 16);
    return n;
}

// Generate all Gray codes for n bits
vector<int> generateGrayCodes(int n) {
    vector<int> codes(1 << n);
    for (int i = 0; i < (1 << n); i++)
        codes[i] = grayEncode(i);
    return codes;
}

// Verify: consecutive Gray codes differ by exactly 1 bit
bool verifyGrayCode(int n) {
    auto codes = generateGrayCodes(n);
    for (int i = 1; i < (int)codes.size(); i++) {
        int diff = codes[i] ^ codes[i-1];
        if (__builtin_popcount(diff) != 1) return false;
    }
    // Also check wrap-around (last → first)
    int diff = codes.back() ^ codes.front();
    return __builtin_popcount(diff) == 1;
}

// Towers of Hanoi: which disk moves at step k?
// (smallest disk = 0, largest = n-1)
// At step k (1-indexed), the disk to move is __builtin_ctz(k)
void towersOfHanoi_GrayCode(int n) {
    int total_steps = (1 << n) - 1;
    cout << "Towers of Hanoi (" << n << " disks, " << total_steps << " moves):\n";
    for (int step = 1; step <= total_steps; step++) {
        int disk = __builtin_ctz(step); // position of lowest set bit
        cout << "  Step " << step << ": move disk " << disk << "\n";
    }
}

// Find the position in Gray code sequence of a given code
// (inverse: given Gray code, find its index)
int grayCodeIndex(int g) {
    return grayDecode(g); // decoding gives the index
}

int main() {
    cout << "===== Gray Code Table (4 bits) =====\n";
    cout << "  i  binary  gray   check\n";
    for (int i = 0; i < 16; i++) {
        int gc = grayEncode(i);
        int dec = grayDecode(gc);
        cout << "  " << setw(2) << i
             << "  " << bitset<4>(i)
             << "   " << bitset<4>(gc)
             << "   decode=" << dec
             << (dec == i ? " ✓" : " ✗") << "\n";
    }

    cout << "\n===== Verify: Consecutive Codes Differ by 1 Bit =====\n";
    for (int n = 1; n <= 6; n++)
        cout << "n=" << n << ": " << (verifyGrayCode(n) ? "VALID ✓" : "INVALID ✗") << "\n";

    cout << "\n===== Encode / Decode =====\n";
    for (int x : {0, 5, 10, 15, 100, 255}) {
        int encoded = grayEncode(x);
        int decoded = grayDecode(encoded);
        cout << x << " → encode → " << encoded
             << " → decode → " << decoded
             << (decoded == x ? " ✓" : " ✗") << "\n";
    }

    cout << "\n===== Single-bit Change Property =====\n";
    auto codes = generateGrayCodes(4);
    cout << "Consecutive differences (should all be 1 bit):\n";
    for (int i = 1; i < (int)codes.size(); i++) {
        int xorDiff = codes[i] ^ codes[i-1];
        cout << "  " << bitset<4>(codes[i-1]) << " → " << bitset<4>(codes[i])
             << " (XOR=" << bitset<4>(xorDiff)
             << ", popcount=" << __builtin_popcount(xorDiff) << ")\n";
    }

    cout << "\n===== Towers of Hanoi via Gray Code =====\n";
    towersOfHanoi_GrayCode(3);

    return 0;
}
