// ============================================================
// Category: 图论 (Graph Theory)
// Template: 树的直径 (Tree Diameter)
// Description: 两次 BFS/DFS O(n): 任选一点找最远点 u, 再从 u 找最远点 v, u-v 即为直径。 带权树：树形 DP, 维护每个节点向下的最长和次长路径。 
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


// 两次 BFS (仅适用于边权非负)
pair<int, int> diameter(const vector<vector<int>> &g) {
  int n = g.size() - 1;
  auto bfs = [&](int s) { vector<int> d(n+1, -1); queue<int> q;
    d[s] = 0; q.push(s); int far = s;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      if (d[u] > d[far]) far = u;
      for (int v : g[u]) if (d[v] == -1) {
        d[v] = d[u] + 1;
        q.push(v);
      }
    }
    return pair(far, d[far]);
  };
  auto [u, _] = bfs(1);
  auto [v, len] = bfs(u);
  return {u, v}; // len = 直径长度
}

// 树形 DP (支持负权边)
template<typename T>
T diameter_dp(const vector<vector<pair<int, T>>> &g, int u, int fa, T &ans) {
  T max1 = 0, max2 = 0;
  for (auto [v, w] : g[u]) if (v != fa) {
    T d = diameter_dp(g, v, u, ans) + w;
    if (d > max1) {
      max2 = max1;
      max1 = d;
    }
    else if (d > max2) max2 = d;
  }
  ans = max(ans, max1 + max2);
  return max1;
}
