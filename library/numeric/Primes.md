
# Primes

A lightweight number-theory utility class for competitive programming, implementing the Linear Sieve (Euler's Sieve).

The class preprocesses prime numbers, smallest prime factors, Euler's totient values, and Möbius values up to a fixed limit.

## Requirements

```cpp
#include <bits/stdc++.h>
using namespace std;
```

Include `primes.hpp` when using the class.

## Construction

```cpp
Primes sieve(1'000'000);
```

Constructs a sieve for all integers in the range `[0, N]`.

- Preprocessing time: O(N)
- Auxiliary space: O(N)

The preprocessing limit is fixed after construction.

## Interface

| Method | Purpose |
|---|---|
| `limit()` | Returns the preprocessing limit |
| `primes()` | Returns a const reference to the sorted prime list |
| `count()` | Returns the number of primes up to N |
| `isPrime(x)` | Checks whether x is prime |
| `smallestPrimeFactor(x)` | Returns the smallest prime factor of x |
| `eulerPhi(x)` | Returns Euler's totient function φ(x) |
| `mobius(x)` | Returns the Möbius function μ(x) |
| `factorize(x)` | Returns prime factors with their exponents |
| `distinctPrimeFactors(x)` | Returns distinct prime factors |
| `divisors(x)` | Returns all positive divisors in ascending order |

## Complexity

Complexity comments use time first, auxiliary space second.

| Operation | Time | Auxiliary Space |
|---|---:|---:|
| Construction | O(N) | O(N) |
| `limit()` | O(1) | O(1) |
| `primes()` | O(1) | O(1) |
| `count()` | O(1) | O(1) |
| `isPrime(x)` | O(1) | O(1) |
| `smallestPrimeFactor(x)` | O(1) | O(1) |
| `eulerPhi(x)` | O(1) | O(1) |
| `mobius(x)` | O(1) | O(1) |
| `factorize(x)` | O(log x) | O(log x) |
| `distinctPrimeFactors(x)` | O(log x) | O(log x) |
| `divisors(x)` | O(d(x) log d(x)) | O(d(x)) |

Here:
- N is the preprocessing limit.
- d(x) is the number of positive divisors of x.

The space complexity of the sieve itself is O(N), irrespective of individual query complexities.

## Usage

### 1. Generating primes

```cpp
Primes sieve(100);

for (int p : sieve.primes()) {
    cout << p << " ";
}
```

Output:

```text
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
53 59 61 67 71 73 79 83 89 97
```

Get the total number of primes:

```cpp
cout << sieve.count();
```

### 2. Primality testing

```cpp
cout << sieve.isPrime(17); // 1
cout << sieve.isPrime(18); // 0
```

Uses the smallest prime factor array.

A number x is prime precisely when `spf[x] == x`, provided x >= 2.

### 3. Smallest prime factor

```cpp
cout << sieve.smallestPrimeFactor(60); // 2
cout << sieve.smallestPrimeFactor(49); // 7
```

For x = 1, the method returns 1 by convention.

This is particularly useful for repeated prime factorization queries.

### 4. Prime factorization

```cpp
auto factors = sieve.factorize(360);

for (auto [p, cnt] : factors) {
    cout << p << "^" << cnt << " ";
}
```

Output:

```text
2^3 3^2 5^1
```

Returns a vector of `{prime, exponent}` pairs in ascending order of prime.

For x = 1, returns an empty vector.

### 5. Distinct prime factors

```cpp
auto factors = sieve.distinctPrimeFactors(360);

for (int p : factors) {
    cout << p << " ";
}
```

Output:

```text
2 3 5
```

Each prime factor appears exactly once.

### 6. Generating divisors

```cpp
auto divs = sieve.divisors(36);

for (int d : divs) {
    cout << d << " ";
}
```

Output:

```text
1 2 3 4 6 9 12 18 36
```

Divisors are returned in ascending order.

### 7. Euler's totient function

Euler's totient function φ(x) counts the positive integers from 1 to x that are coprime to x.

For a prime factorization:

\[
x = p_1^{a_1}p_2^{a_2}\cdots p_k^{a_k}
\]

\[
\phi(x) = x\prod_{i=1}^{k}
\left(1-\frac{1}{p_i}\right)
\]

Usage:

```cpp
cout << sieve.eulerPhi(1);  // 1
cout << sieve.eulerPhi(9);  // 6
cout << sieve.eulerPhi(12); // 4
```

Useful in:
- Number theory problems.
- Counting coprime integers.
- Modular arithmetic.
- Euler's theorem.

### 8. Möbius function

The Möbius function μ(x) is defined as:

\[
\mu(x) =
\begin{cases}
1 & x = 1\\
0 & \text{if a prime square divides }x\\
(-1)^k & \text{if }x\text{ has }k\text{ distinct prime factors}
\end{cases}
\]

Usage:

```cpp
cout << sieve.mobius(1);  //  1
cout << sieve.mobius(6);  //  1
cout << sieve.mobius(30); // -1
cout << sieve.mobius(12); //  0
```

Useful in:
- Inclusion-exclusion.
- Möbius inversion.
- Counting coprime pairs.
- Number-theoretic summations.

## Understanding the Linear Sieve

The Linear Sieve ensures that every composite number is generated exactly once.

For every integer i:

1. If `spf[i] == 0`, i is prime.
2. Add i to the prime list and set `spf[i] = i`.
3. Generate composites using previously discovered primes.
4. Stop when:
   - The prime exceeds `spf[i]`, or
   - The product exceeds N.

The condition:

```cpp
if (p > spf[i] || 1LL * i * p > N) break;
```

ensures that each composite is generated through its smallest prime factor exactly once.

The same iteration also calculates φ and μ.

### Important recurrence relations

For a prime p and an integer i:

If p divides i:

\[
\phi(ip)=p\phi(i)
\]

\[
\mu(ip)=0
\]

Otherwise:

\[
\phi(ip)=(p-1)\phi(i)
\]

\[
\mu(ip)=-\mu(i)
\]

These are the recurrences used by the implementation.

## Assumptions and Pitfalls

1. **Fixed preprocessing limit:** All query arguments must be within `[1, N]`, except `isPrime`, which accepts `[0, N]`.

2. **Positive arguments:** Factorization, divisors, totient, Möbius, and SPF queries require x >= 1.

3. **Memory:** The class maintains three integer arrays and one prime vector. Large preprocessing limits can consume considerable memory.

4. **Prime factorization:** `factorize()` returns factors in ascending order, with their corresponding exponents.

5. **Divisors:** `divisors()` returns only positive divisors and sorts them before returning.

6. **No dynamic expansion:** Construct another `Primes` object if a larger preprocessing limit is needed.

7. **SPF convention:** `spf[1] = 1`, while 0 has no meaningful smallest prime factor.

## Example: Counting Coprime Pairs

Euler's totient function can be used to count integers coprime to each number.

```cpp
Primes sieve(1000);

for (int i = 1; i <= 10; i++) {
    cout << i << " : " << sieve.eulerPhi(i) << '\n';
}
```

Output:

```text
1 : 1
2 : 1
3 : 2
4 : 2
5 : 4
6 : 2
7 : 6
8 : 4
9 : 6
10 : 4
```

## Example: Sum of Distinct Prime Factors

```cpp
int x = 360;
int sum = 0;

for (int p : sieve.distinctPrimeFactors(x)) {
    sum += p;
}

cout << sum; // 10
```

## When to Use This Class

Use this implementation when:
- You have multiple primality queries.
- You need repeated prime factorization.
- You need SPF-based factorization.
- You need totient or Möbius values for many integers.
- You need to enumerate divisors repeatedly.

For a single primality query on a large number, a sieve may be unnecessary. For numbers beyond the preprocessing limit, consider trial division using generated primes or a more advanced factorization algorithm.
```

## 3. One small correction before you save it

In the constructor's initializer list, use `max(0, n)` to avoid attempting an enormous vector allocation if an invalid negative limit is passed:

```cpp
Primes(int n)
    : N(n),
      spf(max(0, n) + 1, 0),
      phi(max(0, n) + 1, 0),
      mu(max(0, n) + 1, 0) {
```

Keep the existing `assert(n >= 0);` immediately inside the constructor.

**My recommendation:** Keep this class in `primes.hpp` and its documentation in `primes.md`. It will be a useful addition to your Codeforces workspace, especially as you start tackling more number-theory-heavy 1200–1600 problems.