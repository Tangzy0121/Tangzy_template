// ============================================================
// Category: 图论 (Graph Theory)
// Template: 树哈希 (Tree Hash)
// Description: 树哈希 (Tree Hash)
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


using u64 = unsigned long long;

struct TreeHash {
  int n;
  vector<vector<int>> g;

  TreeHash(int n) : n(n), g(n) {}

  void addEdge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  }

  static u64 splitmix64(u64 x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
  }

  u64 dfs(int u, int p) {
    u64 h = 1;
    for (int v : g[u]) if (v != p) h += splitmix64(dfs(v, u));
    return h;
  }

  u64 hashRooted(int root) { return dfs(root, -1); }

  vector<int> centroid() {
    vector<int> sz(n), res;
    function<void(int, int)> dfsSz = [&](int u, int p) {
      sz[u] = 1; int mx = 0;
      for (int v : g[u]) if (v != p) {
        dfsSz(v, u); sz[u] += sz[v]; mx = max(mx, sz[v]);
      }
      mx = max(mx, n - sz[u]);
      if (mx <= n / 2) res.push_back(u);
    };
    dfsSz(0, -1);
    return res;
  }

  u64 hashUnrooted() {
    auto c = centroid();
    u64 h = hashRooted(c[0]);
    if (c.size() > 1) h = min(h, hashRooted(c[1]));
    return h;
  }
};
