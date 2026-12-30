# 📘 Maths for DSA — Complete Theory

> 🎯 After these notes you can work safely with modular arithmetic, inverses, primes, combinatorics and matrix powers, and explain each formula in place of quoting it.

> ⚠️ Corrected in this edition: The fast power trace for exponent 13 was recalculated, and Lucas' theorem now uses a separate small C(n, r, p) in place of calling itself for ever.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Modular arithmetic"] --> B["Fast power"]
  B --> C["Modular inverse"]
  C --> D["nCr, Catalan"]
  E["GCD"] --> C
  F["Primes, sieve"] --> G["Totient, divisors"]
  B --> H["Matrix power"]
```

## 🧠 1. Why Maths in DSA?

Mathematics is the backbone of competitive programming and DSA. You are not doing algebra for its own sake — every concept here directly unlocks a class of problems that pure data structures cannot solve alone.

**The single most important idea:** recognise the mathematical pattern hidden inside a problem, and a hard problem becomes trivial.

**Topics covered here:**

- Modular Arithmetic
- Prime Numbers & Sieve
- GCD, LCM & Euclidean Algorithm
- Modular Inverse
- Fast Exponentiation
- Combinatorics & Binomial Coefficients
- Catalan Numbers
- Inclusion-Exclusion Principle
- Number Theory (Euler's Totient, Divisors)
- Bit Manipulation as Maths
- Matrix Exponentiation

## 🔷 PART 1 — Modular Arithmetic

## 🧠 2. What Is Modular Arithmetic and Why Does It Exist?

In competitive programming, answers can be astronomically large — combinatorics problems routinely produce numbers with millions of digits. The problem always says "output the answer modulo 10^9 + 7".

Modular arithmetic lets you keep numbers small while preserving the mathematical relationships between them.

> 💡 Think of a clock. After 12, you wrap back to 1. That's modulo 12. All arithmetic still works — adding 3 hours to 11 o'clock gives 2 o'clock. Modular arithmetic is just arithmetic on a number circle.

**The formal definition:**

```text
a ≡ b (mod m)  means  m divides (a - b)
```

**In code:** a % m == b % m

## 📦 3. The Four Rules of Modular Arithmetic

These four rules are the foundation of everything:

```text
(a + b) % m = ((a % m) + (b % m)) % m       ✅ Addition
(a - b) % m = ((a % m) - (b % m) + m) % m   ✅ Subtraction (+ m to avoid negative)
(a * b) % m = ((a % m) * (b % m)) % m       ✅ Multiplication
(a / b) % m = (a * modInverse(b, m)) % m    ✅ Division (NOT simply a/b % m)
```

> ⚠️ Division does NOT distribute over mod directly. (a / b) % m ≠ (a % m) / (b % m). You need modular inverse for division (covered in Part 3).

> ⚠️ Subtraction can go negative. Always add m before taking mod:

```cpp
long long mod = 1e9 + 7;
long long sub = ((a % mod) - (b % mod) + mod) % mod;  // never negative ✅
```

### 🎤 Interview Q&A

**❓ Why can't we divide directly under a modulus?**

The rules for +, − and × hold because they respect remainders. Division does not: 8 / 2 = 4, but modulo 6 the remainders are 2 and 2, and 2 / 2 = 1, which is not 4 modulo 6. Division by b must be replaced by multiplication with the inverse of b, a number x with b·x ≡ 1. It exists only if gcd(b, m) = 1. With a prime modulus every non-zero b has an inverse, which is one reason why 10^9 + 7 is used.

## 🔢 4. Why 10^9 + 7?

The most common modulus in competitive programming is 1000000007 (10^9 + 7).

Why this specific number?

- It is prime → modular inverse exists for all non-zero values
- It fits in a 32-bit integer (just barely)
- The product of two numbers mod 10^9+7 fits in a 64-bit long long without overflow: (10^9)^2 = 10^18 < 9.2 × 10^18 = LLONG\_MAX ✅
- It is large enough that most answers are naturally < 10^9+7

```cpp
const long long MOD = 1e9 + 7;

long long add(long long a, long long b) {
    return (a + b) % MOD;
}

long long mul(long long a, long long b) {
    return (a % MOD) * (b % MOD) % MOD;
}

