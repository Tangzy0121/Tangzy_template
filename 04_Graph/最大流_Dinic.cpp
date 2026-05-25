// ============================================================
// Category: 图论 (Graph Theory)
// Template: 最大流 (Dinic)
// Description: 最大流 (Dinic)
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


template<typename T>
struct MaxFlow {
  struct Edge { int to; T cap; };

  int n;
  vector<Edge> e;
  vector<vector<int>> g;
  vector<int> cur, h;

  MaxFlow(int n) : n(n), g(n + 1) {}

  int add_edge(int u, int v, T cap, bool bidir = false) {
    g[u].push_back(e.size());
    e.push_back({v, cap});
    g[v].push_back(e.size());
    e.push_back({u, bidir ? cap : 0});
    return (int)e.size() - 2;
  }

  bool bfs(int s, int t) {
    h.assign(n + 1, -1);
    queue<int> q;
    h[s] = 0;
    q.push(s);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int i : g[u]) {
        auto [v, cap] = e[i];
        if (cap > 0 && h[v] == -1) {
          h[v] = h[u] + 1;
          q.push(v);
        }
      }
    }
    return h[t] != -1;
  }

  T dfs(int u, int t, T f) {
    if (u == t) return f;
    T r = f;
    for (int &i = cur[u]; i < (int)g[u].size(); i++) {
      int j = g[u][i];
      auto [v, cap] = e[j];
      if (cap > 0 && h[v] == h[u] + 1) {
        T pushed = dfs(v, t, min(r, cap));
        e[j].cap -= pushed;
        e[j ^ 1].cap += pushed;
        r -= pushed;
        if (r == 0) break;
      }
    }
    return f - r;
  }

  T maxFlow(int s, int t) {
    T flow = 0;
    while (bfs(s, t)) {
      cur.assign(n + 1, 0);
      flow += dfs(s, t, numeric_limits<T>::max());
    }
    return flow;
  }

  vector<tuple<int, int, T, T>> edges() {
    vector<tuple<int, int, T, T>> res;
    for (int i = 0; i < int(e.size()); i += 2) {
      res.emplace_back(
        g[i ^ 1].empty() ? 0 : e[i ^ 1].to,
        e[i].to, e[i ^ 1].cap, e[i].cap + e[i ^ 1].cap);
    }
    return res;
  }
};
