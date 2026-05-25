// 树上差分 (Tree Difference)
// 点差分: d[u]++, d[v]++, d[lca]--, d[fa[lca]]--
// 边差分: d[u]++, d[v]++, d[lca]-=2  (连向父节点的边)
// 最后 dfs 自底向上求和得到每个点/边的覆盖次数
// Category: 04_Graph

// 路径加 1 → 点被覆盖次数 (点权)
// 先做 LCA 预处理, 然后:
void point_diff(int u, int v, int lca, vector<int> &d) {
  d[u]++; d[v]++; d[lca]--; d[lca]--; // fa[lca] 减 (如果 lca != root)
  // 正确写法:
  d[u]++; d[v]++; d[lca]--; d[fa[lca]]--; // 需要 fa 数组
}

// 边差分: 每条边的权记在较深的端点 (dep 大者)
void edge_diff(int u, int v, int lca, vector<int> &d) {
  d[u]++; d[v]++; d[lca] -= 2;
}

// 最后 dfs 自底向上求和:
void dfs_sum(int u, int fa, vector<int> &d, const vector<vector<int>> &g) {
  for (int v : g[u]) if (v != fa) {
    dfs_sum(v, u, d, g);
    d[u] += d[v];
  }
  // d[u] 现在是点 u 的真实值
}