long long sub(long long a, long long b) {
    return ((a - b) % MOD + MOD) % MOD;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/01_Safe_Modular_Operations.cpp`

## 🔷 PART 2 — Fast Exponentiation (Binary Exponentiation)

## 🧠 5. The Problem with Naive Exponentiation

Computing a^n naively requires n multiplications → O(n).

For n = 10^18, that's completely infeasible.

Binary Exponentiation computes a^n in O(log n) multiplications.

## 🔢 6. The Core Idea

Every integer n can be expressed in binary. Use the property:

```text
If n is even:  a^n = (a^(n/2))^2
If n is odd:   a^n = a × a^(n-1)  =  a × (a^(n/2))^2
```

This halves the exponent each step → O(log n) total steps.

**Example:** 3^13

```text
13 in binary = 1101
3^13 = 3^8 × 3^4 × 3^1
     = 6561 × 81 × 3
     = 1594323  ✅

Steps: 3→9→81→6561 (squaring) and multiply when bit is set
```

## 📦 7. Implementation

```cpp
// Fast power: computes (base^exp) % mod
long long fastPow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1)           // if current bit is set
            result = result * base % mod;
        base = base * base % mod;  // square the base
        exp >>= 1;             // move to next bit
    }
    return result;
}
```

**Trace:** fastPow(3, 13, 1e9+7)

```text
exp=13 (1101), base=3, result=1
exp = 13 = 1101 in binary (read from the lowest bit)
iter1: bit set   → result=3,    base=9,    exp=6
iter2: bit unset → result=3,    base=81,   exp=3
iter3: bit set   → result=243,  base=6561, exp=1
iter4: bit set   → result=1594323, base=..., exp=0
Done ✅
```

**Recursive version (cleaner to read):**

```cpp
long long fastPowRec(long long base, long long exp, long long mod) {
    if (exp == 0) return 1;
    long long half = fastPowRec(base, exp / 2, mod);
    long long result = half * half % mod;
    if (exp % 2 == 1)
        result = result * base % mod;
    return result;
}
```

**Time:** O(log n) | Space: O(1) iterative, O(log n) recursive stack

> 📁 Runnable file: `DSA Patterns/Maths/Theory/02_Fast_Power.cpp`

### 🎤 Interview Q&A

**❓ Explain fast exponentiation and its complexity.**

Write the exponent in binary. The base is squared again and again, giving base^1, base^2, base^4 and so on, and the powers whose bit is set are multiplied into the result. For exponent 13 = 1101 we multiply base^8, base^4 and base^1. The loop runs once per bit, so it needs O(log exp) multiplications, about 60 for 10^18. Each product must fit: with a modulus near 10^9 long long is enough, with a modulus near 10^18 I use __int128.

## 🔷 PART 3 — Modular Inverse

## 🧠 8. What Is a Modular Inverse?

The modular inverse of a with respect to m is a number x such that:

```text
a × x ≡ 1 (mod m)
```

It is the modular equivalent of 1/a — it allows you to "divide" in modular arithmetic.

> 💡 Just like 3 × (1/3) = 1 in regular math, in mod 7: 3 × 5 = 15 = 2×7 + 1 ≡ 1 (mod 7). So 5 is the modular inverse of 3 under mod 7.

When does the inverse exist? Only when gcd(a, m) == 1 — i.e., a and m are coprime. Since 10^9+7 is prime, every number from 1 to 10^9+6 has an inverse.

## 📦 9. Method 1 — Fermat's Little Theorem (When m is Prime)

If m is prime and gcd(a, m) == 1:

```text
a^(m-1) ≡ 1 (mod m)         ← Fermat's Little Theorem
→ a × a^(m-2) ≡ 1 (mod m)
→ inverse(a) = a^(m-2) mod m
```

```cpp
long long modInverse(long long a, long long mod) {
    return fastPow(a, mod - 2, mod);  // only valid when mod is prime
}
```

**Time:** O(log m)

> 📁 Runnable file: `DSA Patterns/Maths/Theory/03_Inverse_Fermat.cpp`

## 📦 10. Method 2 — Extended Euclidean Algorithm (General)

Works even when m is not prime, as long as gcd(a, m) == 1. The Extended Euclidean Algorithm finds x, y such that:

```text
a*x + m*y = gcd(a, m) = 1
→ a*x ≡ 1 (mod m)
→ x is the modular inverse of a
```

```cpp
long long extGCD(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;  // gcd
    }
    long long x1, y1;
    long long g = extGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

