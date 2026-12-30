/*
 * Pascal's Triangle - O(n^2) Alternative
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<vector<long long>> pascal(int n, long long mod) {
    vector<vector<long long>> C(n + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++)
            C[i][j] = (C[i-1][j-1] + C[i-1][j]) % mod;
    }
    return C;
}

int main() {
    auto p = pascal(10, 1000000007);
    assert(p[5][2] == 10 && p[10][5] == 252);
    cout << "Pascal's Triangle: all checks passed\n";
    return 0;
}
