#include <bits/stdc++.h>
using namespace std;

typedef vector<vector<long long>> Matrix;
const long long MOD = 1e9 + 7;

Matrix multiply(const Matrix& A, const Matrix& B) {
    int size = A.size();
    Matrix C(size, vector<long long>(size, 0));
    for (int i = 0; i < size; i++)
        for (int k = 0; k < size; k++)
            if (A[i][k])
                for (int j = 0; j < size; j++)
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
    return C;
}

Matrix matpow(Matrix base, long long power) {
    int size = base.size();
    Matrix result(size, vector<long long>(size, 0));
    for (int i = 0; i < size; i++) result[i][i] = 1; // identity

    while (power > 0) {
        if (power & 1) result = multiply(result, base);
        base = multiply(base, base);
        power >>= 1;
    }
    return result;
}

// dp[n] = coefficients[0]*dp[n-1] + coefficients[1]*dp[n-2] + ...
// initialValues = {dp[0], dp[1], ..., dp[k-1]}
long long linearRecurrence(vector<long long>& coefficients,
                           vector<long long>& initialValues, long long n) {
    int k = coefficients.size();
    if (n < k) return initialValues[n] % MOD;

    // Transition matrix: first row = coefficients, sub-diagonal of 1s shifts the state
    Matrix transition(k, vector<long long>(k, 0));
    for (int j = 0; j < k; j++) transition[0][j] = coefficients[j] % MOD;
    for (int i = 1; i < k; i++) transition[i][i - 1] = 1;

    Matrix powered = matpow(transition, n - (k - 1));

    // State vector at index k-1 is [dp[k-1], dp[k-2], ..., dp[0]]
    long long answer = 0;
    for (int j = 0; j < k; j++) {
        answer = (answer + powered[0][j] * (initialValues[k - 1 - j] % MOD)) % MOD;
    }
    return answer;
}

int main() {
    // Fibonacci: dp[n] = dp[n-1] + dp[n-2], dp[0] = 0, dp[1] = 1
    vector<long long> coefficients = {1, 1};
    vector<long long> initialValues = {0, 1};

    cout << linearRecurrence(coefficients, initialValues, 10) << "\n";                 // 55
    cout << linearRecurrence(coefficients, initialValues, 1000000000000000000LL) << "\n"; // F(10^18) mod 1e9+7
    return 0;
}

/*
🧠 INTUITION:
A linear recurrence advances a fixed-size "window" of k values by the same linear
map every step. Applying that map n times is a matrix power, and matrix power
needs only O(log n) multiplications via repeated squaring.

⏱️ TC / SC:
Time O(k^3 log n), Space O(k^2)
*/
