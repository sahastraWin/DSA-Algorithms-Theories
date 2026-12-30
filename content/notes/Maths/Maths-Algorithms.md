# 📘 Mathematics — Algorithms and Programs

> 🎯 After these notes you can code 19 maths algorithms used in contests and interviews: number theory, counting, geometry and transforms.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Maths"] --> B["Number theory: 1-8"]
  A --> C["Combinatorics: 9-11"]
  A --> D["Geometry: 12-15"]
  A --> E["Advanced: 16-19"]
```

## 🟡 NUMBER THEORY

### 1. Euclidean Algorithm

**Theory:** Find GCD of two numbers. Based on the property: gcd(a, b) = gcd(b, a % b). Recursion bottoms out when b = 0, at which point a is the GCD. Each step reduces the larger number significantly → O(log min(a,b)) steps.

```cpp
int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
int lcm(int a, int b) { return a / gcd(a, b) * b; } // divide first to avoid overflow
```

> 🧠 \_\_gcd(a, b) and std::gcd(a, b) (C++17) available as builtins.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/01_gcd_lcm.cpp`

```cpp file="Maths/Exercises/01_gcd_lcm.cpp"
```

### 2. Extended Euclidean Algorithm

**Theory:** Beyond finding GCD, finds integers x, y such that ax + by = gcd(a, b) (Bézout's Identity). Essential for computing modular inverses. Works by back-substituting from the base case of Euclidean recursion.

```cpp
int extGCD(int a, int b, int& x, int& y) {
    if(b == 0) { x = 1; y = 0; return a; }
    int x1, y1;
    int g = extGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
// Now: a*x + b*y = g
```

> 💡 If gcd(a,b) = 1, then x is the modular inverse of a mod b.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/02_extended_euclidean.cpp`

```cpp file="Maths/Exercises/02_extended_euclidean.cpp"
```

### 3. Sieve of Eratosthenes 🔥

**Theory:** Mark all multiples of each prime as composite. Start from 2, mark 4,6,8... then 3, mark 9,12... Skip already-marked. Inner loop starts at p² (everything below already marked by smaller primes). O(n log log n) — nearly linear.

```cpp
vector<bool> sieve(int n) {
    vector<bool> isPrime(n+1, true);
    isPrime[0] = isPrime[1] = false;
    for(int p = 2; (long long)p*p <= n; p++)
        if(isPrime[p])
            for(int j = p*p; j <= n; j += p)
                isPrime[j] = false;
    return isPrime;
}
```

Linear Sieve (O(n), each composite marked exactly once):

```cpp
vector<int> primes, spf(n+1, 0); // spf = smallest prime factor
for(int i = 2; i <= n; i++) {
    if(!spf[i]) { spf[i] = i; primes.push_back(i); }
    for(int p : primes) {
        if(p > spf[i] || i*p > n) break;
        spf[i*p] = p;
    }
}
```

> ⚡ Linear sieve also builds spf[] for instant factorization of any number in O(log n).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/03_sieve_of_eratosthenes.cpp`

```cpp file="Maths/Exercises/03_sieve_of_eratosthenes.cpp"
```

### 4. Modular Inverse

**Theory:** a⁻¹ mod m is a number x such that a\*x ≡ 1 (mod m). Exists iff gcd(a, m) = 1.

Method 1 — Fermat's Little Theorem (when m is prime): a⁻¹ = a^(m-2) mod m

```cpp
long long modInv(long long a, long long m) {
    return binpow(a, m-2, m); // m must be prime
}
```

Method 2 — Extended GCD (works for any coprime a, m):

```cpp
long long modInv(long long a, long long m) {
    long long x, y;
    extGCD(a, m, x, y);
    return (x % m + m) % m;
}
```

Method 3 — Inverse of 1..n (precompute all, O(n)):

```cpp
vector<long long> inv(n+1); inv[1] = 1;
for(int i = 2; i <= n; i++)
    inv[i] = (m - (m/i) * inv[m%i] % m) % m;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/04_modular_inverse.cpp`

```cpp file="Maths/Exercises/04_modular_inverse.cpp"
```

### 5. Chinese Remainder Theorem (CRT)

**Theory:** Given a system of congruences x ≡ r₁ (mod m₁), x ≡ r₂ (mod m₂), ... — if all moduli are pairwise coprime, a unique solution exists mod M = m₁×m₂×.... Each term: rᵢ × (M/mᵢ) × inv(M/mᵢ, mᵢ). Works for non-coprime moduli too with a modified merge.

```cpp
// Merge two congruences: x ≡ r1 (mod m1), x ≡ r2 (mod m2)
pair<long long,long long> crt(long long r1, long long m1, long long r2, long long m2) {
    long long x, y;
    long long g = extGCD(m1, m2, x, y);
    if((r2 - r1) % g != 0) return {-1, -1}; // no solution
    long long lcm = m1 / g * m2;
    long long ans = (r1 + m1 * ((r2 - r1) / g % (m2/g) * x % (m2/g))) % lcm;
    return {(ans + lcm) % lcm, lcm};
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/05_chinese_remainder_theorem.cpp`

```cpp file="Maths/Exercises/05_chinese_remainder_theorem.cpp"
```

### 6. Euler's Totient Function φ(n)

**Theory:** φ(n) = count of integers in [1, n] coprime to n. Formula: φ(n) = n × ∏(1 - 1/p) for all prime factors p of n. Key property: a^φ(n) ≡ 1 (mod n) if gcd(a,n)=1 (Euler's theorem — generalization of Fermat's).

```cpp
// Single value
int phi(int n) {
    int res = n;
    for(int p = 2; (long long)p*p <= n; p++)
        if(n % p == 0) {
            while(n % p == 0) n /= p;
            res -= res / p;
        }
    if(n > 1) res -= res / n;
    return res;
}

// Sieve for all values up to n — O(n log log n)
vector<int> phi(n+1); iota(phi.begin(), phi.end(), 0);
for(int i = 2; i <= n; i++)
    if(phi[i] == i) // i is prime
        for(int j = i; j <= n; j += i)
            phi[j] -= phi[j] / i;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/06_euler_totient.cpp`

```cpp file="Maths/Exercises/06_euler_totient.cpp"
```

### 7. Miller-Rabin Primality Test 🔥

**Theory:** Probabilistic test based on Fermat's little theorem + strong pseudoprime conditions. Write n-1 = 2^r × d. For a random base a: check aᵈ ≡ 1 or a^(2ʲd) ≡ -1 for some j. With fixed bases {2,3,5,7,11,13,17,19,23,29,31,37}, deterministic for all n < 3.3 × 10²⁴.

```cpp
long long mulmod(long long a, long long b, long long m) {
    return (__int128)a * b % m;
}
bool millerTest(long long n, long long a) {
    if(n % a == 0) return n == a;
    long long d = n-1; int r = 0;
    while(d % 2 == 0) d /= 2, r++;
    long long x = binpow(a, d, n);
    if(x == 1 || x == n-1) return true;
    for(int i = 0; i < r-1; i++) {
        x = mulmod(x, x, n);
        if(x == n-1) return true;
    }
    return false;
}
bool isPrime(long long n) {
    if(n < 2) return false;
    for(long long a : {2,3,5,7,11,13,17,19,23,29,31,37})
        if(!millerTest(n, a)) return false;
    return true;
}
```

✅ Deterministic for n < 3.3×10²⁴ with the listed bases. O(k log²n) per test.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/07_miller_rabin.cpp`

```cpp file="Maths/Exercises/07_miller_rabin.cpp"
```

#### 🎤 Interview Q&A

**❓ How does Miller-Rabin work, and is it reliable?**

For an odd n, write n − 1 = d·2^s with d odd. If n is prime, then for any base a the sequence a^d, a^2d, a^4d, … either starts with 1 or contains −1 before it becomes 1, because modulo a prime the only square roots of 1 are 1 and −1. If the pattern is broken, n is certainly composite. A composite number passes for at most a quarter of the bases. For 64-bit numbers the first twelve primes as bases give a proven correct answer, so the test is deterministic there. Products need __int128.

### 8. Pollard's Rho Factorization

**Theory:** Monte Carlo algorithm for integer factorization. Uses Floyd's cycle detection on a pseudo-random sequence f(x) = x² + c mod n. The "rho" shape: sequence eventually cycles. When gcd(|xᵢ - xⱼ|, n) > 1, a factor is found. Expected O(n^¼) per factor — far faster than trial division.

```cpp
long long pollardRho(long long n) {
    if(n % 2 == 0) return 2;
    long long x = rand() % (n-2) + 2, y = x, c = rand() % (n-1) + 1, d = 1;
    while(d == 1) {
        x = (mulmod(x, x, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        d = __gcd(abs(x-y), n);
    }
    return d == n ? pollardRho(n) : d; // retry if failed
}
// Full factorization: recursively factor using Miller-Rabin + Pollard's Rho
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/08_pollard_rho.cpp`

```cpp file="Maths/Exercises/08_pollard_rho.cpp"
```

#### 🎤 Interview Q&A

**❓ What is the idea behind Pollard's rho?**

Iterate x → x² + c modulo n. Modulo an unknown prime factor p, the values repeat after about √p steps, like in the birthday paradox. Two values that are equal modulo p but not modulo n give gcd(|x − y|, n) = a non-trivial factor. Floyd's cycle finding detects this with O(1) memory. The expected time is O(n^(1/4)), about 30 000 steps for 10^18. Combined with Miller-Rabin to stop at primes, it factorises any 64-bit number.

## 🟠 COMBINATORICS

### 9. Inclusion-Exclusion Principle

**Theory:** |A∪B∪C| = |A|+|B|+|C| - |A∩B| - |B∩C| - |A∩C| + |A∩B∩C|. Generalization: alternating sum of intersections. Used to count elements satisfying at least one condition by correcting for overcounting overlaps.

```cpp
// Count numbers in [1,n] divisible by at least one of p[]
// Using bitmask to enumerate all subsets of primes:
long long inclusionExclusion(int n, vector<int>& p) {
    int m = p.size(); long long ans = 0;
    for(int mask = 1; mask < (1<<m); mask++) {
        long long prod = 1; int bits = __builtin_popcount(mask);
        for(int i = 0; i < m; i++) if(mask>>i&1) prod *= p[i];
        ans += (bits%2==1 ? 1 : -1) * (n / prod);
    }
    return ans;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/09_inclusion_exclusion.cpp`

```cpp file="Maths/Exercises/09_inclusion_exclusion.cpp"
```

### 10. Catalan Numbers

**Theory:** Cₙ = C(2n,n)/(n+1). Counts: valid bracket sequences of length 2n, BSTs with n nodes, triangulations of (n+2)-gon, monotonic paths avoiding diagonal, and dozens more. Recurrence: Cₙ = Σ Cᵢ × Cₙ₋₁₋ᵢ for i=0..n-1.

```cpp
// C(n) = C(2n, n) / (n+1) using modular arithmetic
long long catalan(int n, long long MOD) {
    // precompute factorials and inverse factorials
    return fact[2*n] % MOD * inv_fact[n] % MOD * inv_fact[n+1] % MOD;
}

// First few: 1, 1, 2, 5, 14, 42, 132, 429, 1430...
// DP: dp[0]=dp[1]=1; dp[n] = sum(dp[i]*dp[n-1-i]) for i=0..n-1
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/10_catalan_numbers.cpp`

```cpp file="Maths/Exercises/10_catalan_numbers.cpp"
```

### 11. Burnside's Lemma (Pólya)

**Theory:** Count distinct objects under a group of symmetries. Number of distinct colorings = (1/|G|) × Σ |Fix(g)| where |Fix(g)| = number of configurations fixed by symmetry g. Used in necklace counting, cube coloring, etc.

```text
Example: Distinct necklaces of n beads, k colors
Symmetries = n rotations
For rotation by r: fixed if each cycle of length = gcd(r,n) has same color
Answer = (1/n) × Σ k^gcd(i,n) for i=0..n-1
```

```cpp
long long burnside(int n, int k) {
    long long ans = 0;
    for(int i = 0; i < n; i++)
        ans += (long long)pow(k, __gcd(i, n));
    return ans / n;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/11_burnside_lemma.cpp`

```cpp file="Maths/Exercises/11_burnside_lemma.cpp"
```

## 🟢 GEOMETRY

### 12. Cross Product & Dot Product

**Theory:** Foundation of all computational geometry.

Dot Product A·B = ax\*bx + ay\*by:

- Result is scalar
- = |A||B|cos θ → finds angle, checks perpendicularity (dot=0)
- Projection of A onto B = (A·B)/|B|

Cross Product A×B = ax\*by - ay\*bx:

- Result is scalar (magnitude of 3D z-component)
- > 0: B is counterclockwise from A
- < 0: B is clockwise from A
- = 0: A and B are collinear
- |A×B| = area of parallelogram

```cpp
struct P { long long x, y; };
long long dot(P a, P b)   { return a.x*b.x + a.y*b.y; }
long long cross(P a, P b) { return a.x*b.y - a.y*b.x; }
// Cross of vectors (b-a) and (c-a): orientation of triangle a,b,c
long long orient(P a, P b, P c) { return cross({b.x-a.x,b.y-a.y},{c.x-a.x,c.y-a.y}); }
// > 0: CCW, < 0: CW, = 0: collinear
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/12_cross_dot_product.cpp`

```cpp file="Maths/Exercises/12_cross_dot_product.cpp"
```

### 13. Convex Hull 🔥

**Theory:** Smallest convex polygon enclosing all given points. Graham Scan / Andrew's Monotone Chain: Sort by x (then y). Build lower hull left to right, upper hull right to left. At each step, remove points making a clockwise turn using cross product. O(n log n).

```cpp
vector<P> convexHull(vector<P> pts) {
    int n = pts.size(); if(n < 3) return pts;
    sort(pts.begin(), pts.end(), [](P a, P b){ return a.x<b.x||(a.x==b.x&&a.y<b.y); });
    vector<P> h;
    // Lower hull
    for(int i = 0; i < n; i++) {
        while(h.size()>=2 && orient(h[h.size()- 2],h.back(),pts[i])<=0) h.pop_back();
        h.push_back(pts[i]);
    }
    // Upper hull
    int lo = h.size()+1;
    for(int i = n-2; i >= 0; i--) {
        while(h.size()>=lo && orient(h[h.size()- 2],h.back(),pts[i])<=0) h.pop_back();
        h.push_back(pts[i]);
    }
    h.pop_back(); return h;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/13_convex_hull.cpp`

```cpp file="Maths/Exercises/13_convex_hull.cpp"
```

#### 🎤 Interview Q&A

**❓ Explain the monotone chain convex hull and how it treats collinear points.**

Sort the points by x and then y. Build the lower hull from left to right: while the last two points and the new one do not make a counter-clockwise turn, remove the middle one. Do the same from right to left for the upper hull. The cross product gives the turn direction without any division. If I pop when the cross product is ≤ 0, collinear points on the border are removed; with < 0 they stay. Sorting costs O(N log N) and the scans are O(N), since each point is pushed and popped at most once per hull.

### 14. Shoelace Formula

**Theory:** Compute area of any simple (non-self-intersecting) polygon given vertices in order. Sum of cross products of consecutive vertex pairs, divide by 2. Works for both clockwise and counterclockwise vertex orderings (take absolute value).

```cpp
// Vertices in order (0-indexed), can be CW or CCW
long long shoelace(vector<P>& pts) {
    long long area = 0; int n = pts.size();
    for(int i = 0; i < n; i++) {
        int j = (i+1) % n;
        area += pts[i].x * pts[j].y;
        area -= pts[j].x * pts[i].y;
    }
    return abs(area); // = 2 * actual area (use /2.0 for doubles)
}
// For integer coordinates, area = shoelace()/2 (exact with long long)
```

> 💡 Pick's Theorem: Area = I + B/2 - 1, where I = interior lattice points, B = boundary lattice points.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/14_shoelace_formula.cpp`

```cpp file="Maths/Exercises/14_shoelace_formula.cpp"
```

### 15. Closest Pair of Points

**Theory:** Find minimum distance between any two of n points in O(n log n). Divide and conquer: split by median x, solve each half recursively, then check the strip of width 2δ around the dividing line (where δ = min of two halves). Key insight: strip contains O(1) points per δ×δ box → only \~7 neighbors to check per point.

```cpp
// Sort by x, recurse on left/right halves
// After getting δ = min(left_δ, right_δ):
// Filter points within δ of mid_x, sort by y
// For each strip point, check only next 7 points
double closestStrip(vector<P>& strip, double d) {
    sort(strip.begin(), strip.end(), [](P a,P b){return a.y<b.y;});
    for(int i = 0; i < strip.size(); i++)
        for(int j = i+1; j<strip.size() && strip[j].y-strip[i].y<d; j++)
            d = min(d, dist(strip[i], strip[j]));
    return d;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/15_closest_pair_points.cpp`

```cpp file="Maths/Exercises/15_closest_pair_points.cpp"
```

## 🔴 ADVANCED CP

### 16. FFT / NTT (Fast Fourier / Number Theoretic Transform) 🔥

**Theory:** Multiply two polynomials of degree n in O(n log n) instead of O(n²). Convert coefficient representation → value representation (using DFT), pointwise multiply, inverse DFT back.

FFT uses complex roots of unity. NTT uses modular arithmetic (mod a prime p = c×2^k+1) — exact, no floating point errors. Used for: polynomial multiplication, big integer multiplication, string matching with wildcards, convolutions.

```cpp
// NTT (mod 998244353 = 119 * 2^23 + 1, primitive root = 3)
const int MOD = 998244353, g = 3;
void ntt(vector<int>& a, bool inv) {
    int n = a.size();
    for(int i=1,j=0;i<n;i++){int b=n>>1;for(;j&b;b>>=1)j^=b;j^=b;if(i<j)swap(a[i],a[j]);}
    for(int len=2;len<=n;len<<=1){
        long long w=inv?binpow(g,MOD-1-(MOD- 1)/len,MOD):binpow(g,(MOD-1)/len,MOD);
        for(int i=0;i<n;i+=len){long long wn=1;
            for(int j=0;j<len/2;j++,wn=wn*w%MOD){
                int u=a[i+j],v=a[i+j+len/2]*wn%MOD;
                a[i+j]=(u+v)%MOD;a[i+j+len/2]=(u- v+MOD)%MOD;}}
    }
    if(inv){long long ni=binpow(n,MOD- 2,MOD);for(int&x:a)x=x*ni%MOD;}
}
vector<int> multiply(vector<int> a, vector<int> b) {
    int n=1; while(n<a.size()+b.size()) n<<=1;
    a.resize(n); b.resize(n); ntt(a,false); ntt(b,false);
    for(int i=0;i<n;i++) a[i]=(long long)a[i]*b[i]%MOD;
    ntt(a,true); return a;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/16_ntt_polynomial_multiplication.cpp`

```cpp file="Maths/Exercises/16_ntt_polynomial_multiplication.cpp"
```

#### 🎤 Interview Q&A

**❓ Why does the FFT multiply polynomials in O(N log N), and when is NTT better?**

A polynomial of degree below N is fixed by its values at N points, and in that form multiplication is point by point, O(N). The FFT moves between coefficients and values in O(N log N), because at roots of unity the even and odd parts can be computed once and reused for two points. The three steps are transform, multiply, and transform back. FFT uses floating-point numbers, so large coefficients may be rounded wrongly. NTT does the same with integers modulo a prime such as 998244353, so it is exact, but the answer is modulo that prime.

### 17. Matrix Exponentiation 🔥

**Theory:** Any linear recurrence (Fibonacci, tribonacci, etc.) can be expressed as matrix multiplication. To find the n-th term, raise the transformation matrix to the n-th power using binary exponentiation on matrices. O(k³ log n) where k = matrix size.

```cpp
typedef vector<vector<long long>> Matrix;
const long long MOD = 1e9+7;
Matrix multiply(Matrix& A, Matrix& B) {
    int n=A.size(); Matrix C(n,vector<long long>(n,0));
    for(int i=0;i<n;i++) for(int k=0;k<n;k++) if(A[i][k])
        for(int j=0;j<n;j++) C[i][j]=(C[i][j]+A[i][k]*B[k][j])%MOD;
    return C;
}
Matrix matpow(Matrix A, long long p) {
    int n=A.size(); Matrix R(n,vector<long long>(n,0));
    for(int i=0;i<n;i++) R[i][i]=1; // identity
    for(;p;p>>=1,A=multiply(A,A)) if(p&1) R=multiply(R,A);
    return R;
}
// Fibonacci: [[1,1],[1,0]]^n gives F(n) at [0][0]
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/17_matrix_exponentiation.cpp`

```cpp file="Maths/Exercises/17_matrix_exponentiation.cpp"
```

### 18. Gaussian Elimination

**Theory:** Solve systems of linear equations by row-reducing an augmented matrix to row echelon form via elementary row operations. Also used in competitive programming for XOR basis (linear basis over GF(2)) — find linearly independent set of XOR vectors.

**For real-valued linear systems:**

```cpp
// Solves Ax = b, returns solution vector or detects no/infinite solutions
double eps = 1e-9;
int gaussElim(vector<vector<double>>& A, vector<double>& x) {
    int n=A.size(); // A is n×(n+1) augmented matrix
    for(int col=0,row=0; col<n && row<n; col++) {
        int pivot=row;
        for(int i=row+1;i<n;i++)
if(abs(A[i][col])>abs(A[pivot][col])) pivot=i;
        swap(A[row],A[pivot]);
        if(abs(A[row][col])<eps) continue;
        for(int i=0;i<n;i++) if(i!=row){
            double f=A[i][col]/A[row][col];
            for(int j=col;j<=n;j++) A[i][j]-=f*A[row][j];
        }
        row++;
    }
    // back-substitute to get x
}
```

**For XOR basis (GF(2)):**

```cpp
int basis[30]={};
void insert(int x) {
    for(int i=29;i>=0;i--){
        if(!(x>>i&1)) continue;
        if(!basis[i]){basis[i]=x;return;}
        x^=basis[i];
    }
} // same as Linear Basis from bit manipulation!
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/18_gaussian_elimination.cpp`

```cpp file="Maths/Exercises/18_gaussian_elimination.cpp"
```

### 19. Möbius Inversion

**Theory:** If f(n) = Σ g(d) for all divisors d of n, then g(n) = Σ μ(n/d) × f(d). The Möbius function μ(n): 0 if n has squared prime factor, (-1)^k if n has k distinct prime factors, 1 if n=1. Powerful tool for number-theoretic sum inversion, counting coprime pairs, Euler's totient via Möbius.

```cpp
// Compute Möbius function for all i up to n using sieve
vector<int> mu(n+1, 1); vector<bool> composite(n+1,false);
vector<int> primes;
for(int i=2;i<=n;i++){
    if(!composite[i]){ primes.push_back(i); mu[i]=-1; }
    for(int p:primes){
        if(i*p>n) break;
        composite[i*p]=true;
        if(i%p==0){ mu[i*p]=0; break; }
        mu[i*p]=-mu[i];
    }
}
// mu[i]: 0 if not squarefree, ±1 based on prime factor count
```

> 💡 Key identity: Σ μ(d) = [n==1] (sum over all d|n). Used for coprime counting: pairs (a,b) with gcd=1 in [1,n] = Σ μ(d) × floor(n/d)².

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Maths/Exercises/19_mobius_inversion.cpp`

```cpp file="Maths/Exercises/19_mobius_inversion.cpp"
```

## 📊 Master Reference Table

| Topic | Core Idea | Complexity |
|---|---|---|
| Euclidean GCD | gcd(a,b)=gcd(b,a%b) | O(log min(a,b)) |
| Extended GCD | Bézout coefficients ax+by=gcd | O(log min(a,b)) |
| Sieve of Eratosthenes | Mark multiples from p² | O(n log log n) |
| Linear Sieve | Each composite marked once | O(n) |
| Modular Inverse (Fermat) | a^(p-2) mod p | O(log p) |
| Modular Inverse (ExtGCD) | Works any coprime mod | O(log m) |
| CRT | Merge congruences | O(log m) per merge |
| Euler Totient | φ(n) = n∏(1-1/p) | O(√n) single / O(n log log n) sieve |
| Miller-Rabin | Strong pseudoprime test | O(k log²n) |
| Pollard's Rho | Cycle detection factorization | O(n^¼) expected |
| Inclusion-Exclusion | Alternating union/intersection | O(2^k × k) |
| Catalan Numbers | C(2n,n)/(n+1) | O(n) with precomp |
| Burnside's Lemma | Average fixed points | O(\|G\| × fix calc) |
| Cross/Dot Product | Orientation, area, angle | O(1) |
| Convex Hull | Andrew's Monotone Chain | O(n log n) |
| Shoelace Formula | Polygon area | O(n) |
| Closest Pair | D&C + strip check | O(n log n) |
| FFT / NTT | Polynomial multiplication | O(n log n) |
| Matrix Exponentiation | Linear recurrences | O(k³ log n) |
| Gaussian Elimination | Linear system / XOR basis | O(n³) / O(n log MAX) |
| Möbius Inversion | NT sum inversion via μ | O(n log log n) |

## ⚡ Essential Math Identities Cheat Sheet

```text
gcd(a,b) × lcm(a,b) = a × b
a^φ(n) ≡ 1 (mod n)  [gcd(a,n)=1]  ← Euler's theorem
a^(p-1) ≡ 1 (mod p) [p prime]     ← Fermat's little theorem
C(n,k) = C(n-1,k-1) + C(n-1,k)   ← Pascal's recurrence
Catalan: 1,1,2,5,14,42,132...
Sum of divisors of n = ∏(p^(a+1)-1)/(p-1) over prime powers p^a || n
φ(p^k) = p^k - p^(k-1)
φ(mn) = φ(m)φ(n) if gcd(m,n)=1  ← multiplicative
Number of divisors of n = ∏(aᵢ+1) where n = ∏pᵢ^aᵢ
```

