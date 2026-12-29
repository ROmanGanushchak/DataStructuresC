#include "types.h"

// Convex Hull (Andrew's monotone chain): O(N log N), CCW from min-xy, no collinear.
// coordinates up to ~1e9 so cross fits in ll
#define pii pair<ll, ll>

ll cross(pii o, pii a, pii b) { return (a.F-o.F)*(b.S-o.S) - (a.S-o.S)*(b.F-o.F); }  // > 0 if o->a->b turns left

V<pii> hull(V<pii> p) {
    sort(all(p)), p.erase(unique(all(p)), p.end());
    int n = p.size(), k = 0;
    if (n < 3) return p;
    V<pii> h(2*n);
    for (int i = 0; i < n; h[k++] = p[i++]) while (k >= 2 && cross(h[k-2], h[k-1], p[i]) <= 0) k--;
    for (int i = n-2, t = k+1; i >= 0; h[k++] = p[i--]) while (k >= t && cross(h[k-2], h[k-1], p[i]) <= 0) k--;
    h.resize(k-1);
    return h;
}
