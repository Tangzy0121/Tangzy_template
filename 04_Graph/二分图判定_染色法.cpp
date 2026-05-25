// 二分图判定 (染色法)
// Category: 图论 (Graph Theory)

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
