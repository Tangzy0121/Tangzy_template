// 三元环 & 四元环计数 (3-cycle & 4-cycle counting)
// O(m sqrt(m)) 定向法: 度数小的点指向度数大的点
// Category: 04_Graph

using i64 = long long;

// 三元环计数 (无向图)
i64 count_3_cycles(int n, const vector<pair<int, int>> &edges) {
  vector<vector<int>> g(n + 1);
  vector<int> deg(n + 1);
  for (auto [u, v] : edges) deg[u]++, deg[v]++;
  // 定向: deg[u] < deg[v] 或 (deg[u]==deg[v] && u < v)
  for (auto [u, v] : edges) {
    if (tie(deg[u], u) > tie(deg[v], v)) swap(u, v);
    g[u].push_back(v); // u → v
  }
  i64 ans = 0;
  vector<int> vis(n + 1);
  for (int u = 1; u <= n; u++) {
    for (int v : g[u]) vis[v] = u;
    for (int v : g[u]) for (int w : g[v])
      if (vis[w] == u) ans++;
  }
  return ans;
}

// 四元环计数 (无向图)
i64 count_4_cycles(int n, const vector<pair<int, int>> &edges) {
  vector<vector<int>> g(n + 1);
  vector<int> deg(n + 1);
  for (auto [u, v] : edges) deg[u]++, deg[v]++;
  for (auto [u, v] : edges) {
    if (tie(deg[u], u) > tie(deg[v], v)) swap(u, v);
    g[u].push_back(v);
  }
  i64 ans = 0;
  vector<int> cnt(n + 1);
  for (int u = 1; u <= n; u++) {
    for (int v : g[u]) for (int w : g[v])
      ans += cnt[w]++;
    for (int v : g[u]) for (int w : g[v]) cnt[w] = 0;
  }
  return ans;
}
