// Prufer 序列
// 树与 Prufer 序列的双向转换 (n 个节点的树对应长度为 n-2 的序列)
// Category: 图论 (Graph Theory)

// 树 → Prufer (O(n log n))
vector<int> tree_to_prufer(const vector<vector<int>> &g) {
  int n = g.size() - 1;
  vector<int> deg(n + 1), prufer(n - 2);
  priority_queue<int, vector<int>, greater<int>> leaf;
  for (int u = 1; u <= n; u++) {
    deg[u] = g[u].size();
    if (deg[u] == 1) leaf.push(u);
  }
  for (int i = 0; i < n - 2; i++) {
    int u = leaf.top(); leaf.pop();
    int fa = 0;
    for (int v : g[u]) if (deg[v] > 0) { fa = v; break; }
    prufer[i] = fa; deg[u]--; deg[fa]--;
    if (deg[fa] == 1) leaf.push(fa);
  }
  return prufer;
}

// Prufer → 树 (O(n log n))
vector<vector<int>> prufer_to_tree(const vector<int> &prufer) {
  int n = prufer.size() + 2;
  vector<int> deg(n + 1, 1);
  for (int x : prufer) deg[x]++;
  priority_queue<int, vector<int>, greater<int>> leaf;
  for (int u = 1; u <= n; u++)
    if (deg[u] == 1) leaf.push(u);
  vector<vector<int>> g(n + 1);
  for (int x : prufer) {
    int u = leaf.top(); leaf.pop();
    g[u].push_back(x); g[x].push_back(u);
    if (--deg[x] == 1) leaf.push(x);
  }
  int u = leaf.top(); leaf.pop();
  int v = leaf.top();
  g[u].push_back(v); g[v].push_back(u);
  return g;
}
