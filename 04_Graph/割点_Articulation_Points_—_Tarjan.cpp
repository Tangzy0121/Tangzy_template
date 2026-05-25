// ============================================================
// Category: 图论 (Graph Theory)
// Template: 割点 (Articulation Points — Tarjan)
// Description: 割点 (Articulation Points — Tarjan)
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


vector<int> articulation_points(const vector<vector<int>> &g, int n) {
  vector<int> dfn(n + 1), low(n + 1), cut(n + 1); int timer = 0;
  auto dfs = [&](auto &self, int u, int fa) -> void {
    dfn[u] = low[u] = ++timer; int child = 0;
    for (int v : g[u]) { if (v == fa) continue;
      if (!dfn[v]) { self(self, v, u); low[u] = min(low[u], low[v]);
        if (low[v] >= dfn[u] && fa) cut[u] = 1; child++;
      } else low[u] = min(low[u], dfn[v]);
    }
    if (!fa && child > 1) cut[u] = 1;
  };
  for (int i = 1; i <= n; i++) if (!dfn[i]) dfs(dfs, i, 0);
  vector<int> res; for (int i = 1; i <= n; i++) if (cut[i]) res.push_back(i);
  return res;
}
