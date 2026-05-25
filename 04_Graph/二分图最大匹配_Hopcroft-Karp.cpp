// 二分图最大匹配 (Hopcroft-Karp)
// Category: 图论 (Graph Theory)

struct BipartiteGraph {
  int n, m, base;
  vector<int> matched, dist;
  vector<vector<int>> g;

  BipartiteGraph(int n, int m, int base = 1) : n(n), m(m), base(base) {
    g.resize(n + m + base);
    matched.assign(n + m + base, -1);
    dist.resize(n + m + base);
  }

  void add_edge(int u, int v) { g[u].push_back(v + n); }

  int match() {
    auto bfs = [&]() {
      queue<int> q;
      for (int u = base; u < base + n; u++) {
        if (matched[u] == -1) {
          dist[u] = 0;
          q.push(u);
        } else {
          dist[u] = -1;
        }
      }
      bool found = false;
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) {
          int nxt = matched[v];
          if (nxt == -1) {
            found = true;
          } else if (dist[nxt] == -1) {
            dist[nxt] = dist[u] + 1;
            q.push(nxt);
          }
        }
      }
      return found;
    };

    auto dfs = [&](auto &self, int u) -> bool {
      for (int v : g[u]) {
        int nxt = matched[v];
        if (nxt == -1 || (dist[nxt] == dist[u] + 1 && self(self, nxt))) {
          matched[u] = v;
          matched[v] = u;
          return true;
        }
      }
      dist[u] = -1;
      return false;
    };

    int res = 0;
    while (bfs()) {
      for (int u = base; u < base + n; u++) {
        if (matched[u] == -1) res += dfs(dfs, u);
      }
    }
    return res;
  }
};
