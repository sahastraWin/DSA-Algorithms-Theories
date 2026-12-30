/*
 * Fibonacci via Matrix Exponentiation
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

typedef vector<vector<long long>> Matrix;
const long long MOD = 1e9 + 7;

Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            if (A[i][k])
                for (int j = 0; j < n; j++)
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
    return C;
}

Matrix matPow(Matrix A, long long p) {
    int n = A.size();
    // Identity matrix
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1;

    while (p > 0) {
        if (p & 1) result = multiply(result, A);
        A = multiply(A, A);
        p >>= 1;
    }
    return result;
}

long long fibonacci(long long n) {
    if (n <= 1) return n;

    Matrix A = {{1, 1}, {1, 0}};
    Matrix result = matPow(A, n);
    return result[0][1];  // F(n)
}

int main() {
    assert(fibonacci(10) == 55 && fibonacci(1) == 1);
    cout << "Fibonacci via Matrix Exponentiation: all checks passed\n";
    return 0;
}
