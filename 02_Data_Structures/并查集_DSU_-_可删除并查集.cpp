// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 并查集 (DSU) - 可删除并查集
// Description: 并查集 (DSU) - 可删除并查集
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
  vector<int> idx;

  DSU() {}
  DSU(int n) { init(n); }

  void init(int n) {
    f.resize(n);
    iota(f.begin(), f.end(), 0);
    siz.assign(n, 1);
    idx.resize(n);
    iota(idx.begin(), idx.end(), 0);
  }

  int remove(int x) {
    int from = find(x);
    idx[x] = f.size();
    f.push_back(f.size());
    siz.push_back(1);
    return from;
  }

  int find_by_idx(int x) {
    if (f[x] == x) {
      return x;
    }
    return f[x] = find_by_idx(f[x]);
  }

  int find(int x) {
    return find_by_idx(idx[x]);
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
    erase_if(res, [](const vector<int> &v) {
      return v.empty();
    });
    return res;
  }
};
