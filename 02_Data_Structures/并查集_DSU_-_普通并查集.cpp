// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 并查集 (DSU) - 普通并查集
// Description: 并查集 (DSU) - 普通并查集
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

  DSU() {}
  DSU(int n) { init(n); }

  void init(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
  }

  int find(int x) {
    while (x != f[x]) {
      x = f[x] = f[f[x]];
    }
    return x;
  }

  bool same(int x, int y) { return find(x) == find(y); }

  bool merge(int x, int y) {
    int from = find(x);
    int to = find(y);
    if (from == to) {
      return false;
    }
    siz[to] += siz[from];
    f[from] = to;
    return true;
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
    res.erase(remove_if(res.begin(), res.end(),
    [](const vector<int>& v) { return v.empty(); }),
    res.end());
    return res;
  }
};
