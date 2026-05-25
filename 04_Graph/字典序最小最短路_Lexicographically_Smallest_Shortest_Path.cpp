// 字典序最小最短路 (Lexicographically Smallest Shortest Path)
// Category: 图论 (Graph Theory)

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
