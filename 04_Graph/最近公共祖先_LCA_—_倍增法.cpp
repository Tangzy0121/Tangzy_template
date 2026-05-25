// ============================================================
// Category: 图论 (Graph Theory)
// Template: 最近公共祖先 (LCA) — 倍增法
// Description: 最近公共祖先 (LCA) — 倍增法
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


struct LCA {
  int n, log_n; vector<vector<int>> up; vector<int> depth;
  LCA(const vector<vector<int>> &g, int root = 1) {
    n = g.size() - 1; log_n = __lg(n) + 1;
    up.assign(log_n, vector<int>(n + 1));
    depth.resize(n + 1);
    auto dfs = [&](auto &self, int u, int p) -> void {
      up[0][u] = p;
      for (int i = 1; i < log_n; i++) up[i][u] = up[i - 1][up[i - 1][u]];
      for (int v : g[u]) if (v != p) {
        depth[v] = depth[u] + 1;
        self(self, v, u);
      }
    };
    dfs(dfs, root, 0);
  }
  int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int i = 0; i < log_n; i++) if (diff >> i & 1) u = up[i][u];
    if (u == v) return u;
    for (int i = log_n - 1; i >= 0; i--) {
      if (up[i][u] != up[i][v]) {
        u = up[i][u];
        v = up[i][v];
      }
    }
    return up[0][u];
  }
  int dist(int u, int v) { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }
  int kth_ancestor(int u, int k) {
    for (int i = 0; i < log_n; i++) if (k >> i & 1) u = up[i][u];
    return u;
  }
};
