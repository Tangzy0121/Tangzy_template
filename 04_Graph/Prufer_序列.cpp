// ============================================================
// Category: 图论 (Graph Theory)
// Template: Prufer 序列
// Description: Prufer 序列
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


vector<int> tree_to_prufer(const vector<vector<int>> &g) {
  int n = g.size() - 1; vector<int> deg(n + 1), prufer(n - 2);
  priority_queue<int, vector<int>, greater<int>> leaf;
  for (int u = 1; u <= n; u++) {
    deg[u] = g[u].size();
    if (deg[u] == 1) leaf.push(u);
  }
  for (int i = 0; i < n - 2; i++) {
    int u = leaf.top(); leaf.pop();
    int fa = 0; for (int v : g[u]) if (deg[v] > 0) {
      fa = v;
      break;
    }
    prufer[i] = fa; deg[u]--; deg[fa]--;
    if (deg[fa] == 1) leaf.push(fa);
  }
  return prufer;
}
// 逆: 统计每个数出现次数 +1 得到度数, 贪心选最小度数的叶子连边
