#include "types.h"

// All return argmin of unimodal f on [l, r] (strictly down, then strictly up; plateaus break it).
// tsearch: ints, ~2*log2(n) calls of f. Default choice.
// fsearch: ints, Fibonacci, ~1.44*log2(n) calls. Use when f is expensive (e.g. O(n) per call).
// gsearch: reals, golden-section, 1 call per iteration (ternary needs 2). Use for doubles.

template<class F> int tsearch(int l, int r, F f) {
    while (l < r) {
        int m = l + (r - l) / 2;
        if (f(m) > f(m + 1)) l = m + 1; else r = m; // for maximum change to f(m) < f(m + 1), to get rightmost max make <= or >=
    }
    return l;
}

template<class F> int fsearch(ll l, ll r, F f) {
    ll p = 1, q = 1, a, b;
    while (q < r - l) q += p, p = q - p;
    auto fa = f(a = l + q - p), fb = (b = l + p) > r ? fa : f(b);
    while (q > 3) { // for maximum change fa < fb, fx < f(m) to >
        swap(p, q -= p);
        if (b > r || fa < fb) b = a, fb = fa, fa = f(a = l + q - p);
        else l = a, a = b, fa = fb, fb = (b = l + p) > r ? fa : f(b);
    }
    ll m = l; auto fm = f(l);
    for (ll x = l; ++x <= min(l + 3, r);) if (auto fx = f(x); fx < fm) m = x, fm = fx;
    return m;
}

template<class F> double gsearch(double l, double r, F f, int it = 100) {
    double g = (sqrt(5) - 1) / 2, a = r - g * (r - l), b = l + g * (r - l), fa = f(a), fb = f(b);
    while (it--) // for maximum change fa < fb to >
        if (fa < fb) r = b, b = a, fb = fa, fa = f(a = r - g * (r - l));
        else l = a, a = b, fa = fb, fb = f(b = l + g * (r - l));
    return a;
}
