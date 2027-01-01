#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#ifdef LOCAL
#include "../library/miscellaneous/debug.hpp"
#else
#define dbg(...) ((void)0)
#define dbg_graph(...) ((void)0)
#endif

using ll = long long;
using ull = unsigned long long;
using ld = long double;

using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pli = pair<ll, int>;
using pil = pair<int, ll>;

using vi = vector<int>;
using vll = vector<ll>;
using vvi = vector<vi>;
using vvll = vector<vll>;

using si = set<int>;
using sll = set<ll>;

using usi = unordered_set<int>;
using usll = unordered_set<ll>;

using mii = map<int, int>;
using mll = map<ll, ll>;

using umii = unordered_map<int, int>;
using umll = unordered_map<ll, ll>;

constexpr int MOD = 1e9 + 7;
constexpr int MOD2 = 998244353;

constexpr int INF = 1e9;
constexpr ll LINF = 4e18;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

#define sz(x) (static_cast<int>((x).size()))

#define pb push_back
#define eb emplace_back

#define ff first
#define ss second

#define nl '\n'

#define YES cout << "YES\n"
#define NO cout << "NO\n"

#define minv(v) (*min_element(all(v)))
#define maxv(v) (*max_element(all(v)))

using std::gcd;
using std::lcm;

#define is_even(x) ((x) % 2 == 0)
#define is_odd(x) ((x) % 2 != 0)

#define set_bit(x, i) ((x) | (1LL << (i)))
#define clear_bit(x, i) ((x) & ~(1LL << (i)))
#define toggle_bit(x, i) ((x) ^ (1LL << (i)))
#define check_bit(x, i) (((x) >> (i)) & 1LL)

#define FOR(i, a, b) for (int i = a; i < b; i++)
#define ROF(i, a, b) for (int i = a; i >= b; i--)
#define REP(i, n) for (int i = 0; i < n; i++)

ll cdiv(ll a, ll b) {
    return a / b + (a % b != 0);
}

ll fdiv(ll a, ll b) {
    return a / b - (a % b < 0);
}

bool is_prime(ll n) {
    if (n < 2) return false;

    for (ll i = 2; i <= n / i; i++) {
        if (n % i == 0) return false;
    }

    return true;
}

// Bitwise functions
// __builtin_popcount(x);   Counts the number of set bits (1s) in an unsigned int.
// __builtin_popcountll(x); Counts the number of set bits (1s) in an unsigned long long.
// __builtin_clz(x);        Counts leading zeros (from the most significant bit) in an unsigned int.
// __builtin_clzll(x);      Counts leading zeros in an unsigned long long.
// __builtin_ctz(x);        Counts trailing zeros (from the least significant bit) in an unsigned int.
// __builtin_ctzll(x);      Counts trailing zeros in an unsigned long long.

class Primes {
private:
    int N;
    vector<int> spf;
    vector<int> phi;
    vector<int> mu;
    vector<int> primeList;

public:
    Primes(int n) : N(n), spf(n + 1, 0), phi(n + 1, 0), mu(n + 1, 0) { // O(N), O(N)
        assert(n >= 0);

        if (N >= 1) {
            spf[1] = 1;
            phi[1] = 1;
            mu[1] = 1;
        }

        for (int i = 2; i <= N; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                phi[i] = i - 1;
                mu[i] = -1;
                primeList.push_back(i);
            }

            for (int p : primeList) {
                if (p > spf[i] || 1LL * i * p > N) break;

                int x = i * p;
                spf[x] = p;

                if (p == spf[i]) {
                    phi[x] = phi[i] * p;
                    mu[x] = 0;
                    break;
                }

                phi[x] = phi[i] * (p - 1);
                mu[x] = -mu[i];
            }
        }
    }

    int limit() const { // O(1), O(1)
        return N;
    }

    const vector<int>& primes() const { // O(1), O(1)
        return primeList;
    }

    int count() const { // O(1), O(1)
        return (int)primeList.size();
    }

    bool isPrime(int x) const { // O(1), O(1)
        assert(x >= 0 && x <= N);
        return x >= 2 && spf[x] == x;
    }

    int smallestPrimeFactor(int x) const { // O(1), O(1)
        assert(x >= 1 && x <= N);
        return spf[x];
    }

    int eulerPhi(int x) const { // O(1), O(1)
        assert(x >= 1 && x <= N);
        return phi[x];
    }

    int mobius(int x) const { // O(1), O(1)
        assert(x >= 1 && x <= N);
        return mu[x];
    }

    vector<pair<int, int>> factorize(int x) const { // O(log x), O(log x)
        assert(x >= 1 && x <= N);
        vector<pair<int, int>> factors;

        while (x > 1) {
            int p = spf[x];
            int cnt = 0;

            while (x % p == 0) {
                x /= p;
                cnt++;
            }

            factors.push_back({p, cnt});
        }

        return factors;
    }

    vector<int> distinctPrimeFactors(int x) const { // O(log x), O(log x)
        assert(x >= 1 && x <= N);
        vector<int> factors;

        while (x > 1) {
            int p = spf[x];
            factors.push_back(p);

            while (x % p == 0) x /= p;
        }

        return factors;
    }

    vector<int> divisors(int x) const { // O(d(x) log d(x)), O(d(x))
        assert(x >= 1 && x <= N);
        vector<int> divs = {1};

        for (auto [p, cnt] : factorize(x)) {
            int sz = divs.size();
            int power = 1;

            for (int i = 1; i <= cnt; i++) {
                power *= p;

                for (int j = 0; j < sz; j++) {
                    divs.push_back(divs[j] * power);
                }
            }
        }

        sort(divs.begin(), divs.end());
        return divs;
    }
};

Primes p(1e6);

void solve() {
    int n; cin >> n;
    vi nums(n); REP(i,n) cin >> nums[i];

    mll mp;

    FOR(i,0,n) {
        vector<pii> factors = p.factorize(nums[i]);
        for (auto &[k, v]: factors) {
            mp[k] += 1LL * v;
        }
    }
    for(auto &[k, v] : mp) {
        if (v % n != 0) {
            NO; return;
        }
    }

    YES;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
