// ============================================================
// Category: 图论 (Graph Theory)
// Template: 字典序最小最短路 (Lexicographically Smallest Shortest Path)
// Description: 边权为 1 时，BFS 按层扩展，每层按颜色(权重)排序，优先走小颜色边。 测试题：CF1209F 2600 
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


vector<int> lexBFS(int n, const vector<vector<pair<int, int>>> &g,
                  int st, vector<int> &from) {
  const int INF = 1e9;
  vector<int> dis(n, INF), vis(n, 0);
  from.assign(n, -1);
  dis[st] = 0; vis[st] = 1;
  vector<vector<int>> q = {{st}};
  while (!q.empty()) {
    auto vs = move(q.front()); q.erase(q.begin());
    map<int, vector<pair<int, int>>> nxt; // color -> (from, to)
    for (int v : vs)
      for (auto [to, c] : g[v])
        nxt[c].emplace_back(v, to);
    for (auto &[color, edges] : nxt) {
      vector<int> ws;
      for (auto [v, w] : edges)
        if (!vis[w]) { vis[w] = 1; from[w] = v;
          dis[w] = dis[v] ^ color; ws.push_back(w); }
      if (!ws.empty()) q.push_back(ws);
    }
  }
  return dis;
}
