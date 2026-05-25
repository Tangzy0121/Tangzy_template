// ============================================================
// Category: 图论 (Graph Theory)
// Template: 树的重心 (Centroid)
// Description: 删去重心后, 每棵子树大小 \le n/2。用于点分治。 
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


int centroid(const vector<vector<int>> &g, int n, int u = 1) {
  vector<int> sz(n + 1);
  int cent = 0;
  auto dfs = [&](auto &self, int u, int fa) -> void {
    sz[u] = 1; int max_sub = 0;
    for (int v : g[u]) if (v != fa) {
      self(self, v, u); sz[u] += sz[v]; max_sub = max(max_sub, sz[v]);
    }
    max_sub = max(max_sub, n - sz[u]);
    if (max_sub <= n / 2) cent = u;
  };
  dfs(dfs, u, 0);
  return cent;
}
