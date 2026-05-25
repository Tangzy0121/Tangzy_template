// 拓扑排序 (Topological Sort)
// Category: 图论 (Graph Theory)

// BFS (Kahn) 版
vector<int> topo_sort(const vector<vector<int>> &g) {
  int n = g.size() - 1; vector<int> in(n + 1), order;
  for (int u = 1; u <= n; u++) for (int v : g[u]) in[v]++;
  queue<int> q;
  for (int i = 1; i <= n; i++) if (!in[i]) q.push(i);
  while (!q.empty()) {
      int u = q.front();
      q.pop(); order.push_back(u);
    for (int v : g[u]) if (--in[v] == 0) q.push(v);
  }
  if ((int)order.size() != n) order.clear(); // 有环
  return order;
}
// DFS 版: 记录 vis 和 finished, 有回边则存在环
