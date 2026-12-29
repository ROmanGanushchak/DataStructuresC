#include "../types.h"

// Max flow via Dinic + Capacity Scaling (U = max edge cap):
//   General graph:          O(V * E * log U)
//   Unit-capacity edges:    O(E * min(V^(2/3), E^(1/2)))
//   Unit network / Bipartite matching: O(E * sqrt(V))
struct Dinic {
    struct E { int to, rev; ll c; };
    vector<vector<E>> g;
    vector<int> lvl, ptr, q;
    ll mx = 0;

    Dinic(int n) : g(n), lvl(n), ptr(n), q(n) {}

    void add(int u, int v, ll c) {
        if (u == v || !c) return;
        mx = max(mx, c);
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }

    bool bfs(int s, int t, ll lim) {
        fill(lvl.begin(), lvl.end(), 0);
        int l = 0, r = 0;
        lvl[q[r++] = s] = 1;
        while (l < r && !lvl[t]) {
            int v = q[l++];
            for (auto& e : g[v])
                if (!lvl[e.to] && e.c >= lim)
                    lvl[q[r++] = e.to] = lvl[v] + 1;
        }
        return lvl[t];
    }

    ll dfs(int v, int t, ll f, ll lim) {
        if (v == t) return f;
        ll pushed = 0;
        for (int& i = ptr[v]; i < (int)g[v].size(); i++) {
            auto& e = g[v][i];
            if (lvl[e.to] == lvl[v] + 1 && e.c >= lim) {
                ll p = dfs(e.to, t, min(f - pushed, e.c), lim);
                if (p) {
                    e.c -= p;
                    g[e.to][e.rev].c += p;
                    pushed += p;
                    if (f - pushed < lim) return pushed;
                }
            }
        }
        return pushed;
    }

    ll flow(int s, int t) {
        if (s == t) return 0;
        ll ans = 0, lim = 1;
        while (lim <= mx / 2) lim <<= 1;
        for (; lim; lim >>= 1)
            while (bfs(s, t, lim)) {
                fill(ptr.begin(), ptr.end(), 0);
                while (ll p = dfs(s, t, LLONG_MAX, lim)) ans += p;
            }
        return ans;
    }
};