long long modInverseExtGCD(long long a, long long mod) {
    long long x, y;
    long long g = extGCD(a, mod, x, y);
    if (g != 1) return -1;  // inverse doesn't exist
    return (x % mod + mod) % mod;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/04_Inverse_Extended_GCD.cpp`

### 🎤 Interview Q&A

**❓ Fermat or extended Euclid: which one for the inverse?**

Fermat's little theorem gives a^(p−2) mod p, and it is one line of code, but it requires p to be prime and a not to be a multiple of p. Extended Euclid solves a·x + m·y = 1 and works for any modulus as long as gcd(a, m) = 1; the result may be negative and has to be normalised. Both take O(log m). For all inverses from 1 to N I use the linear recurrence inv[i] = (m − m/i)·inv[m mod i] mod m, for a prime m.

## 📦 11. Method 3 — Precompute All Inverses 1 to N in O(n)

Essential for precomputing factorial inverses for combinatorics.

```cpp
vector<long long> computeInverses(int n, long long mod) {
    vector<long long> inv(n + 1);
    inv[1] = 1;
    for (int i = 2; i <= n; i++) {
        // inv[i] = -(mod/i) * inv[mod%i] % mod
        inv[i] = (mod - (mod / i) * inv[mod % i] % mod) % mod;
    }
    return inv;
}
```

**Why this formula works:**

```text
Let m = mod, write m = q*i + r where q = m/i, r = m%i
Then: q*i + r ≡ 0 (mod m)
Multiply both sides by inv[i]*inv[r]:
q*inv[r] + inv[i] ≡ 0 (mod m)
inv[i] ≡ -q*inv[r] ≡ -(m/i)*inv[m%i] (mod m)
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/05_All_Inverses.cpp`

## 🔷 PART 4 — GCD, LCM & Euclidean Algorithm

## 🧠 12. The Euclidean Algorithm

GCD (Greatest Common Divisor) — largest number dividing both a and b.

**The key insight:** gcd(a, b) = gcd(b, a % b)

```text
gcd(48, 18):
48 % 18 = 12  →  gcd(18, 12)
18 % 12 = 6   →  gcd(12, 6)
12 % 6  = 0   →  gcd(6, 0) = 6  ✅
```

```cpp
long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

// C++17 built-in:
#include <numeric>
long long g = __gcd(a, b);   // or std::gcd(a, b) in C++17
```

**Time:** O(log(min(a, b))) — each step reduces the larger number by at least half.

**LCM:**

```cpp
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;  // divide first to avoid overflow
}
```

> ⚠️ Always write a / gcd(a, b) \* b and NOT a \* b / gcd(a, b) — the multiplication can overflow before the division.

> 📁 Runnable file: `DSA Patterns/Maths/Theory/06_GCD_LCM.cpp`

## 🔢 13. Key Properties of GCD

```text
gcd(a, 0) = a
gcd(0, 0) = 0  (by convention)
gcd(a, b) = gcd(b, a)                  commutative
gcd(a, b) = gcd(a, b - a)              subtraction form (Euclidean)
gcd(a, b, c) = gcd(gcd(a,b), c)        associative → chain for arrays
gcd(a*k, b*k) = k * gcd(a, b)
lcm(a, b) = a * b / gcd(a, b)
lcm(a, b) * gcd(a, b) = a * b
```

## 🔷 PART 5 — Prime Numbers & Sieve of Eratosthenes

## 🧠 14. Primality Test — Trial Division

A number p is prime if it has no divisors other than 1 and itself.

**Key insight:** If p has a factor > √p, it must also have a factor < √p. So check only up to √p.

```cpp
bool isPrime(long long n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}
```

**Time:** O(√n)

> 📁 Runnable file: `DSA Patterns/Maths/Theory/07_Trial_Division.cpp`

## 🔥 15. Sieve of Eratosthenes — O(n log log n)

Find all primes up to n efficiently.

**Core idea:** Mark all multiples of each prime as composite. Start from 2 — the first unmarked number is always prime.

```cpp
vector<bool> sieve(int n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; (long long)i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                // Start from i*i — all smaller multiples already marked
                isPrime[j] = false;
            }
        }
    }
    return isPrime;
}
```

Why start inner loop at i\*i? All multiples of i smaller than i\*i (like 2i, 3i, ..., (i-1)i) were already marked by smaller primes (2, 3, ..., i-1). Starting at ii avoids redundant work.

**Time:** O(n log log n) — nearly linear in practice. Space: O(n)

> 📁 Runnable file: `DSA Patterns/Maths/Theory/08_Sieve.cpp`

### 🎤 Interview Q&A

**❓ Why does the sieve start crossing out at i², and what is its complexity?**

Any composite number below i² has a prime factor smaller than i, so it was already crossed out by that prime. The outer loop can also stop at √N. The work is N/2 + N/3 + N/5 + …, a sum over primes, which is N log log N, so it is almost linear. The linear sieve crosses out each composite exactly once by its smallest prime factor. It is O(N) and gives an SPF table, which factorises any number up to N in O(log N).

## 💎 16. Segmented Sieve — For Large Ranges

When n is up to 10^12, you can't store a bool array of size n. Use the segmented sieve to find primes in range [L, R] where R - L ≤ 10^6.

```cpp
vector<long long> segmentedSieve(long long L, long long R) {
    int limit = (int)sqrt(R) + 1;
    vector<bool> basePrime(limit + 1, true);
    basePrime[0] = basePrime[1] = false;

    vector<int> primes;
    for (int i = 2; i <= limit; i++) {
        if (basePrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= limit; j += i)
                basePrime[j] = false;
        }
    }

    // Sieve the segment [L, R]
    int segSize = (int)(R - L + 1);
    vector<bool> isComposite(segSize, false);

    for (int p : primes) {
        long long start = max((long long)p * p, ((L + p - 1) / p) * p);
        for (long long j = start; j <= R; j += p)
            isComposite[j - L] = true;
    }

    vector<long long> result;
    for (long long i = L; i <= R; i++) {
        if (!isComposite[i - L] && i >= 2)
            result.push_back(i);
    }
    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/09_Segmented_Sieve.cpp`

## 🔢 17. Prime Factorisation

Trial division — O(√n):

```cpp
map<int, int> primeFactors(int n) {
    map<int, int> factors;
    for (int i = 2; (long long)i * i <= n; i++) {
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    if (n > 1) factors[n]++;  // remaining prime factor > √n
    return factors;
}
```

Using smallest prime factor (SPF) sieve — O(log n) per query after O(n) preprocessing:

```cpp
vector<int> buildSPF(int n) {
    vector<int> spf(n + 1);
    iota(spf.begin(), spf.end(), 0);  // spf[i] = i initially

    for (int i = 2; (long long)i * i <= n; i++) {
        if (spf[i] == i) {  // i is prime
            for (int j = i * i; j <= n; j += i) {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }
    return spf;
}

map<int,int> factorize(int n, vector<int>& spf) {
    map<int,int> factors;
    while (n > 1) {
        factors[spf[n]]++;
        n /= spf[n];
    }
    return factors;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/10_Prime_Factorisation.cpp`

## 🔢 18. Number of Divisors and Sum of Divisors

If n = p1^a1 × p2^a2 × ... × pk^ak then:

```text
Number of divisors:  d(n) = (a1+1)(a2+1)...(ak+1)
Sum of divisors:  σ(n) = [(p1^(a1+1)-1)/(p1-1)] × ... × [(pk^(ak+1)-1)/(pk-1)]
```

```cpp
// Count divisors of n — O(√n)
int countDivisors(int n) {
    int count = 0;
    for (int i = 1; (long long)i * i <= n; i++) {
        if (n % i == 0) {
            count += (i == n / i) ? 1 : 2;
        }
    }
    return count;
}

// Sum of divisors of n — O(√n)
long long sumDivisors(int n) {
    long long total = 0;
    for (int i = 1; (long long)i * i <= n; i++) {
        if (n % i == 0) {
            total += i;
            if (i != n / i) total += n / i;
        }
    }
    return total;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/11_Divisor_Count_and_Sum.cpp`

## 🔷 PART 6 — Euler's Totient Function

## 🧠 19. What Is Euler's Totient?

φ(n) (phi of n) = count of integers in [1, n] that are coprime to n (i.e., gcd with n = 1).

```text
φ(1)  = 1
φ(2)  = 1   {1}
φ(6)  = 2   {1, 5}
φ(7)  = 6   {1,2,3,4,5,6}  ← 7 is prime, all below it are coprime
φ(12) = 4   {1, 5, 7, 11}
```

**Formula:** If n = p1^a1 × p2^a2 × ... × pk^ak:

```text
φ(n) = n × (1 - 1/p1) × (1 - 1/p2) × ... × (1 - 1/pk)
```

```cpp
int eulerTotient(int n) {
    int result = n;
    for (int i = 2; (long long)i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            result -= result / i;  // result *= (1 - 1/i)
        }
    }
    if (n > 1) result -= result / n;  // remaining prime factor
    return result;
}
```

Sieve for all φ(i) from 1 to n — O(n log log n):

```cpp
vector<int> eulerSieve(int n) {
    vector<int> phi(n + 1);
    iota(phi.begin(), phi.end(), 0);  // phi[i] = i

    for (int i = 2; i <= n; i++) {
        if (phi[i] == i) {  // i is prime
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    return phi;
}
```

**Key properties:**

```text
φ(p)   = p - 1                          for prime p
φ(p^k) = p^k - p^(k-1) = p^(k-1)(p-1)
φ(mn)  = φ(m)φ(n)                       if gcd(m,n) = 1
Σ φ(d) = n  (sum over all divisors d of n)
a^φ(n) ≡ 1 (mod n)  if gcd(a, n) = 1   ← Euler's theorem (generalizes Fermat)
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/12_Euler_Totient.cpp`

## 🔷 PART 7 — Combinatorics

## 🧠 20. Factorials and Binomial Coefficients

Binomial coefficient C(n, r) = number of ways to choose r items from n:

```text
C(n, r) = n! / (r! × (n-r)!)
```

For large n, compute with modular arithmetic:

```cpp
const long long MOD = 1e9 + 7;
const int MAXN = 1e6 + 5;

long long fact[MAXN], inv_fact[MAXN];

void precompute(int n) {
    fact[0] = 1;
    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % MOD;

    // Compute inverse of n! using Fermat's little theorem
    inv_fact[n] = fastPow(fact[n], MOD - 2, MOD);

    // Work backwards: inv_fact[i] = inv_fact[i+1] * (i+1)
    for (int i = n - 1; i >= 0; i--)
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
}

long long C(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}
```

**Time:** O(n) precomputation, O(1) per query.

> 📁 Runnable file: `DSA Patterns/Maths/Theory/13_Factorials_nCr.cpp`

### 🎤 Interview Q&A

**❓ How do you answer many nCr mod p queries quickly?**

Precompute factorials up to the largest n in O(N). Compute one inverse, that of the largest factorial, with fast power, and go down: invFact[i−1] = invFact[i]·i. That avoids N separate powers. Each query is then fact[n]·invFact[r]·invFact[n−r] in O(1). This works for n < p. If n can be larger than p, the factorial contains p and becomes 0, so I use Lucas' theorem for small primes.

## 🔢 21. Pascal's Triangle — O(n^2) Alternative

When n is small (≤ 2000), precompute Pascal's triangle directly without modular inverse:

```cpp
vector<vector<long long>> pascal(int n, long long mod) {
    vector<vector<long long>> C(n + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++)
            C[i][j] = (C[i-1][j-1] + C[i-1][j]) % mod;
    }
    return C;
}
```

**This uses the recurrence:** C(n, r) = C(n-1, r-1) + C(n-1, r) — choosing the last element or not.

> 📁 Runnable file: `DSA Patterns/Maths/Theory/14_Pascal_Triangle.cpp`

## 🔢 22. Lucas' Theorem — C(n, r) mod p for Large n

When n can be up to 10^18 but p is a small prime:

```text
C(n, r) mod p = C(n/p, r/p) × C(n%p, r%p) mod p
```

Recursively break n and r into base-p digits.

```cpp
long long lucasC(long long n, long long r, long long p) {
    if (r == 0) return 1;
    return (lucasC(n / p, r / p, p) * C(n % p, r % p, p)) % p;
    // C(n, r, p) is the small binomial mod p, computed with Pascal's triangle
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/15_Lucas_Theorem.cpp`

## 🔢 23. Stars and Bars

Number of ways to distribute n identical items into k distinct bins:

```text
With no restriction:   C(n + k - 1, k - 1)
Each bin gets ≥ 1:     C(n - 1, k - 1)
```

> 💡 Think of placing k-1 dividers among n stars arranged in a row — the dividers create k groups.

## 🔢 24. Permutations

```text
P(n, r) = n! / (n-r)!       ordered selection of r from n
         = n × (n-1) × ... × (n-r+1)
```

```cpp
long long P(int n, int r) {
    if (r > n) return 0;
    return fact[n] % MOD * inv_fact[n - r] % MOD;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/16_Permutations_nPr.cpp`

## 🔢 25. Catalan Numbers

Catalan numbers count many things in combinatorics:

```text
C_0 = 1
C_n = C(2n, n) / (n + 1)
    = C(2n, n) - C(2n, n-1)
C_0=1, C_1=1, C_2=2, C_3=5, C_4=14, C_5=42, C_6=132 ...
```

**What Catalan numbers count:**

| n | Count |
|---|---|
| Number of valid bracket sequences of length 2n | C\_n |
| Number of BSTs with n nodes | C\_n |
| Number of triangulations of (n+2)-gon | C\_n |
| Number of monotonic lattice paths that don't cross diagonal | C\_n |
| Number of full binary trees with n+1 leaves | C\_n |
| Number of ways to parenthesise n+1 factors | C\_n |

```cpp
long long catalan(int n) {
    return C(2 * n, n) % MOD * fastPow(n + 1, MOD - 2, MOD) % MOD;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/17_Catalan_Numbers.cpp`

## 🔷 PART 8 — Inclusion-Exclusion Principle

## 🧠 26. The Formula

**For two sets:**

```text
|A ∪ B| = |A| + |B| - |A ∩ B|
```

**For three sets:**

```text
|A ∪ B ∪ C| = |A| + |B| + |C|
            - |A∩B| - |B∩C| - |A∩C|
            + |A∩B∩C|
```

For n sets (alternate adding and subtracting intersections by size):

```text
|A1 ∪ ... ∪ An| = Σ|Ai| - Σ|Ai∩Aj| + Σ|Ai∩Aj∩Ak| - ...
```

**Classic usage:** Count integers in [1, n] divisible by at least one of a set of primes.

```cpp
// Count numbers in [1, n] divisible by at least one prime in primes[]
long long inclusionExclusion(int n, vector<int>& primes) {
    int m = primes.size();
    long long count = 0;

    // Iterate over all non-empty subsets of primes
    for (int mask = 1; mask < (1 << m); mask++) {
        long long product = 1;
        int bits = __builtin_popcount(mask);

        for (int i = 0; i < m; i++) {
            if (mask & (1 << i))
                product *= primes[i];
        }

        // Add if odd number of primes, subtract if even
        if (bits % 2 == 1) count += n / product;
        else               count -= n / product;
    }
    return count;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/18_Inclusion_Exclusion.cpp`

### 🎤 Interview Q&A

**❓ Explain inclusion-exclusion with an example.**

Count the numbers up to 30 divisible by 2, 3 or 5. Adding 15 + 10 + 6 counts numbers such as 6 twice, so subtract the pairs: 5 for 6, 3 for 10 and 2 for 15. Now 30, divisible by all three, was added three times and removed three times, so add it back once. The result is 31 − 10 + 1 = 22. In code I iterate over the 2^k − 1 non-empty subsets of the k primes and use + for odd sizes and − for even sizes.

## 🔷 PART 9 — Matrix Exponentiation

## 🧠 27. What Problem Does It Solve?

Some recurrences (like Fibonacci) have the form:

```text
state[n] = A × state[n-1]
```

where A is a matrix and state is a vector. Computing state[n] naively is O(n). Using matrix exponentiation, you compute A^n in O(k^3 log n) where k is the matrix dimension.

> 💡 The key insight: if a linear recurrence can be written as matrix multiplication, then fast exponentiation on the matrix gives you the nth term in O(log n).

## 📦 28. Matrix Multiplication

```cpp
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
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/19_Matrix_Power.cpp`

## 🔢 29. Fibonacci via Matrix Exponentiation

**Fibonacci recurrence:** F(n) = F(n-1) + F(n-2)

**Matrix form:**

```text
[F(n+1)]   [1 1]^n   [F(1)]
[F(n)  ] = [1 0]   × [F(0)]
```

```cpp
long long fibonacci(long long n) {
    if (n <= 1) return n;

    Matrix A = {{1, 1}, {1, 0}};
    Matrix result = matPow(A, n);
    return result[0][1];  // F(n)
}
```

**Time:** O(2^3 × log n) = O(log n). For n = 10^18, that's about 60 matrix multiplications.

> 📁 Runnable file: `DSA Patterns/Maths/Theory/20_Fibonacci_Matrix.cpp`

## 🔢 30. Generalising — Any Linear Recurrence

**For a recurrence:** f(n) = c1\*f(n-1) + c2\*f(n-2) + ... + ck\*f(n-k)

**The companion matrix is:**

```text
    [c1  c2  c3  ... ck]
    [1   0   0   ... 0 ]
A = [0   1   0   ... 0 ]
    [0   0   1   ... 0 ]
    [0   0   0   ... 0 ]
```

Anything expressible as a linear recurrence with constant coefficients can be solved in O(k^3 log n).

## 🔷 PART 10 — Bit Manipulation as Maths

## 🧠 31. Essential Bit Tricks

```cpp
// Check if n is power of 2
bool isPow2(int n) { return n > 0 && (n & (n - 1)) == 0; }

// Count set bits (popcount)
int countBits(int n) { return __builtin_popcount(n); }        // for int
int countBits(long long n) { return __builtin_popcountll(n); }
// for long long

// Lowest set bit (same as Fenwick's lowbit)
int lsb(int n) { return n & (-n); }

// Turn off lowest set bit
int turnOffLSB(int n) { return n & (n - 1); }

// Check if kth bit is set (0-based)
bool isSet(int n, int k) { return (n >> k) & 1; }

// Set kth bit
int setBit(int n, int k) { return n | (1 << k); }

// Clear kth bit
int clearBit(int n, int k) { return n & ~(1 << k); }

// Toggle kth bit
int toggleBit(int n, int k) { return n ^ (1 << k); }

// XOR trick: a ^ a = 0, a ^ 0 = a
// Find single non-duplicate in array where all others appear twice
int findSingle(vector<int>& arr) {
    int xorSum = 0;
    for (int x : arr) xorSum ^= x;
    return xorSum;
}
```

## 🔢 32. Subset Enumeration via Bitmask

Enumerate all subsets of a set of n elements:

```cpp
// All subsets of {0, 1, ..., n-1}
for (int mask = 0; mask < (1 << n); mask++) {
    // mask represents a subset
    for (int i = 0; i < n; i++) {
        if (mask & (1 << i)) {
            // element i is in this subset
        }
    }
}

// All subsets of a given subset 'mask' (crucial for bitmask DP)
for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
    // process sub
}
// Note: this loop misses sub=0 (empty set), handle separately if needed
```

Why (sub - 1) & mask works: Subtracting 1 flips the lowest set bit and all bits below it. ANDing with mask keeps only bits that were in mask — this gives the next smaller subset of mask.

## 🔢 33. Bit Manipulation Number Theory

```text
n & 1        → last bit (0 for even, 1 for odd)
n >> 1       → n / 2
n << 1       → n * 2
n ^ (n-1)    → sets all bits below LSB of n (fills trailing zeros with 1s)
~n + 1       → -n (two's complement)
```

**XOR properties used constantly:**

```text
a ^ 0 = a
a ^ a = 0
a ^ b ^ a = b               (remove a from XOR chain)
XOR is commutative and associative
```

## 🔷 PART 11 — Important Number Theory Results

## 🔢 34. Key Theorems at a Glance

Fermat's Little Theorem:

```text
If p is prime and gcd(a, p) = 1:
a^(p-1) ≡ 1 (mod p)
→ a^p ≡ a (mod p)
```

Euler's Theorem (generalisation):

```text
If gcd(a, n) = 1:
a^φ(n) ≡ 1 (mod n)
```

Wilson's Theorem:

```text
p is prime  ↔  (p-1)! ≡ -1 (mod p)
```

**Chinese Remainder Theorem (CRT):** Given system of congruences:

```text
x ≡ a1 (mod m1)
x ≡ a2 (mod m2)
...
x ≡ ak (mod mk)
```

If all mi are pairwise coprime, there exists a unique solution modulo M = m1 × m2 × ... × mk.

```cpp
// CRT for two congruences: x ≡ a1 (mod m1), x ≡ a2 (mod m2)
// gcd(m1, m2) must be 1
long long crt(long long a1, long long m1, long long a2, long long m2) {
    long long M = m1 * m2;
    long long inv_m1 = modInverse(m1, m2);
    long long inv_m2 = modInverse(m2, m1);
    long long x = (a1 * m2 % M * inv_m2 % M + a2 * m1 % M * inv_m1 % M) % M;
    return x;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/21_Chinese_Remainder.cpp`

## 🔢 35. Legendre's Formula — Largest Power of p in n!

The largest power of prime p that divides n!:

```text
vp(n!) = ⌊n/p⌋ + ⌊n/p²⌋ + ⌊n/p³⌋ + ...
```

```cpp
long long legendreFormula(long long n, long long p) {
    long long count = 0;
    long long pk = p;
    while (pk <= n) {
        count += n / pk;
        pk *= p;
    }
    return count;
}

// Classic use: count trailing zeros in n! = min(v2(n!), v5(n!)) = v5(n!)
long long trailingZeros(long long n) {
    return legendreFormula(n, 5);
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/22_Legendre_Formula.cpp`

## 🔢 36. Integer Square Root — Floor(√n) Without Floating Point

```cpp
long long isqrt(long long n) {
    long long r = (long long)sqrt((double)n);
    // Correct for floating point errors
    while (r * r > n) r--;
    while ((r + 1) * (r + 1) <= n) r++;
    return r;
}
```

> 📁 Runnable file: `DSA Patterns/Maths/Theory/23_Integer_Square_Root.cpp`

## 🔷 PART 12 — Classic Problem Patterns

## 🔢 37. Pattern Recognition Table

| Problem Pattern | Mathematical Tool |
|---|---|
| Compute a^n mod p | Fast exponentiation |
| Count primes up to n | Sieve of Eratosthenes |
| Count primes in [L, R] where R ≤ 10^12 | Segmented sieve |
| C(n, r) mod prime | Precompute factorial + inverse |
| C(n, r) mod prime^k | Granville's generalisation / Lucas |
| Count bracket sequences / BST shapes | Catalan numbers |
| Nth Fibonacci in O(log n) | Matrix exponentiation |
| Divisible by at least one of k numbers | Inclusion-exclusion |
| Numbers coprime to n in [1, n] | Euler's totient |
| Trailing zeros in n! | Legendre's formula for p=5 |
| Find duplicate XOR trick | XOR properties |
| Split into subsets with equal sum | Bitmask DP |
| Single unique element in pairs | XOR fold |
| Modular division | Modular inverse via Fermat |
| Linear recurrence nth term | Matrix exponentiation |
| GCD of array | Reduce with \_\_gcd |
| LCM of array | Reduce with lcm, watch overflow |

## ⚠️ 38. Critical Pitfalls — The Full List

🔴 Overflow before mod: Always take mod at each multiplication step. a \* b % mod is fine only if a, b < 10^9. If a, b can be up to mod-1 ≈ 10^9, their product can reach 10^18 — which fits in long long but is right at the edge. Use (\_\_int128)a \* b % mod for absolute safety.

🔴 Subtraction going negative: Always write ((a - b) % mod + mod) % mod.

🔴 Division is not distributive over mod: Never write (a / b) % mod. Always compute a \* modInverse(b, mod) % mod.

🔴 gcd(0, 0): By convention gcd(0, 0) = 0. Some implementations crash or loop. Handle explicitly.

🔴 LCM overflow: Write a / gcd(a, b) \* b, NOT a \* b / gcd(a, b). The latter overflows when a and b are large.

🔴 Fermat's inverse requires prime modulus: Using fastPow(a, mod-2, mod) only works when mod is prime. For composite modulus, use Extended GCD.

🔴 Sieve inner loop starts at i\*i: If you start at 2\*i, the sieve is still correct but O(n log n) instead of O(n log log n). For n = 10^7, this is a noticeable difference.

🔴 C(n, r) = 0 when r < 0 or r > n: Always guard with boundary checks before computing.

🔴 \_\_builtin\_popcount vs \_\_builtin\_popcountll: Use \_\_builtin\_popcountll for long long. Using the 32-bit version on a 64-bit number silently truncates.

🔴 Bitmask with 1 << k for k ≥ 31: Write 1LL << k to avoid undefined behaviour from shifting a 32-bit 1 by 31+ positions.

## 🏁 39. Summary — The Core Mental Model

Mathematics in DSA is about recognising structure. Every mathematical tool here is a pattern detector:

- Modular arithmetic → "the answer is huge, keep it small while preserving relationships"
- Fast exponentiation → "repeated multiplication, exploit binary representation"
- GCD/Euclidean → "common structure between two numbers, find it fast"
- Sieve → "don't check each number individually, propagate information across all at once"
- Modular inverse → "division in a modular world"
- Combinatorics → "count arrangements without enumerating them"
- Inclusion-Exclusion → "overcounting then correcting is easier than direct counting"
- Matrix Exponentiation → "linear recurrence → matrix → fast power"
- Bit manipulation → "groups of numbers share binary patterns — exploit them"
- Euler's Totient → "how many numbers are truly independent relative to n"

**The power hierarchy:**

- Arithmetic identities (mod rules) → foundation of everything
- GCD + fast pow → building blocks for number theory
- Sieve + factorisation → prime-based decomposition
- Modular inverse + combinatorics → counting under modular constraints
- Inclusion-exclusion → correction-based counting
- Matrix exponentiation → recurrences at logarithmic speed
- CRT + Euler + advanced sieving → competition-level number theory

Everything in mathematical DSA — the mod rules, the Fermat inverse, the O(n) sieve, Floyd's build heap analogy with O(n) construction — is a consequence of one single principle: numbers have structure, and exploiting that structure replaces brute force with elegance.

## ⚡ Cheat Sheet

| Tool | Formula | Time |
|---|---|---|
| Subtract mod m | (a − b + m) % m | O(1) |
| Power | square and multiply | O(log e) |
| Inverse, prime m | a^(m−2) | O(log m) |
| GCD, LCM | gcd(b, a%b), a / g · b | O(log min) |
| Sieve | cross out from i² | O(N log log N) |
| Number of divisors | Π (a_i + 1) | O(√N) |
| Totient | n · Π (1 − 1/p) | O(√N) |
| nCr mod p | fact · invFact · invFact | O(1) after O(N) |
| Linear recurrence | matrix power | O(k³ log n) |

> 🔑 Reduce after every multiplication, add m before a final %, and divide before you multiply in the LCM.
