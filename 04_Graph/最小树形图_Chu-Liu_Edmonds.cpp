// 最小树形图 — 朱刘算法 (Chu-Liu / Edmonds)
// 有向图以 root 为根的最小生成树 (最小外向树)
// O(n*m) 可优化到 O(m log n) (用可并堆)
// Category: 04_Graph

using i64 = long long;

struct ChuLiu {
  int n;
  struct Edge { int u, v; i64 w; };
  vector<Edge> edges;

  ChuLiu(int n_) : n(n_) {}
  void add_edge(int u, int v, i64 w) { edges.push_back({u, v, w}); }

  i64 solve(int root) {
    const i64 INF = 1e18;
    vector<i64> in(n);
    vector<int> pre(n), id(n), vis(n);
    i64 ans = 0;
    int nn = n;
    while (true) {
      fill(in.begin(), in.end(), INF);
      for (auto &e : edges) {
        if (e.u != e.v && e.w < in[e.v]) {
          in[e.v] = e.w;
          pre[e.v] = e.u;
        }
      }
      for (int i = 0; i < nn; i++)
        if (i != root && in[i] == INF) return -1; // 无解
      int cnt = 0;
      fill(id.begin(), id.end(), -1);
      fill(vis.begin(), vis.end(), -1);
      in[root] = 0;
      for (int i = 0; i < nn; i++) {
        ans += in[i];
        int v = i;
        while (vis[v] != i && id[v] == -1 && v != root) {
          vis[v] = i;
          v = pre[v];
        }
        if (v != root && id[v] == -1) {
          for (int u = pre[v]; u != v; u = pre[u])
            id[u] = cnt;
          id[v] = cnt++;
        }
      }
      if (cnt == 0) break;
      for (int i = 0; i < nn; i++)
        if (id[i] == -1) id[i] = cnt++;
      for (auto &e : edges) {
        int v = id[e.v];
        e.u = id[e.u]; e.v = v;
        if (e.u != e.v) e.w -= in[e.v];
      }
      root = id[root]; nn = cnt;
    }
    return ans;
  }
};
