// ============================================================
// Category: 图论 (Graph Theory)
// Template: 点分治 (Centroid Decomposition)
// Description: 处理树上路径统计(距离=k 的对数等)。每层选重心, 统计过重心的路径, 递归 O(n log n)。 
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


void centroid_decomp(const vector<vector<pair<int, int>>> &g, int n) {
  vector<int> sz(n + 1), vis(n + 1);
  auto get_sz = [&](auto &self, int u, int fa) -> int {
    sz[u] = 1; for (auto [v, w] : g[u]) if (v != fa && !vis[v]) sz[u] += self(self, v, u);
    return sz[u];
  };
  auto get_cent = [&](auto &self, int u, int fa, int total) -> int {
    for (auto [v, w] : g[u]) if (v != fa && !vis[v] && sz[v] * 2 > total)
    return self(self, v, u, total);
    return u;
  };
  auto calc = [&](auto &self, int u, int fa, int dep, auto &collect) {
    collect.push_back(dep);
    for (auto [v, w] : g[u]) if (v != fa && !vis[v]) self(self, v, u, dep + w, collect);
  };
  auto solve = [&](auto &self, int u) -> void {
    int cent = get_cent(get_cent, u, 0, get_sz(get_sz, u, 0));
    vis[cent] = 1;
    // 统计经过 cent 的路径
    for (auto [v, w] : g[cent]) if (!vis[v]) {
      vector<int> paths; calc(calc, v, cent, w, paths);
      // process paths here
    }
    for (auto [v, w] : g[cent]) if (!vis[v]) self(self, v);
  };
  solve(solve, 1);
}
