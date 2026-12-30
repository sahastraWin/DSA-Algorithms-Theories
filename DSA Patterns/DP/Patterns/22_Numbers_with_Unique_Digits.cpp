#include <bits/stdc++.h>
using namespace std;

int memo[12][1024][2]; // [pos][usedMask][tight]
string numStr;
int totalDigits;

int solve(int pos, int usedMask, bool tight, bool leadingZero) {
    if (pos == totalDigits) return 1;

    if (!leadingZero && memo[pos][usedMask][tight] != -1)
        return memo[pos][usedMask][tight];

    int limit = tight ? (numStr[pos] - '0') : 9;
    int result = 0;

    for (int digit = 0; digit <= limit; digit++) {
        bool stillLeadingZero = leadingZero && digit == 0;

        // A real digit must not already be used
        if (!stillLeadingZero && (usedMask & (1 << digit))) continue;

        int newMask = stillLeadingZero ? 0 : (usedMask | (1 << digit));
        bool newTight = tight && (digit == limit);

        result += solve(pos + 1, newMask, newTight, stillLeadingZero);
    }

    if (!leadingZero) memo[pos][usedMask][tight] = result;
    return result;
}

int countNumbersWithUniqueDigits(int n) {
    numStr = string(n, '9'); // upper bound = 10^n - 1
    totalDigits = n;
    memset(memo, -1, sizeof(memo));
    return solve(0, 0, true, true);
}

int main() {
    cout << countNumbersWithUniqueDigits(2) << "\n"; // 91
    cout << countNumbersWithUniqueDigits(3) << "\n"; // 739
    return 0;
}

/*
🧠 INTUITION:
A bitmask of used digits tells us what we may still place. Leading zeros are
not "real" digits, so they must not enter the mask. That is why leadingZero is a
separate flag and why leading-zero states are not memoized.

⏱️ TC / SC:
Time O(digits * 2^10 * 10), Space O(digits * 2^10 * 2)
*/
