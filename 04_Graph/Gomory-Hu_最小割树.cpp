// Gomory-Hu 树 (最小割树)
// 构建一棵树使得任意两点的最小割 = 树上路径最小边权
// 依赖: 最大流_Dinic (需要 MaxFlow 类)
// 时间复杂度: O(V) 次最大流
// Category: 04_Graph

struct GomoryHu {
  int n;
  vector<tuple<int, int, int>> tree; // {u, v, cut_weight}
  // 需要传入一个已建好的 MaxFlow 图副本函数
  // build(g) g = 初始图 (2n+2 个节点供内部使用)
  template<typename FlowGraph>
  GomoryHu(FlowGraph g, int n_) : n(n_) {
    vector<int> par(n);
    for (int i = 1; i < n; i++) {
      auto tmp = g;
      int flow = tmp.maxFlow(i, par[i]);
      tree.emplace_back(i, par[i], flow);
      // 基于 min-cut 划分递归: 这里给出简化版本
      // 完整版本需要 BFS 残量网络确定割集
      vector<int> vis(n);
      function<void(int)> dfs = [&](int u) {
        vis[u] = 1;
        for (auto &e : tmp.g[u]) if (e.cap > e.flow) // 残量边
          if (!vis[e.to]) dfs(e.to);
      };
      dfs(i);
      for (int j = i + 1; j < n; j++)
        if (vis[j] && par[j] == par[i]) par[j] = i;
    }
  }
  // 查询最小割: 树上倍增求路径最小值 (需要 LCA)
};
