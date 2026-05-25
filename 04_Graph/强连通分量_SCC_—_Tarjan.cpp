// 强连通分量 (SCC — Tarjan)
// Category: 图论 (Graph Theory)

struct SCC {
  int n, cnt = 0;
  vector<vector<int>> g, dag;
  vector<int> dfn, low, belong, stk;
  vector<bool> in_stk;
  int timer = 0;

  SCC(const vector<vector<int>> &g_) : n(g_.size() - 1), g(g_) {
    dfn.assign(n + 1, 0);
    low.resize(n + 1);
    belong.assign(n + 1, 0);
    in_stk.assign(n + 1, false);
    stk.reserve(n);
  }

  void dfs(int u) {
    dfn[u] = low[u] = ++timer;
    stk.push_back(u);
    in_stk[u] = true;
    for (int v : g[u]) {
      if (!dfn[v]) {
        dfs(v);
        low[u] = min(low[u], low[v]);
      } else if (in_stk[v]) {
        low[u] = min(low[u], dfn[v]);
      }
    }
    if (dfn[u] == low[u]) {
      cnt++;
      int v;
      do {
        v = stk.back();
        stk.pop_back();
        in_stk[v] = false;
        belong[v] = cnt;
      } while (v != u);
    }
  }

  pair<int, vector<int>> work() {
    for (int i = 1; i <= n; i++)
      if (!dfn[i]) dfs(i);
    return {cnt, belong};
  }

  vector<vector<int>> build_dag() {
    dag.assign(cnt + 1, {});
    for (int u = 1; u <= n; u++)
      for (int v : g[u])
        if (belong[u] != belong[v])
          dag[belong[u]].push_back(belong[v]);
    for (int i = 1; i <= cnt; i++) {
      sort(dag[i].begin(), dag[i].end());
      dag[i].erase(unique(dag[i].begin(), dag[i].end()), dag[i].end());
    }
    return dag;
  }
};
