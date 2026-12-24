// https://codeforces.com/blog/entry/124286
#include "../types.h"

// allows to solve problems where u have botoom-up dp and u need to bruteforce solution for all roots or roots without 1 edge
// Rerooting DP on a 0-indexed tree g. Time: O(sum(deg(u) * log(deg(u)))) <= O(N log N)
// Callbacks: Agg and Res can be custom structs
//   base(u)                -> Agg : initial aggregate for vertex u with no neighbors merged
//   merge(agg, val, u, ei) -> Agg : merge neighbor's DP value val (via edge g[u][ei]) into agg
//   fin(agg, u, ei)        -> Val : finalize agg at u toward edge ei (ei = -1 for full tree at u)
// Returns tuple (root_dp, edge_dp, redge_dp):
//   root_dp[u]     : DP value of the entire tree rooted at u
//   edge_dp[u][i]  : DP value of neighbor v = g[u][i]'s subtree when rooted at u (v's side of edge (u, v))
//   redge_dp[u][i] : DP value of u's subtree when rooted at v = g[u][i] (u's side of edge (u, v); equals edge_dp[v][rev_i])
auto reroot = [](const auto& g, auto base, auto merge, auto fin) {
    int n = g.size();
    using Val = decay_t<decltype(fin(base(0), 0, 0))>;
    V<Val> root_dp(n), dp(n), up(n);
    V<V<Val>> edge_dp(n), redge_dp(n);

    // 1. BFS order & parents (iterative to avoid recursion stack overflow)
    Vi ord = {0}, par(n, -1);
    forn(i, n) {
        int u = ord[i];
        for (auto v : g[u]) if (v != par[u]) par[v] = u, ord.push_back(v);
    }

    // 2. Bottom-up DP (tree rooted at 0)
    for (int i = n - 1; i >= 0; i--) {
        int u = ord[i], pe = -1;
        auto agg = base(u);
        forn(e, (int)g[u].size()) {
            int v = g[u][e];
            if (v == par[u]) pe = e;
            else agg = merge(agg, dp[v], u, e);
        }
        dp[u] = fin(agg, u, pe);
    }

    // 3. Top-down rerooting via divide-and-conquer over each vertex's neighbors
    for (int u : ord) {
        int d = g[u].size();
        edge_dp[u].resize(d);
        redge_dp[u].resize(d);
        forn(i, d) edge_dp[u][i] = (g[u][i] == par[u] ? up[u] : dp[g[u][i]]);

        auto dnc = [&](auto& self, int l, int r, auto cur) {
            if (r - l == 1) {
                redge_dp[u][l] = fin(cur, u, l);
                if (!l) root_dp[u] = fin(merge(cur, edge_dp[u][0], u, 0), u, -1);
                return;
            }
            int m = (l + r) / 2;
            auto L = cur;
            for (int i = m; i < r; i++) L = merge(L, edge_dp[u][i], u, i);
            self(self, l, m, L);
            for (int i = l; i < m; i++) cur = merge(cur, edge_dp[u][i], u, i);
            self(self, m, r, cur);
        };
        if (d) dnc(dnc, 0, d, base(u));
        else root_dp[u] = fin(base(u), u, -1);

        forn(i, d) if (g[u][i] != par[u]) up[g[u][i]] = redge_dp[u][i];
    }

    return make_tuple(std::move(root_dp), std::move(edge_dp), std::move(redge_dp));
};
// auto base = [&](int vertex) -> Agg { return {}; };
// auto merge_into = [&](Agg agg, Res neighbor_dp, int vertex, int edge_index) -> Agg { return agg; };
// auto finalize_merge = [&](Agg agg, int vertex, int edge_index) -> Res { return {}; };