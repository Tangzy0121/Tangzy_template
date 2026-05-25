// ============================================================
// Category: 图论 (Graph Theory)
// Template: 费用流 (MinCostMaxFlow)
// Description: 费用流 (MinCostMaxFlow)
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
struct MCMF {
  struct Edge { int to; T cap, cost; };

  int n;
  vector<Edge> e;
  vector<vector<int>> g;
  vector<T> dist;
  vector<int> pre, pe;
  vector<bool> inq;

  MCMF(int n) : n(n), g(n + 1) {}

  void add_edge(int u, int v, T cap, T cost) {
    g[u].push_back(e.size());
    e.push_back({v, cap, cost});
    g[v].push_back(e.size());
    e.push_back({u, 0, -cost});
  }

  bool spfa(int s, int t) {
    dist.assign(n + 1, numeric_limits<T>::max() / 2);
    inq.assign(n + 1, false);
    pre.assign(n + 1, -1);
    pe.assign(n + 1, -1);
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    inq[s] = true;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      inq[u] = false;
      for (int i : g[u]) {
        auto [v, cap, cost] = e[i];
        if (cap > 0 && dist[v] > dist[u] + cost) {
          dist[v] = dist[u] + cost;
          pre[v] = u;
          pe[v] = i;
          if (!inq[v]) {
            q.push(v);
            inq[v] = true;
          }
        }
      }
    }
    return dist[t] != numeric_limits<T>::max() / 2;
  }

  pair<T, T> flow(int s, int t) {
    T flow = 0, cost = 0;
    while (spfa(s, t)) {
      T aug = numeric_limits<T>::max();
      for (int v = t; v != s; v = pre[v])
        aug = min(aug, e[pe[v]].cap);
      for (int v = t; v != s; v = pre[v]) {
        e[pe[v]].cap -= aug;
        e[pe[v] ^ 1].cap += aug;
        cost += aug * e[pe[v]].cost;
      }
      flow += aug;
    }
    return {flow, cost};
  }
};
