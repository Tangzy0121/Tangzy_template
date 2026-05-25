// ============================================================
// Category: 图论 (Graph Theory)
// Template: 有上下界网络流 (Bounded Flow)
// Description: 有上下界网络流 (Bounded Flow)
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
struct BoundedFlow {
  int n, S, T, SS, TT;
  MaxFlow<T> mf;
  vector<T> demand;
  bool ok;

  BoundedFlow(int n, int S, int T) : n(n), S(S), T(T) {
    SS = n; TT = n + 1;
    mf = MaxFlow<T>(n + 2);
    demand.assign(n, 0);
    ok = false;
  }

  void addEdge(int u, int v, T l, T r) {
    demand[u] -= l;
    demand[v] += l;
    mf.add_edge(u, v, r - l);
  }

  bool feasible() {
    T sum = 0;
    for (int i = 0; i < n; i++) {
      if (demand[i] > 0) {
        mf.add_edge(SS, i, demand[i]);
        sum += demand[i];
      } else if (demand[i] < 0) {
        mf.add_edge(i, TT, -demand[i]);
      }
    }
    mf.add_edge(T, S, numeric_limits<T>::max());
    ok = (mf.maxFlow(SS, TT) == sum);
    return ok;
  }

  T maxFlow(int s, int t) {
    if (!ok) return -1;
    S = s; T = t;
    mf.e[mf.g[T].back()].cap = 0;
    mf.e[mf.g[S].back()].cap = 0;
    T flow = mf.maxFlow(SS, TT);
    flow += mf.maxFlow(S, T);
    return flow;
  }

  T minFlow(int s, int t) {
    if (!ok) return -1;
    T inf = numeric_limits<T>::max();
    mf.add_edge(t, s, inf);
    T flow = mf.maxFlow(SS, TT);
    return mf.e.back().cap;
  }
};
