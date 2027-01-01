
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
from urllib.parse import urlparse
import json
import re
import subprocess

ROOT = Path(__file__).resolve().parent.parent
SOLUTIONS = ROOT / "solutions"

BOILERPLATE = r'''#include <bits/stdc++.h>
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
'''


def get_problem_id(data):
    # Prefer structured metadata when available.
    contest_id = data.get("contestId")
    index = data.get("index")

    if contest_id is not None and index:
        return f"{contest_id}{index}"

    # Otherwise extract the ID from the URL.
    url = data.get("url", "")
    path = urlparse(url).path

    patterns = [
        r"/problemset/problem/(\d+)/([A-Za-z0-9]+)",
        r"/contest/(\d+)/problem/([A-Za-z0-9]+)",
        r"/gym/(\d+)/problem/([A-Za-z0-9]+)",
    ]

    for pattern in patterns:
        match = re.search(pattern, path)

        if match:
            return f"{match.group(1)}{match.group(2)}"

    return None


def open_in_vscode(file_path):
    try:
        subprocess.Popen(
            ["code", "--reuse-window", str(file_path)],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL
        )
        print(f"Opening: {file_path.name}")

    except FileNotFoundError:
        print(
            "Could not find the VS Code CLI command 'code'. "
            "The solution was created but could not be opened."
        )


class Handler(BaseHTTPRequestHandler):

    def do_POST(self):
        try:
            length = int(self.headers.get("Content-Length", 0))

            if length <= 0:
                self.send_error(400, "Empty request body")
                return

            data = json.loads(self.rfile.read(length))

            problem_id = get_problem_id(data)

            if not problem_id:
                print("Could not identify the problem.")
                self.send_error(400, "Invalid problem metadata")
                return

            SOLUTIONS.mkdir(parents=True, exist_ok=True)

            file_path = SOLUTIONS / f"{problem_id}.cpp"

            try:
                # Exclusive creation: never overwrite an existing solution.
                with file_path.open("x", encoding="utf-8") as file:
                    file.write(BOILERPLATE)

                print(f"Created: {file_path.name}")

            except FileExistsError:
                print(f"Already exists: {file_path.name}")

            # Open both newly created and existing solutions.
            open_in_vscode(file_path)

            self.send_response(200)
            self.end_headers()
            self.wfile.write(b"OK")

        except (json.JSONDecodeError, UnicodeDecodeError):
            self.send_error(400, "Invalid JSON payload")

        except Exception as error:
            print(f"Error: {error}")
            self.send_error(500, "Internal server error")


if __name__ == "__main__":
    SOLUTIONS.mkdir(parents=True, exist_ok=True)

    server = HTTPServer(("127.0.0.1", 10046), Handler)

    print("Competitive Companion listener running on port 10046...")
    server.serve_forever()
