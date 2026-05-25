// ============================================================
// Category: 图论 (Graph Theory)
// Template: 最大团 (Bron-Kerbosch)
// Description: 最大团 (Bron-Kerbosch)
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


struct MaxClique {
  int n;
  vector<vector<int>> g;
  vector<int> best;

  MaxClique(int n) : n(n), g(n) {}

  void addEdge(int u, int v) {
    g[u].push_back(v); g[v].push_back(u);
  }

  void bk(vector<int>& R, vector<int>& P, vector<int>& X) {
    if (P.empty() && X.empty()) {
      if (R.size() > best.size()) best = R;
      return;
    }
    if (R.size() + P.size() <= best.size()) return;

    vector<int> uni = P;
    uni.insert(uni.end(), X.begin(), X.end());
    int u = uni[0], maxDeg = 0;
    for (int v : uni) {
      int deg = 0;
      for (int w : P) if (find(g[v].begin(), g[v].end(), w) != g[v].end()) deg++;
      if (deg > maxDeg) { maxDeg = deg; u = v; }
    }

    vector<int> candidates;
    for (int v : P) {
      if (find(g[u].begin(), g[u].end(), v) == g[u].end()) candidates.push_back(v);
    }

    for (int v : candidates) {
      R.push_back(v);
      vector<int> newP, newX;
      for (int w : P) if (find(g[v].begin(), g[v].end(), w) != g[v].end()) newP.push_back(w);
      for (int w : X) if (find(g[v].begin(), g[v].end(), w) != g[v].end()) newX.push_back(w);
      bk(R, newP, newX);
      R.pop_back();
      P.erase(find(P.begin(), P.end(), v));
      X.push_back(v);
    }
  }

  vector<int> solve() {
    best.clear();
    vector<int> R, P(n), X;
    iota(P.begin(), P.end(), 0);
    bk(R, P, X);
    return best;
  }
};
