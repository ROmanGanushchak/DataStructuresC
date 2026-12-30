#include "../types.h"

// Prime factorization via trial division (with multiplicity): O(sqrt(n)).
Vi factors(int n) {
    Vi f;
    for (int x = 2; x*x <= n; x++) {
        while (n%x == 0) {
            f.push_back(x);
            n /= x;
        }
    }
    if (n > 1) f.push_back(n);
    return f;
}