/*
 * Gray Code
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Convert integer n to Gray code
int toGray(int n) {
    return n ^ (n >> 1);
}

// Convert Gray code g back to integer
int fromGray(int g) {
    int n = 0;
    for (; g; g >>= 1)
        n ^= g;
    return n;
}

int main() {
    for (int i = 0; i < 16; i++) assert(fromGray(toGray(i)) == i);
    for (int i = 1; i < 16; i++) assert(__builtin_popcount(toGray(i) ^ toGray(i - 1)) == 1);
    cout << "Gray Code: all checks passed\n";
    return 0;
}
