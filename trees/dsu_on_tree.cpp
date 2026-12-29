#include "../types.h"

// DSU on tree (small-to-large): offline subtree queries on 0-indexed tree, O(N log N).
// Clears light children, keeps heavy child, re-adds light subtrees via [tin, tout).

V<Vi> g;
Vi big, tin, tout, ver;
Vi col, cnt, ans; // problem-specific state
int cur = 0;

void add(int u) { if (++cnt[col[u]] == 1) cur++; }

int dfs_sz(int u, int p) {
    tin[u] = ver.size();
    ver.push_back(u);
    int s = 1, mx = 0;
    for (int v : g[u]) if (v != p) {
        int sv = dfs_sz(v, u);
        s += sv;
        if (sv > mx) mx = sv, big[u] = v;
    }
    tout[u] = ver.size();
    return s;
}

void dfs(int u, int p, bool keep) {
    for (int v : g[u]) if (v != p && v != big[u]) dfs(v, u, 0);
    if (big[u] != -1) dfs(big[u], u, 1);
    for (int v : g[u]) if (v != p && v != big[u])
        for (int t = tin[v]; t < tout[v]; t++) add(ver[t]);
    add(u);
    ans[u] = cur; // answer queries for u (state holds u's subtree)
    if (!keep) {
        for (int t = tin[u]; t < tout[u]; t++) cnt[col[ver[t]]] = 0;
        cur = 0;
    }
}

void solve_tree(int root = 0) {
    int n = g.size();
    ver.clear();
    tin = tout = ans = Vi(n);
    big.assign(n, -1);
    dfs_sz(root, -1);
    dfs(root, -1, 0);
}
