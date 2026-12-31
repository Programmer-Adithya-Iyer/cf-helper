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

// #region Macros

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

// #endregion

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

void solve() {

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

// __builtin_popcount(x);
// __builtin_popcountll(x);
// __builtin_clz(x);
// __builtin_clzll(x);
// __builtin_ctz(x);
// __builtin_ctzll(x);
