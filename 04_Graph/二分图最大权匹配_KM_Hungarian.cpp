// ============================================================
// Category: 图论 (Graph Theory)
// Template: 二分图最大权匹配 (KM / Hungarian)
// Description: 二分图最大权匹配 (KM / Hungarian)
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
struct MaxAssignment {
  int n; vector<vector<T>> w;
  vector<T> lx, ly, slack; vector<int> match, pre;
  vector<bool> visx, visy;
  MaxAssignment(int n_) : n(n_), w(n + 1, vector<T>(n + 1, 0)) {}
  void add_edge(int u, int v, T weight) { w[u][v] = weight; }
  void bfs(int y) {
    vector<int> que(n * 2); int l = 0, r = 0; que[r++] = y;
    while (true) {
      while (l < r) {
        int v = que[l++];
        for (int u = 1; u <= n; u++) {
          T diff = lx[u] + ly[v] - w[u][v];
          if (!visy[u] && slack[u] >= diff) {
            pre[u] = v;
            if (diff) slack[u] = diff;
            else if (!check(u)) return;
          }
        }
      }
      T d = numeric_limits<T>::max();
      for (int u = 1; u <= n; u++) if (!visy[u]) d = min(d, slack[u]);
      for (int i = 1; i <= n; i++) {
        if (visx[i]) lx[i] -= d;
        if (visy[i]) ly[i] += d; else slack[i] -= d;
      }
      for (int u = 1; u <= n; u++) if (!visy[u] && slack[u] == 0 && !check(u)) return;
    }
  }
  bool check(int u) {
    visy[u] = true; if (match[u]) {
      bfs(match[u]);
      return false;
    }
    while (u) {
      match[u] = pre[u];
      swap(u, match[pre[u]]);
    }
    return true;
  }
  pair<T, vector<int>> solve() {
    lx.assign(n + 1, 0); ly.assign(n + 1, 0); match.assign(n + 1, 0);
    for (int u = 1; u <= n; u++) for (int v = 1; v <= n; v++) lx[u] = max(lx[u], w[u][v]);
    for (int i = 1; i <= n; i++) {
      slack.assign(n + 1, numeric_limits<T>::max());
      visx.assign(n + 1, false); visy.assign(n + 1, false);
      pre.assign(n + 1, 0); bfs(i);
    }
    T total = 0; vector<int> res(n + 1);
    for (int u = 1; u <= n; u++) {
      total += w[u][match[u]];
      res[u] = match[u];
    }
    return {total, res};
  }
};
