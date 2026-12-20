/* rauf_muhtadi
   Date: 20/12/2026
   Status: noobra
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using in64 = int;

constexpr ll INF64 = (1LL << 62);
constexpr int INF32 = int(1e9) + 7;
constexpr ll MOD = 1000000007LL;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()

#define forn(i, n) for (int i = 0; i < (int)(n); ++i)
#define for1(i, n) for (int i = 1; i <= (int)(n); ++i)
#define rfor(i, n) for (int i = (int)(n) - 1; i >= 0; --i)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

#define cinv(v, n) vector<int> v(n); forn(i, n) cin >> v[i];
#define cinvl(v, n) vector<long long> v(n); forn(i, n) cin >> v[i];
#define coutv(v) do { for (const auto& x : (v)) cout << x << ' '; cout << '\n'; } while (false)
#define minv(v) (*min_element(all(v)))
#define maxv(v) (*max_element(all(v)))
#define sumv(v) accumulate(all(v), 0LL)
#define unq(v) do { sort(all(v)); (v).erase(unique(all(v)), (v).end()); } while (false)
#define yes cout << "YES\n"
#define no cout << "NO\n"

void solve() {
    int n;
    ll m;
    cin >> n >> m;
    vector<ll> S(n), L(n);
    vector<pair<ll, ll>> pts; 
    for (int i = 0; i < n; i++) {
        cin >> S[i] >> L[i];
        for (int k = 0; k < 2; k++) {
            long long x = S[i] + k * m;
            pts.push_back({x, x + L[i] - m});
        }
    }
    sort(all(pts));

    vector<int> ord(n);
    iota(all(ord), 0);
    sort(all(ord), [&](int p, int q) {
        return S[p] + L[p] < S[q] + L[q];
    });
    int sz = 3 * m + 5;
    vector<int> bit(sz + 1, 0);
    auto add = [&](ll y) {
        for (ll i = y + m + 1; i <= sz; i += i & -i) {
            bit[i]++;
        }
    };
    auto pref = [&](long long y) { 
        long long r = 0;
        for (long long i = y + m + 1; i > 0; i -= i & -i){
             r += bit[i];
        }
        return r;
    };

    ll total = 0, added = 0;
    size_t ptr = 0;
    for (in64 idx : ord) {
        ll lim = S[idx] + L[idx];
        while (ptr < pts.size() && pts[ptr].first <= lim) {
            add(pts[ptr].second);
            added++;
            ptr++;
        }
        ll a = S[idx];
        total += added - pref(a - 1);
    }
    cout << total / 2 << "\n";
}

in64 main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc = 1;
    // cin >> tc;
    while (tc--) {
        solve();
    }
    return 0;
}
