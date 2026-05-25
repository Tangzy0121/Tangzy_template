// 基环树 (Pseudo Forest)
// Category: 图论 (Graph Theory)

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
