# ModInt

A lightweight modular-arithmetic class for competitive programming. Each object stores both its normalized value and its modulus, allowing different moduli to be used in the same program.

## Requirements

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
```

The implementation uses `__int128` for addition, subtraction, and multiplication intermediates. This prevents intermediate signed `long long` overflow for positive `long long` moduli.

## Implementation

```cpp
class ModInt {
private:
    ll value;
    ll mod;

    void normalize() { // O(1), O(1)
        value %= mod;
        if (value < 0) value += mod;
    }

public:
    ModInt(ll value, ll mod) : value(value), mod(mod) { // O(1), O(1)
        assert(mod > 0);
        normalize();
    }

    ll val() const { return value; } // O(1), O(1)
    ll modulus() const { return mod; } // O(1), O(1)

    ModInt operator+(const ModInt& other) const { // O(1), O(1)
        assert(mod == other.mod);
        return ModInt((__int128)value + other.value, mod);
    }

    ModInt operator-(const ModInt& other) const { // O(1), O(1)
        assert(mod == other.mod);
        return ModInt((__int128)value - other.value, mod);
    }

    ModInt operator*(const ModInt& other) const { // O(1), O(1)
        assert(mod == other.mod);
        return ModInt((__int128)value * other.value % mod, mod);
    }

    ModInt operator/(const ModInt& other) const { // O(log MOD), O(1)
        assert(mod == other.mod);
        return *this * other.inv();
    }

    ModInt& operator+=(const ModInt& other) { // O(1), O(1)
        return *this = *this + other;
    }

    ModInt& operator-=(const ModInt& other) { // O(1), O(1)
        return *this = *this - other;
    }

    ModInt& operator*=(const ModInt& other) { // O(1), O(1)
        return *this = *this * other;
    }

    ModInt& operator/=(const ModInt& other) { // O(log MOD), O(1)
        return *this = *this / other;
    }

    ModInt operator-() const { // O(1), O(1)
        return ModInt(-value, mod);
    }

    bool operator==(const ModInt& other) const { // O(1), O(1)
        return mod == other.mod && value == other.value;
    }

    bool operator!=(const ModInt& other) const { // O(1), O(1)
        return !(*this == other);
    }

    ModInt pow(ll exp) const { // O(log exp), O(1)
        assert(exp >= 0);
        ModInt base = *this;
        ModInt res(1, mod);

        while (exp > 0) {
            if (exp & 1) res *= base;
            base *= base;
            exp >>= 1;
        }
        return res;
    }

    ModInt inv() const { // O(log MOD), O(1)
        assert(value != 0);
        return pow(mod - 2);
    }

    friend ostream& operator<<(ostream& os, const ModInt& x) { // O(1), O(1)
        return os << x.value;
    }

    friend istream& operator>>(istream& is, ModInt& x) { // O(1), O(1)
        ll v;
        if (is >> v) {
            x.value = v;
            x.normalize();
        }
        return is;
    }
};
```

## Usage

```cpp
int main() {
    ModInt a(10, 1'000'000'007);
    ModInt b(3, 1'000'000'007);

    ModInt sum = a + b;
    ModInt difference = a - b;
    ModInt product = a * b;
    ModInt quotient = a / b;

    cout << sum << '\n';        // 13
    cout << difference << '\n'; // 7
    cout << product << '\n';    // 30
    cout << quotient << '\n';   // 333333339

    a += b;
    a *= b;
    cout << a.val() << '\n';    // 39
}
```

Both operands must have the same modulus. The class checks this with `assert`.

## Interface

| Method/operator | Purpose |
|---|---|
| `ModInt(x, mod)` | Constructs `x mod mod`, normalized to `[0, mod - 1]` |
| `val()` | Returns the normalized value |
| `modulus()` | Returns the modulus |
| `+`, `-`, `*`, `/` | Modular arithmetic |
| `+=`, `-=`, `*=`, `/=` | Compound assignment |
| unary `-` | Modular negation |
| `==`, `!=` | Compares both modulus and value |
| `pow(exp)` | Binary exponentiation; requires `exp >= 0` |
| `inv()` | Modular multiplicative inverse |
| `<<`, `>>` | Stream output and input |

## Complexity

Complexity comments in the implementation use **time first, auxiliary space second**.

- Construction, normalization, accessors, `+`, `-`, `*`, comparisons and unary negation: `O(1), O(1)`.
- `pow(exp)`: `O(log exp), O(1)`.
- `inv()` and division: `O(log MOD), O(1)`.

Here `MOD` denotes the modulus. Arithmetic on fixed-width integer types is treated as constant time.

## Assumptions and pitfalls

1. **Positive modulus:** `mod` must be greater than zero.
2. **Matching moduli:** Arithmetic between two `ModInt` objects requires equal moduli.
3. **Prime modulus for inverse and division:** `inv()` uses Fermat's little theorem:
   \[
   a^{-1} \equiv a^{MOD-2} \pmod{MOD}.
   \]
   Thus, the modulus must be prime and the value must be nonzero modulo that prime.
4. **Composite moduli:** A nonzero value is not necessarily invertible modulo a composite number. For a general modulus, use the extended Euclidean algorithm and check that `gcd(value, mod) == 1`.
5. **Division by zero:** `inv()` asserts that the normalized value is nonzero.
6. **No implicit integer conversion:** Wrap raw integers using the same modulus, e.g. `a + ModInt(5, a.modulus())`.
7. **Per-object modulus:** Every object stores its own modulus. This makes multiple moduli possible but adds one `long long` field per object.

## Example: combinations

For a prime modulus, factorials and inverse factorials can be precomputed:

```cpp
const ll MOD = 1'000'000'007;

vector<ModInt> fact(n + 1, ModInt(1, MOD));
vector<ModInt> invFact(n + 1, ModInt(1, MOD));

for (int i = 1; i <= n; i++) {
    fact[i] = fact[i - 1] * ModInt(i, MOD);
}

invFact[n] = fact[n].inv();

for (int i = n; i >= 1; i--) {
    invFact[i - 1] = invFact[i] * ModInt(i, MOD);
}

auto nCr = [&](int n, int r) -> ModInt {
    if (r < 0 || r > n) return ModInt(0, MOD);
    return fact[n] * invFact[r] * invFact[n - r];
};
```

This method requires the factorial denominators to be invertible; for the usual prime-modulus setup, use `n < MOD`.
