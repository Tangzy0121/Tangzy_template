// 树的重心 (Centroid)
// Category: 图论 (Graph Theory)

int centroid(const vector<vector<int>> &g, int n, int u = 1) {
  vector<int> sz(n + 1);
  int cent = 0;
  auto dfs = [&](auto &self, int u, int fa) -> void {
    sz[u] = 1; int max_sub = 0;
    for (int v : g[u]) if (v != fa) {
      self(self, v, u); sz[u] += sz[v]; max_sub = max(max_sub, sz[v]);
    }
    max_sub = max(max_sub, n - sz[u]);
    if (max_sub <= n / 2) cent = u;
  };
  dfs(dfs, u, 0);
  return cent;
}
