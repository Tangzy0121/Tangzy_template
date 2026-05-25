// ============================================================
// Category: 图论 (Graph Theory)
// Template: 基环树 (Pseudo Forest)
// Description: n 点 n 边的连通图, 找环 + 处理环外树。拓扑排序依次删叶子得到环, 或 DFS 找环。 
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


// 拓扑排序找环: 删掉所有度为 1 的点(叶子), 剩余即为环
vector<int> find_cycle(const vector<vector<int>> &g, int n) {
  vector<int> deg(n + 1); queue<int> q;
  for (int u = 1; u <= n; u++) {
    deg[u] = g[u].size();
    if (deg[u] == 1) q.push(u);
  }
  while (!q.empty()) {
      int u = q.front();
      q.pop();
    for (int v : g[u]) if (--deg[v] == 1) q.push(v);
  }
  vector<int> cycle;
  for (int i = 1; i <= n; i++) if (deg[i] > 1) cycle.push_back(i);
  return cycle; // 环上的点, 按原图邻接顺序
}
