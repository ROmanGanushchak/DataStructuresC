#include "../types.h"

// HLD (0-indexed tree): O(N) build, O(log N) segs/LCA (O(log^2 N) w/ SegTree).
// EDGES=true stores edge (u, v) at deeper node (pos[dep[u] > dep[v] ? u : v]).
template <bool EDGES = false>
struct HLD {
    int n, timer = 0;
    Vi par, dep, sz, head, pos, heavy;
    HLD(const V<Vi>& g, int root = 0)
        : n(g.size()), par(n, -1), dep(n), sz(n, 1),
          head(n), pos(n), heavy(n, -1) {
        auto dfs_sz = [&](auto& self, int u) -> void {
            for (int v : g[u]) if (v != par[u]) {
                par[v] = u, dep[v] = dep[u] + 1;
                self(self, v); sz[u] += sz[v];
                if (heavy[u] == -1 || sz[v] > sz[heavy[u]]) heavy[u] = v;
            }
        };
        auto dfs_hld = [&](auto& self, int u, int h) -> void {
            head[u] = h, pos[u] = timer++;
            if (heavy[u] != -1) self(self, heavy[u], h);
            for (int v : g[u]) if (v != par[u] && v != heavy[u]) self(self, v, v);
        };
        dfs_sz(dfs_sz, root);
        dfs_hld(dfs_hld, root, root);
    }
    template <class F> int path(int u, int v, F fn) { // path queries [l, r] incl; ret LCA
        for (; head[u] != head[v]; v = par[head[v]]) {
            if (dep[head[u]] > dep[head[v]]) swap(u, v);
            fn(pos[head[v]], pos[v]);
        }
        if (dep[u] > dep[v]) swap(u, v);
        if (pos[u] + EDGES <= pos[v]) fn(pos[u] + EDGES, pos[v]);
        return u;
    }
    template <class F> void sub(int u, F fn) { // subtree queries [l, r] inclusive
        int l = pos[u] + EDGES, r = pos[u] + sz[u] - 1;
        if (l <= r) fn(l, r);
    }
    int lca(int u, int v) { return path(u, v, [](int, int) {}); }
};

// Iterative SegTree (point set, range query): O(log N) (use LazySeg for path upd)
using T = ll;
const T ID = 0;                    // ! 0(sum/xor), LLONG_MIN(max), LLONG_MAX(min)
T comb(T a, T b) { return a + b; } // ! commutative: a+b, max, min, a^b, gcd
struct Seg {
    int n; V<T> t;
    Seg(int n = 0) : n(n), t(2 * n, ID) {}
    void set(int p, T v) {
        for (t[p += n] = v; p >>= 1; ) t[p] = comb(t[2 * p], t[2 * p + 1]);
    }
    T query(int l, int r) { // inclusive [l, r]
        T res = ID;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = comb(res, t[l++]);
            if (r & 1) res = comb(res, t[--r]);
        }
        return res;
    }
};
// Usage:
// HLD<> hld(g); Seg st(n); // HLD<true> for edge values
// forn(i, n) st.set(hld.pos[i], a[i]); // init / point update
// T ans=ID; hld.path(u,v,[&](int l,int r){ ans = comb(ans, st.query(l,r)); });
// T s=ID;   hld.sub(u,   [&](int l,int r){ s   = comb(s,   st.query(l,r)); });
// LazySegTree: hld.path(u, v, [&](int l, int r) { lz.update(l, r, add); });
