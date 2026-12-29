#include "../types.h"

// Max flow via Ford-Fulkerson + Capacity Scaling (DFS, U = max edge cap):
//   General graph:          O(E^2 * log U)
//   Unit-cap / small flow:  O(E * F)
//   Bipartite matching:     O(V * E)  (since F <= V)
struct FordFulkerson {
    struct E { int to, rev; ll c; };
    vector<vector<E>> g;
    vector<int> vis;
    int timer = 0;
    ll mx = 0;

    FordFulkerson(int n) : g(n), vis(n) {}

    void add(int u, int v, ll c) {
        if (u == v || !c) return;
        mx = max(mx, c);
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }

    ll dfs(int v, int t, ll f, ll lim) {
        if (v == t) return f;
        vis[v] = timer;
        for (auto& e : g[v])
            if (vis[e.to] != timer && e.c >= lim)
                if (ll p = dfs(e.to, t, min(f, e.c), lim))
                    return e.c -= p, g[e.to][e.rev].c += p, p;
        return 0;
    }

    ll flow(int s, int t) {
        if (s == t) return 0;
        ll ans = 0, lim = 1, p;
        while (lim <= mx / 2) lim <<= 1;
        for (; lim; lim >>= 1)
            while (++timer && (p = dfs(s, t, LLONG_MAX, lim))) ans += p;
        return ans;
    }
};
