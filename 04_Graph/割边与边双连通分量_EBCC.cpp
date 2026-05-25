// 割边与边双连通分量 (EBCC)
// Category: 图论 (Graph Theory)

struct EBCC {
  int n, cnt = 0;
  vector<vector<int>> g;
  vector<int> dfn, low, belong;
  vector<pair<int, int>> bridges;
  int timer = 0;

  EBCC(const vector<vector<int>> &g_) : n(g_.size() - 1), g(g_) {
    dfn.assign(n + 1, 0);
    low.resize(n + 1);
    belong.assign(n + 1, 0);
  }

  void dfs(int u, int pre_eid) {
    dfn[u] = low[u] = ++timer;
    for (auto [v, eid] : g_edges(u)) {
      if (!dfn[v]) {
        dfs(v, eid);
        low[u] = min(low[u], low[v]);
        if (low[v] > dfn[u]) bridges.emplace_back(u, v);
      } else if (eid != pre_eid) {
        low[u] = min(low[u], dfn[v]);
      }
    }
  }

  tuple<int, vector<pair<int, int>>, vector<int>> work() {
    for (int i = 1; i <= n; i++)
      if (!dfn[i]) dfs(i, -1);
    vector<bool> vis(n + 1, false);
    auto dfs2 = [&](auto &self, int u) -> void {
      belong[u] = cnt;
      vis[u] = true;
      for (auto [v, eid] : g_edges(u)) {
        if (!vis[v]) {
          bool is_bridge = (low[v] > dfn[u] || low[u] > dfn[v]);
          if (!is_bridge) self(self, v);
        }
      }
    };
    for (int i = 1; i <= n; i++) {
      if (!vis[i]) {
        cnt++;
        dfs2(dfs2, i);
      }
    }
    return {cnt, bridges, belong};
  }

  // Helper: enumerate edges with ids for bridge detection
  vector<pair<int, int>> g_edges(int u) {
    vector<pair<int, int>> res;
    int eid = 0;
    for (int v : g[u]) res.emplace_back(v, eid++);
    return res;
  }
};
