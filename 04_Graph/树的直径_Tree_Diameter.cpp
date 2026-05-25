// 树的直径 (Tree Diameter)
// Category: 图论 (Graph Theory)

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
