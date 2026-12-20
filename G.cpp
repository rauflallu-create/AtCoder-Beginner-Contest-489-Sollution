#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const unsigned MOD = 998244353u;

static char buf[1 << 25];
static int bl = 0, bp = 0;
static inline int gc() {
    if (bp == bl) { bl = fread(buf, 1, sizeof(buf), stdin); bp = 0; if (bl <= 0) return -1; }
    return buf[bp++];
}
static inline int readInt() {
    int c = gc(); while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static int N;
static vector<unsigned> sm, tg;
static vector<unsigned> initv;
static void build(int o, int l, int r) {
    tg[o] = 1;
    if (l == r) { sm[o] = initv[l] % MOD; return; }
    int m = (l + r) >> 1;
    build(o << 1, l, m); build(o << 1 | 1, m + 1, r);
    unsigned s = sm[o << 1] + sm[o << 1 | 1]; if (s >= MOD) s -= MOD; sm[o] = s;
}
static inline unsigned dbl(unsigned x) { x <<= 1; return x >= MOD ? x - MOD : x; }
static void update(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) { sm[o] = dbl(sm[o]); tg[o] = dbl(tg[o]); return; }
    int m = (l + r) >> 1;
    if (ql <= m) update(o << 1, l, m, ql, qr);
    if (qr > m) update(o << 1 | 1, m + 1, r, ql, qr);
    unsigned s = sm[o << 1] + sm[o << 1 | 1]; if (s >= MOD) s -= MOD;
    sm[o] = (unsigned)((ull)s * tg[o] % MOD);
}
static unsigned query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return sm[o];
    int m = (l + r) >> 1;
    unsigned s = 0;
    if (ql <= m) s = query(o << 1, l, m, ql, qr);
    if (qr > m) { s += query(o << 1 | 1, m + 1, r, ql, qr); if (s >= MOD) s -= MOD; }
    return (unsigned)((ull)s * tg[o] % MOD);
}

struct Seg { int l, r, val; };

int main() {
    int n = readInt();
    N = n;
    vector<int> p(n + 1, 0), cnt(n + 2, 0);
    for (int i = 2; i <= n; i++) { p[i] = readInt(); cnt[p[i]]++; }
    vector<int> v(n + 1);
    for (int i = 1; i <= n; i++) v[i] = readInt();
    // CSR children
    vector<int> start(n + 2, 0);
    for (int i = 1; i <= n; i++) start[i + 1] = start[i] + cnt[i];
    vector<int> ch(max(n - 1, 1)), fill_(start.begin(), start.end());
    for (int i = 2; i <= n; i++) ch[fill_[p[i]]++] = i;

    vector<int> sub(n + 1, 1), dep(n + 1, 0), heavy(n + 1, 0), order;
    order.reserve(n); order.push_back(1);
    for (int i = 0; i < n; i++) {
        int u = order[i];
        for (int k = start[u]; k < start[u + 1]; k++) { int c = ch[k]; dep[c] = dep[u] + 1; order.push_back(c); }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        if (u != 1) {
            sub[p[u]] += sub[u];
        }
    }
    for (int i = 2; i <= n; i++) { int q = p[i]; if (!heavy[q] || sub[i] > sub[heavy[q]]) heavy[q] = i; }

    vector<int> head(n + 1), pos(n + 1), clen(n + 1, 0);
    int timer = 0;
    vector<pair<int,int>> st; st.reserve(n); st.emplace_back(1, 1);
    while (!st.empty()) {
        auto [u, h] = st.back(); st.pop_back();
        head[u] = h; pos[u] = ++timer; clen[h]++;
        for (int k = start[u]; k < start[u + 1]; k++) if (ch[k] != heavy[u]) st.emplace_back(ch[k], ch[k]);
        if (heavy[u]) st.emplace_back(heavy[u], h);
    }

    initv.assign(n + 2, 0);
    for (int i = 1; i <= n; i++) initv[pos[i]] = v[i];
    sm.assign(4 * n + 4, 0); tg.assign(4 * n + 4, 1);
    build(1, 1, n);
    vector<Seg> pool(n + 1);
    vector<int> top(n + 1, 0); // size of stack for chain head h
    for (int i = 1; i <= n; i++) if (head[i] == i) {
        int b = pos[i];
        pool[b] = {b, b + clen[i] - 1, 0};
        top[i] = 1;
    }

    auto lca = [&](int a, int b) {
        while (head[a] != head[b]) {
            if (dep[head[a]] < dep[head[b]]) swap(a, b);
            a = p[head[a]];
        }
        return dep[a] < dep[b] ? a : b;
    };

    vector<unsigned> ans(n + 1, 0);
    for (int x = 1; x <= n; x++) {
        int cur = x;
        while (cur) {
            int h = head[cur];
            int l = pos[h], r = pos[cur];
            Seg* base = &pool[l];
            int &sz = top[h];
            while (sz > 0) {
                Seg &t = base[sz - 1];
                if (t.r <= r) {
                    if (t.val) {
                        int w = lca(t.val, x);
                        unsigned s = ans[w] + query(1, 1, n, t.l, t.r); if (s >= MOD) s -= MOD; ans[w] = s;
                    }
                    sz--;
                } else {
                    if (t.val && t.l <= r) {
                        int w = lca(t.val, x);
                        unsigned s = ans[w] + query(1, 1, n, t.l, r); if (s >= MOD) s -= MOD; ans[w] = s;
                    }
                    t.l = r + 1;
                    break;
                }
            }
            base[sz++] = {l, r, x};
            update(1, 1, n, l, r);
            cur = p[h];
        }
    }
    string out; out.reserve((size_t)n * 11);
    for (int i = 1; i <= n; i++) { out += to_string(ans[i]); out += '\n'; }
    fwrite(out.data(), 1, out.size(), stdout);
}
