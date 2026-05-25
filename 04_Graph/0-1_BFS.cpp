// ============================================================
// Category: 图论 (Graph Theory)
// Template: 0-1 BFS
// Description: 边权只有 0/1 的最短路, 双端队列 O(V+E)。push\_back 权 1, push\_front 权 0。 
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
vector<T> zero_one_bfs(const vector<vector<pair<int, T>>> &g, int s) {
  int n = g.size() - 1; vector<T> dist(n + 1, -1);
  deque<int> q; dist[s] = 0; q.push_front(s);
  while (!q.empty()) { int u = q.front(); q.pop_front();
    for (auto [v, w] : g[u]) {
      if (dist[v] == -1 || dist[v] > dist[u] + w) {
        dist[v] = dist[u] + w;
        if (w == 0) q.push_front(v); else q.push_back(v);
      }
    }
  }
  return dist;
}
