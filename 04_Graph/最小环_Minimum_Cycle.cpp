// ============================================================
// Category: 图论 (Graph Theory)
// Template: 最小环 (Minimum Cycle)
// Description: 无向无权图 O(nm) BFS 求最短环，每点做根跑 BFS，遇非父节点即可成环。 也可用 Floyd O(n^3) 求有向/带权图最小环。 测试题：LC2608 CF1325E 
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


int shortestCycleBFS(int n, const vector<vector<int>> &g) {
  const int INF = 1e9; int ans = INF;
  for (int st = 0; st < n; st++) {
    vector<int> dis(n, -1), fa(n, -1);
    dis[st] = 0; queue<int> q; q.push(st);
    while (!q.empty()) {
      int v = q.front(); q.pop();
      for (int w : g[v]) {
        if (dis[w] == -1) { dis[w] = dis[v] + 1; fa[w] = v; q.push(w); }
        else if (w != fa[v]) ans = min(ans, dis[v] + dis[w] + 1);
      }
    }
  }
  return ans;
}
