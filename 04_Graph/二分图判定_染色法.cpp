// ============================================================
// Category: 图论 (Graph Theory)
// Template: 二分图判定 (染色法)
// Description: 二分图判定 (染色法)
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


pair<bool, vector<int>> is_bipartite(const vector<vector<int>> &g) {
  int n = g.size() - 1; vector<int> col(n + 1, -1);
  auto dfs = [&](auto &self, int u, int c) -> bool {
    col[u] = c;
    for (int v : g[u]) {
      if (col[v] == -1) { if (!self(self, v, c ^ 1)) return false; }
      else if (col[v] == c) return false;
    }
    return true;
  };
  for (int i = 1; i <= n; i++) if (col[i] == -1 && !dfs(dfs, i, 0)) return {false, col};
  return {true, col};
}
