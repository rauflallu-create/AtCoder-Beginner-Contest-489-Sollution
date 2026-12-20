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
    int n,q;
    cin >> n >> q;
    vector<int>l(n),r(n);
    forn(i,n){
        cin >> l[i] >> r[i];
    }
    sort(all(l));
    sort(all(r));
    while(q--){
        int s,e;
        cin >> s >> e;
        int fb = upper_bound(all(r),s) - r.begin();
        int ef = l.end() - lower_bound(l.begin(), l.end(), e);
        cout << fb + ef << "\n";
    }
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
