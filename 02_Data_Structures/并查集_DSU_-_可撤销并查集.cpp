// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 并查集 (DSU) - 可撤销并查集
// Description: 并查集 (DSU) - 可撤销并查集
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


struct DSU {
  vector<int> f, siz;
  stack<pair<int, int>> stk;

  DSU() {}
  DSU(int n) { init(n); }

  void init(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
  }

  int find(int x) {
    if (x == f[x]) {
      return x;
    }
    return find(f[x]);
  }

  bool same(int x, int y) { return find(x) == find(y); }

  bool merge(int x, int y) {
    int from = find(x);
    int to = find(y);
    if (from == to) {
      stk.emplace(x, -1);
      return false;
    }
    if (siz[from] > siz[to]) {
      swap(from, to);
    }
    siz[to] += siz[from];
    f[from] = to;
    stk.emplace(from, to);
    return true;
  }

  bool undo() {
    if (stk.empty()) {
      return false;
    }
    auto [u, v] = stk.top();
    stk.pop();
    if (v == -1) {
      return false;
    }
    f[u] = u;
    siz[v] -= siz[u];
    return true;
  }

  size_t save() { return stk.size(); }
  void rollback(size_t save) {
    while (stk.size() > save) {
      undo();
    }
  }

  int size(int x) { return siz[find(x)]; }

  vector<vector<int>> groups(int begin = 0, int end = -1) {
    if (end == -1) {
      end = f.size() - 1;
    }
    vector<vector<int>> res(f.size());
    for (int i = begin; i <= end; i++) {
      res[find(i)].push_back(i);
    }
    erase_if(res, [](const vector<int> &v) {
      return v.empty();
    });
    return res;
  }
};
