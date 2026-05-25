// 0-1 BFS
// Category: 图论 (Graph Theory)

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
