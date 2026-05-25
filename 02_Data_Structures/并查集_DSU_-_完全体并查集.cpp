// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 并查集 (DSU) - 完全体并查集
// Description: 并查集 (DSU) - 完全体并查集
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


template<bool WithSize = true, bool WithPathComp = true,
bool WithWeight = false, bool WithRollback = false,
typename T = int, auto Add = plus<T>{}, auto Sub = minus<T>{}>
struct DSU {
  static_assert(WithSize || WithPathComp, "one of WithSize and WithPathComp must be true");
  static_assert(!(WithRollback && WithPathComp), "Rollback and PathComp cannot coexist");

  vector<int> f;
  conditional_t<WithRollback, stack<pair<int, int>>, nullptr_t> stk;
  conditional_t<WithWeight, vector<T>, nullptr_t> wt;
  conditional_t<WithSize, vector<int>, nullptr_t> siz;

  DSU(int n) : f(n + 1) {
    iota(f.begin(), f.end(), 0);
    if constexpr (WithWeight) wt = vector<T>(n + 1);
    if constexpr (WithSize) siz = vector<int>(n + 1, 1);
  }
  int find(int u) {
    if constexpr (WithPathComp) {
      if (f[u] == u) return u;
      int anc = find(f[u]);
      if constexpr (WithWeight) wt[u] = Add(wt[u], wt[f[u]]);
      return f[u] = anc;
    }
    for (; f[u] != u; u = f[u]);
    return u;
  }
  pair<int, int> merge(int u, int v, T w = T()) {
    int from = find(u), to = find(v);
    if (from == to) {
      if constexpr (WithWeight) {
        if (Sub(operator[](v), operator[](u)) == w) return {u, -1};
      }
      return {u, -2};
    }
    int exp = to;
    if constexpr (WithSize) {
      if (siz[from] > siz[to]) swap(from, to);
      siz[to] += siz[from];
    }
    if constexpr (WithWeight) {
      if (exp == to) wt[from] = Add(Sub(operator[](v), operator[](u)), w);
      else wt[from] = Sub(Sub(operator[](u), operator[](v)), w);
    }
    f[from] = to;
    if constexpr (WithRollback) stk.emplace(from, to);
    return {from, to};
  }
  bool same(int u, int v) { return find(u) == find(v); }
  template<bool E = WithSize, typename = enable_if_t<E>>
  int size(int u) { return siz[find(u)]; }
  template<bool E = WithWeight, typename = enable_if_t<E>>
  T operator[](int u) {
    if constexpr (WithPathComp) return wt[u];
    T res = T();
    for (; u != f[u]; u = f[u]) res = Add(res, wt[u]);
    return res;
  }
  template<bool E = WithRollback, typename = enable_if_t<E>>
  pair<int, int> undo() {
    if (stk.empty()) return {-1, -1};
    auto [u, v] = stk.top(); stk.pop();
    if (v == -1) return {u, -1};
    f[u] = u; siz[v] -= siz[u];
    if constexpr (WithWeight) wt[u] = T();
    return {u, v};
  }
  template<bool E = WithRollback, typename = enable_if_t<E>>
  size_t save() { return stk.size(); }
  template<bool E = WithRollback, typename = enable_if_t<E>>
  void rollback(size_t saved) {
    while (stk.size() > saved) undo();
  }
  vector<vector<int>> groups(int begin = 0, int end = -1) {
    if (end == -1) end = f.size() - 1;
    vector<vector<int>> res(f.size());
    for (int i = begin; i <= end; i++) res[find(i)].push_back(i);
    res.erase(remove_if(res.begin(), res.end(),
    [](const vector<int>& v) { return v.empty(); }), res.end());
    return res;
  }
};
