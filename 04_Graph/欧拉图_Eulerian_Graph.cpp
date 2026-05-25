// ============================================================
// Category: 图论 (Graph Theory)
// Template: 欧拉图 (Eulerian Graph)
// Description: 欧拉图 (Eulerian Graph)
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


template<bool directed = true>
struct EulerianGraph {
  int n, base, m = 0; vector<vector<pair<int, int>>> g;
  vector<int> in, out; vector<char> used;
  EulerianGraph(int n = 0, int base = 1) { init(n, base); }
  void init(int n_, int base_ = 1) {
    n = n_; base = base_; m = 0; g.assign(n + base, {});
    in.assign(n + base, 0); out.assign(n + base, 0);
  }
  int add_edge(int u, int v) {
    g[u].emplace_back(v, m); out[u]++; in[v]++;
    if constexpr (!directed) g[v].emplace_back(u, m);
    return m++;
  }
  tuple<bool, vector<int>, vector<int>> get(int start = -1, bool lex = true, bool circuit = false) {
    int plus = 0, minus = 0, must_start = -1, smallest_active = -1;
    for (int u = base + n - 1; u >= base; u--) {
      if ((in[u] || out[u])) smallest_active = u;
      if constexpr (directed) {
        if (out[u] - in[u] == 1) {
          plus++;
          must_start = u;
        }
        else if (out[u] - in[u] == -1) minus++;
        else if (out[u] - in[u] != 0) return {false, {}, {}};
      }
      else {
        if ((in[u] + out[u]) & 1) {
          plus++;
          must_start = u;
        }
      }
    }
    if constexpr (directed) {
      if (!((plus == 0 && minus == 0) || (plus == 1 && minus == 1))) return {false, {}, {}};
      if (circuit && !(plus == 0 && minus == 0)) return {false, {}, {}};
      if (start == -1) start = (plus == 1) ? must_start : smallest_active;
      else if (plus == 1 && start != must_start) return {false, {}, {}};
    }
    else {
      if (plus != 0 && plus != 2) return {false, {}, {}};
      if (circuit && plus != 0) return {false, {}, {}};
      if (start == -1) start = (plus == 2) ? must_start : smallest_active;
      else if (plus == 2 && !((in[start] + out[start]) & 1)) return {false, {}, {}};
    }
    if (lex) for (auto& adj : g) sort(adj.begin(), adj.end());
    vector<int> vertices, edges, cur(g.size());
    if constexpr (!directed) used.assign(m, 0);
    auto hierholzer = [&](auto &self, int u, int prev_eid) -> void {
      for (int &i = cur[u]; i < (int)g[u].size();) {
        auto [v, eid] = g[u][i++];
        if constexpr (!directed) {
          if (used[eid]) continue;
          used[eid] = 1;
        }
        self(self, v, eid);
      }
      vertices.push_back(u);
      if (prev_eid != -1) edges.push_back(prev_eid);
    };
    hierholzer(hierholzer, start, -1);
    if ((int)edges.size() != m) return {false, {}, {}};
    reverse(vertices.begin(), vertices.end());
    reverse(edges.begin(), edges.end());
    return {true, vertices, edges};
  }
};
