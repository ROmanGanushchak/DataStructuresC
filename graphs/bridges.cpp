#include "../types.h"

// Tarjan's bridges (0-indexed undirected graph, handles multi-edges): O(V + E).
V<pii> find_bridges(const V<Vi>& g) {
    int n = g.size(), t = 0;
    Vi tin(n); 
    V<pii> res;
    auto dfs = [&](auto& self, int u, int p) -> int {
        int low = tin[u] = ++t, sp = 0, lv;
        for (int v : g[u])
            if (v == p && !sp) sp = 1;
            else if (tin[v]) low = min(low, tin[v]);
            else if ((lv = self(self, v, u)) > tin[u]) res.push_back({u, v});
            else low = min(low, lv);
        return low;
    };
    forn(i, n) if (!tin[i]) dfs(dfs, i, -1);
    return res;
}
