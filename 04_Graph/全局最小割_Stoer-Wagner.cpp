// ============================================================
// Category: 图论 (Graph Theory)
// Template: 全局最小割 (Stoer-Wagner)
// Description: 全局最小割 (Stoer-Wagner)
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
struct StoerWagner {
  int n;
  vector<vector<T>> g;

  StoerWagner(int n) : n(n), g(n, vector<T>(n, 0)) {}

  void addEdge(int u, int v, T w) {
    g[u][v] += w;
    g[v][u] += w;
  }

  T minCut() {
    vector<int> used(n, 0);
    vector<T> w(n);
    T ans = numeric_limits<T>::max();

    for (int phase = n; phase > 1; phase--) {
      fill(w.begin(), w.end(), 0);
      int prev = -1, last = -1;
      for (int i = 0; i < phase; i++) {
        int sel = -1;
        for (int j = 0; j < n; j++) {
          if (!used[j] && (sel == -1 || w[j] > w[sel])) sel = j;
        }
        prev = last; last = sel;
        if (i == phase - 1) {
          ans = min(ans, w[last]);
          used[last] = 1;
          for (int j = 0; j < n; j++) {
            g[prev][j] += g[last][j];
            g[j][prev] = g[prev][j];
          }
        } else {
          used[sel] = 1;
          for (int j = 0; j < n; j++) w[j] += g[sel][j];
        }
      }
    }
    return ans;
  }
};
