// ============================================================
// Category: 图论 (Graph Theory)
// Template: 一般图最大匹配 / 带花树 (Blossom)
// Description: 一般图最大匹配 / 带花树 (Blossom)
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


struct Blossom {
  int n;
  vector<vector<int>> g;
  vector<int> match;

  Blossom(int n) : n(n), g(n), match(n, -1) {}

  void addEdge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  }

  int lca(vector<int>& base, vector<int>& p, int a, int b) {
    vector<bool> used(n, false);
    while (true) {
      a = base[a];
      used[a] = true;
      if (match[a] == -1) break;
      a = p[match[a]];
    }
    while (true) {
      b = base[b];
      if (used[b]) return b;
      b = p[match[b]];
    }
  }

  void mark(vector<int>& base, vector<bool>& blossom, vector<int>& p,
      int v, int b, int children) {
    for (; base[v] != b; v = p[match[v]]) {
      blossom[base[v]] = blossom[base[match[v]]] = true;
      p[v] = children;
      children = match[v];
    }
  }

  int findPath(int root) {
    vector<bool> used(n, false);
    vector<int> p(n, -1), base(n);
    iota(base.begin(), base.end(), 0);
    used[root] = true;
    queue<int> q; q.push(root);

    while (!q.empty()) {
      int v = q.front(); q.pop();
      for (int to : g[v]) {
        if (base[v] == base[to] || match[v] == to) continue;
        if (to == root || (match[to] != -1 && p[match[to]] != -1)) {
          int curbase = lca(base, p, v, to);
          vector<bool> blossom(n, false);
          mark(base, blossom, p, v, curbase, to);
          mark(base, blossom, p, to, curbase, v);
          for (int i = 0; i < n; i++) {
            if (blossom[base[i]]) {
              base[i] = curbase;
              if (!used[i]) { used[i] = true; q.push(i); }
            }
          }
        } else if (p[to] == -1) {
          p[to] = v;
          if (match[to] == -1) {
            int cur = to;
            while (cur != -1) {
              int prev = p[cur], next = match[prev];
              match[cur] = prev; match[prev] = cur;
              cur = next;
            }
            return 1;
          } else {
            used[match[to]] = true;
            q.push(match[to]);
          }
        }
      }
    }
    return 0;
  }

  int maxMatching() {
    int ans = 0;
    for (int i = 0; i < n; i++) {
      if (match[i] == -1) ans += findPath(i);
    }
    return ans;
  }
};
