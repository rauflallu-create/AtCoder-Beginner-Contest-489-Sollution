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
    string S;
    int K;
    ll W;
    if (!(cin >> S >> K >> W)) return;

    const ll LIM = W + 1;

    vector<ll> len(K + 1, 0);
    vector<int> rot(K + 1, 0);
    vector<array<ll, 6>> cnt(K + 1);

    len[0] = 1;
    rot[0] = 0;
    cnt[0].fill(0);
    cnt[0][0] = 1;

    for1(i, K) {
        ll cur_len = 0;
        int cur_rot = 0;
        array<ll, 6> cur_cnt{};

        for (char ch : S) {
            if (ch == 'L') {
                cur_len = min(LIM, cur_len + 1);
                cur_rot = (cur_rot + 1) % 6;
            } else if (ch == 'R') {
                cur_len = min(LIM, cur_len + 1);
                cur_rot = (cur_rot + 5) % 6;
            } else {
                cur_len = min(LIM, cur_len + len[i - 1]);
                forn(d, 6) {
                    int nd = (cur_rot + d) % 6;
                    cur_cnt[nd] = min(LIM, cur_cnt[nd] + cnt[i - 1][d]);
                }
                cur_rot = (cur_rot + rot[i - 1]) % 6;
            }
        }
        len[i] = cur_len;
        rot[i] = cur_rot;
        cnt[i] = cur_cnt;
    }

    array<ll, 6> N{};
    ll rem = W;
    int cur_rot = 0;

    rfor(i, K + 1) {
        if (rem == 0) break;
        if (i == 0) {
            N[cur_rot] += 1;
            rem = 0;
            break;
        }
        for (char ch : S) {
            if (rem == 0) break;
            if (ch == 'L') {
                cur_rot = (cur_rot + 1) % 6;
                rem -= 1;
            } else if (ch == 'R') {
                cur_rot = (cur_rot + 5) % 6;
                rem -= 1;
            } else {
                if (rem >= len[i - 1]) {
                    forn(d, 6) {
                        N[(cur_rot + d) % 6] += cnt[i - 1][d];
                    }
                    rem -= len[i - 1];
                    cur_rot = (cur_rot + rot[i - 1]) % 6;
                } else {
                    break;
                }
            }
        }
    }

    ll lo = max({-N[3], -N[1], -N[5]});
    ll hi = min({N[0], N[4], N[2]});

    auto f = [&](ll x) -> ll {
        return min(2 * N[0] - x, 2 * N[3] + x) +
               min(2 * N[4] - x, 2 * N[1] + x) +
               min(2 * N[2] - x, 2 * N[5] + x);
    };

    ll candidates[5] = {lo, hi, N[0] - N[3], N[4] - N[1], N[2] - N[5]};
    ll max_keep = 0;

    for (ll x : candidates) {
        ll xc = max(lo, min(hi, x));
        if (lo <= xc && xc <= hi) {
            max_keep = max(max_keep, f(xc));
        }
    }

    ll total_F = 0;
    forn(d, 6) total_F += N[d];

    cout << total_F - max_keep << '\n';
}

in64 main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc = 1;
    while (tc--) {
        solve();
    }
    return 0;
}
