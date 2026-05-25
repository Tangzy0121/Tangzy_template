// ============================================================
// Category: 图论 (Graph Theory)
// Template: Kruskal 最小生成树 (MST)
// Description: Kruskal 最小生成树 (MST)
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


template<typename T>
pair<T, vector<tuple<int, int, T>>> kruskal(int n, vector<tuple<T, int, int>> &edges) {
  sort(edges.begin(), edges.end()); DSU dsu(n + 1);
  T total = 0; vector<tuple<int, int, T>> tree;
  for (auto [w, u, v] : edges) {
    if (dsu.merge(u, v)) {
      total += w;
      tree.emplace_back(u, v, w);
    }
  }
  return {total, tree};
}
