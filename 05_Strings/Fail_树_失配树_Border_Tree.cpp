// ============================================================
// Category: 字符串 (Strings)
// Template: Fail 树 / 失配树 (Border Tree)
// Description: Fail 树 / 失配树 (Border Tree)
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


struct FailTree {
  int n;
  vector<int> dep;
  vector<vector<int>> pa;
  FailTree(const string &s) {
    auto pi = prefix_function(s);
    n = s.size() + 1;
    int lg = __lg(n) + 1;
    dep.assign(n, 0);
    pa.assign(lg, vector<int>(n, 0));
    for (int i = 0; i < n - 1; i++) {
      pa[0][i + 1] = pi[i];
      dep[i + 1] = dep[pi[i]] + 1;
    }
    for (int j = 1; j < lg; j++)
      for (int i = 1; i < n; i++)
        pa[j][i] = pa[j - 1][pa[j - 1][i]];
  }
  int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int j = 0; d; j++, d >>= 1)
      if (d & 1) u = pa[j][u];
    if (u == v) return u;
    for (int j = __lg(dep[u]); j >= 0; j--)
      if (pa[j][u] != pa[j][v])
        u = pa[j][u], v = pa[j][v];
    return pa[0][u];
  }
  // s[:u] 和 s[:v] 的最长公共真 border
  int longestCommonBorder(int u, int v) {
    int w = lca(u, v);
    return (w == u || w == v) ? pa[0][w] : w;
  }
};
