// 虚树 (Virtual Tree)
// Category: 图论 (Graph Theory)

// 前提: 已有 LCA 类和 in[], out[] 时间戳
vector<vector<int>> build_virtual_tree(const vector<int> &key, const LCA &lca) {
  vector<int> nodes = key;
  sort(nodes.begin(), nodes.end(), [&](int a, int b) { return lca.in[a] < lca.in[b]; });
  for (int i = 0; i + 1 < (int)key.size(); i++)
  nodes.push_back(lca.lca(key[i], key[i + 1]));
  sort(nodes.begin(), nodes.end(), [&](int a, int b) { return lca.in[a] < lca.in[b]; });
  nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
  vector<vector<int>> vt(nodes.size() + 1); // 需映射回原编号
  vector<int> stk;
  for (int u : nodes) {
    while (!stk.empty() && !(lca.in[stk.back()] <= lca.in[u] && lca.in[u] <= lca.out[stk.back()]))
    stk.pop_back();
    if (!stk.empty()) {
      vt[stk.back()].push_back(u);
      vt[u].push_back(stk.back());
    }
    stk.push_back(u);
  }
  return vt;
}
