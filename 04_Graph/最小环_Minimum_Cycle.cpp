// 最小环 (Minimum Cycle)
// Category: 图论 (Graph Theory)

int shortestCycleBFS(int n, const vector<vector<int>> &g) {
  const int INF = 1e9; int ans = INF;
  for (int st = 0; st < n; st++) {
    vector<int> dis(n, -1), fa(n, -1);
    dis[st] = 0; queue<int> q; q.push(st);
    while (!q.empty()) {
      int v = q.front(); q.pop();
      for (int w : g[v]) {
        if (dis[w] == -1) { dis[w] = dis[v] + 1; fa[w] = v; q.push(w); }
        else if (w != fa[v]) ans = min(ans, dis[v] + dis[w] + 1);
      }
    }
  }
  return ans;
}
