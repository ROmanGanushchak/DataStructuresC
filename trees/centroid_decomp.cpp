#include "../types.h"

// Centroid Decomposition (0-indexed): O(N log N) build, O(log N) ancestors/node.
// Supports both:
//   1) Online centroid-tree queries via cpar[] and anc[u] = {(centroid, dist)}.
//   2) Static D&C on paths through c (replace dfs_dist with per-subtree loop).

V<Vi> g;
Vi sz, cpar; // sizes, centroid_parents
Vb dead;
V<V<pii>> anc; // anc[u]: {centroid, dist(u, c)} from root centroid down to {u, 0}

int dfs_sz(int u, int p) {
    sz[u] = 1;
    for (int v : g[u]) if (v != p && !dead[v]) sz[u] += dfs_sz(v, u);
    return sz[u];
}

int get_centroid(int u, int p, int tot) {
    for (int v : g[u]) if (v != p && !dead[v] && sz[v] * 2 > tot)
        return get_centroid(v, u, tot);
    return u;
}

void process_centroid(int u, int p, int c, int d) { // optional: [custom code in here] drop for static D&C
    anc[u].push_back({c, d});
    for (int v : g[u]) if (v != p && !dead[v]) process_centroid(v, u, c, d + 1);
}

void decomp(int u, int p = -1) {
    int c = get_centroid(u, -1, dfs_sz(u, -1));
    dead[c] = 1;
    cpar[c] = p;
    process_centroid(c, -1, c, 0); // [optional] or process paths through c across subtrees v of c
    for (int v : g[c]) if (!dead[v]) decomp(v, c);
}

void build_centroid(int root = 0) {
    int n = g.size();
    sz.assign(n, 0);
    cpar.assign(n, -1);
    dead.assign(n, 0);
    anc.assign(n, {});
    decomp(root);
}

// Online usage (e.g. paint node red, query min dist to a red node):
// Vi best(n, 1e9);
// auto paint = [&](int u) { for (auto [c, d] : anc[u]) best[c] = min(best[c], d); };
// auto query = [&](int u) { int r = 1e9; for (auto [c, d] : anc[u]) r = min(r, best[c] + d); return r; };
// (For child-subtree subtraction: anc[u][i+1].F is the child centroid of anc[u][i].F containing u.)
//
// Static D&C usage (e.g. count paths of length K, inside decomp instead of dfs_dist):
// Vi seen; cnt[0] = 1;
// for (int v : g[c]) if (!dead[v]) {
//     Vi sub;
//     auto dfs = [&](auto& self, int x, int pr, int d) -> void {
//         if (d > K) return;
//         ans += cnt[K - d]; sub.push_back(d);
//         for (int y : g[x]) if (y != pr && !dead[y]) self(self, y, x, d + 1);
//     };
//     dfs(dfs, v, c, 1);
//     for (int d : sub) cnt[d]++, seen.push_back(d);
// }
// for (int d : seen) cnt[d] = 0;
