#include "types.h"
// GNU-only (GCC / libstdc++: CF, ICPC, AtCoder, CSES; not Apple Clang)
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/trie_policy.hpp>
#include <ext/pb_ds/priority_queue.hpp>
#include <ext/rope>
namespace pbds = __gnu_pbds; // avoids clash with std::priority_queue
using __gnu_cxx::rope;       // __gnu_cxx::crope == rope<char>

// 1. Ordered Set & Ordered Map (RB-tree: k-th element & rank, all O(log n))
template<class T, class Cmp = less<T>>
using oset = pbds::tree<T, pbds::null_type, Cmp, pbds::rb_tree_tag,
                        pbds::tree_order_statistics_node_update>;

template<class K, class Val, class Cmp = less<K>>
using omap = pbds::tree<K, Val, Cmp, pbds::rb_tree_tag,
                        pbds::tree_order_statistics_node_update>;

void demo_oset() {
    oset<int> s, hi;
    s.insert(10); s.insert(20); s.insert(30);
    int kth = *s.find_by_order(1);  // 20 (0-indexed; end() if k >= size)
    int cnt = s.order_of_key(25);   // 2  (count of elements strictly < 25)
    s.split(15, hi);                // moves elements > 15 into hi (overwrites hi)
    s.join(hi);                     // merges hi back (keys must not overlap)

    // Multiset: store {val, unique_id} (avoid less_equal: breaks erase/find)
    oset<pii> ms; int uid = 0;
    ms.insert({5, uid++}); ms.insert({5, uid++}); ms.insert({9, uid++});
    int lt5 = ms.order_of_key({5, 0});       // count < 5
    int le5 = ms.order_of_key({5, INT_MAX}); // count <= 5
    int k0  = ms.find_by_order(0)->F;        // 0-th smallest value
    auto it = ms.lower_bound({5, 0});        // erase one copy of 5
    if (it != ms.end() && it->F == 5) ms.erase(it);

    omap<int, str> mp;
    mp[10] = "ten"; mp[2] = "two";
    auto [k, val] = *mp.find_by_order(0);    // {2, "two"}
}

// 2. Custom Augmented RB-Tree (node_update): subtree sum -> range sum O(log n)
template<class Node_CItr, class Node_Itr, class Cmp_Fn, class _Alloc>
struct sum_update {
    using metadata_type = ll;
    virtual Node_CItr node_begin() const = 0;
    virtual Node_CItr node_end() const = 0;
    void operator()(Node_Itr it, Node_CItr end_it) const {
        ll s = **it; // for omap<K, Val> use (**it).second
        if (it.get_l_child() != end_it) s += it.get_l_child().get_metadata();
        if (it.get_r_child() != end_it) s += it.get_r_child().get_metadata();
        const_cast<ll&>(it.get_metadata()) = s;
    }
    ll prefix_sum(ll x) const { // sum of all keys < x
        ll res = 0;
        for (auto it = node_begin(); it != node_end(); )
            if (Cmp_Fn()(**it, x)) {
                auto l = it.get_l_child();
                res += **it + (l != node_end() ? l.get_metadata() : 0LL);
                it = it.get_r_child();
            } else it = it.get_l_child();
        return res;
    }
};
using sum_set = pbds::tree<ll, pbds::null_type, less<ll>,
                           pbds::rb_tree_tag, sum_update>;

void demo_custom_tree() {
    sum_set s;
    s.insert(3); s.insert(7); s.insert(10);
    ll sum_lt_10 = s.prefix_sum(10); // 10 (3 + 7); range [l, r) = pre(r) - pre(l)
}

// 3. Patricia Trie (string prefix search; swap null_type->Val for map): O(|s|) ops
using ptrie = pbds::trie<str, pbds::null_type, pbds::trie_string_access_traits<>,
                         pbds::pat_trie_tag, pbds::trie_prefix_search_node_update>;

void demo_trie() {
    ptrie t;
    t.insert("cat"); t.insert("car"); t.insert("dog");
    auto [l, r] = t.prefix_range("ca"); // O(|prefix|); iterates sorted matches
    for (auto it = l; it != r; ++it) cout << *it << "\n"; // "car", "cat"
}

// 4. Pairing Heap (mergeable PQ): O(1) push/join, O(log n) amort pop/modify/erase
template<class T, class Cmp = less<T>>
using heap = pbds::priority_queue<T, Cmp, pbds::pairing_heap_tag>;

void demo_heap() {
    heap<int, greater<int>> h1, h2; // min-heap (default less<T> is max-heap)
    auto it = h1.push(10);          // O(1), returns point_iterator
    h1.modify(it, 3);               // O(log n) decrease/increase key (Dijkstra)
    h2.push(5);
    h1.join(h2);                    // O(1) merge h2 into h1 (h2 becomes empty)
    h1.erase(it);                   // O(log n) erase arbitrary element
}

// 5. Rope (implicit balanced tree / persistent sequence: split & concat O(log n))
void demo_rope() {
    rope<int> r;
    for (int i = 0; i < 5; i++) r.push_back(i); // [0, 1, 2, 3, 4]
    rope<int> snap = r;                 // O(1) persistent copy (copy-on-write)
    rope<int> sub = r.substr(1, 3);     // [1, 2, 3] in O(log n)
    r.erase(1, 3);                      // [0, 4]
    r.insert(0, sub);                   // [1, 2, 3, 0, 4] (or: r = sub + r)
    int x = r[2];                       // O(log n) read
    r.replace(2, 99);                   // O(log n) point write
    rope<int> both = r + snap;          // O(log n) non-destructive concat
}
