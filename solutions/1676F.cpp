#include <bits/stdc++.h>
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

void solve() {
    int n, k; cin >> n >> k;
    vi a(n); REP(i,n) cin >> a[i];

    mii mp;
    for (auto &x: a) mp[x]++;

    int m = mp.size();
    vi b; b.reserve(m);
    for (auto &[key, v]: mp) {
        if (v >= k) b.push_back(key);
    } 

    if (b.empty()) { cout << -1 << nl; return; }

    sort(all(b));
    dbg(b);

    ll left = 0, sz = 0;
    for (int i = 0; i < m; i++) {
        int j = i + 1;
        while (j < n && b[j] == b[j - 1] + 1)
            j++;
        if (j - i > sz) {
            sz = j - i;
            left = b[i];
        }
    }

    if (sz == 0) { cout << -1 << nl; return; }
    cout << left << ' ' << (left + sz - 1) << nl;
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
