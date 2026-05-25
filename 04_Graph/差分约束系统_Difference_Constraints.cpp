// ============================================================
// Category: 图论 (Graph Theory)
// Template: 差分约束系统 (Difference Constraints)
// Description: 差分约束系统 (Difference Constraints)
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
struct DiffConstraints {
  int n;
  vector<vector<pair<int, T>>> g;

  DiffConstraints(int n) : n(n), g(n + 1) {}

  // x[v] - x[u] <= w
  void addLe(int u, int v, T w) { g[u].emplace_back(v, w); }

  // x[v] - x[u] >= w  ->  x[u] - x[v] <= -w
  void addGe(int u, int v, T w) { g[v].emplace_back(u, -w); }

  // x[v] - x[u] == w  ->  <= w && >= w
  void addEq(int u, int v, T w) { addLe(u, v, w); addLe(v, u, -w); }

  pair<bool, vector<T>> solve() {
    int S = n;
    for (int i = 0; i < n; i++) g[S].emplace_back(i, 0);

    vector<T> dist(n + 1, numeric_limits<T>::min() / 2);
    vector<int> cnt(n + 1, 0), inq(n + 1, 0);
    queue<int> q;
    dist[S] = 0; q.push(S); inq[S] = 1;

    while (!q.empty()) {
      int u = q.front(); q.pop(); inq[u] = 0;
      for (auto [v, w] : g[u]) {
        if (dist[v] < dist[u] + w) {
          dist[v] = dist[u] + w;
          cnt[v] = cnt[u] + 1;
          if (cnt[v] > n) return {false, {}};
          if (!inq[v]) { q.push(v); inq[v] = 1; }
        }
      }
    }
    dist.resize(n);
    return {true, dist};
  }
};
