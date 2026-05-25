// ISAP 最大流 (Improved Shortest Augmenting Path)
// 比 Dinic 常数更小, 适合稠密图
// Category: 04_Graph

using i64 = long long;

struct ISAP {
  struct Edge { int to, rev; i64 cap; };
  int n, s, t;
  vector<vector<Edge>> g;
  vector<int> dep, gap, cur;

  ISAP(int n_) : n(n_), g(n + 1), dep(n + 1), gap(n + 2), cur(n + 1) {}
  void add_edge(int u, int v, i64 cap) {
    g[u].push_back({v, (int)g[v].size(), cap});
    g[v].push_back({u, (int)g[u].size() - 1, 0});
  }
  void bfs() {
    fill(dep.begin(), dep.end(), n);
    fill(gap.begin(), gap.end(), 0);
    queue<int> q; q.push(t); dep[t] = 0;
    while (!q.empty()) {
      int u = q.front(); q.pop();
      gap[dep[u]]++;
      for (auto &e : g[u]) {
        int v = e.to;
        if (dep[v] == n && g[e.to][e.rev].cap > 0) {
          dep[v] = dep[u] + 1;
          q.push(v);
        }
      }
    }
  }
  i64 dfs(int u, i64 flow) {
    if (u == t) return flow;
    i64 used = 0;
    for (int &i = cur[u]; i < (int)g[u].size(); i++) {
      auto &e = g[u][i];
      if (e.cap > 0 && dep[u] == dep[e.to] + 1) {
        i64 f = dfs(e.to, min(flow - used, e.cap));
        e.cap -= f; g[e.to][e.rev].cap += f;
        used += f;
        if (used == flow) return used;
      }
    }
    if (--gap[dep[u]] == 0) dep[s] = n;
    gap[++dep[u]]++;
    return used;
  }
  i64 maxFlow(int s_, int t_) {
    s = s_; t = t_; bfs();
    i64 flow = 0;
    while (dep[s] < n) {
      fill(cur.begin(), cur.end(), 0);
      flow += dfs(s, 1e18);
    }
    return flow;
  }
};
