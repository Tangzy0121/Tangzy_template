// Graph 类封装 (Dijkstra + SPFA + Johnson)
// Category: 图论 (Graph Theory)

template<typename T>
class graph {
  int n; vector<vector<pair<int, T>>> g;
  public:
  graph(int n) : n(n), g(n + 1) {}
  void add_edge(int u, int v, T w) { g[u].emplace_back(v, w); }
  vector<pair<int, T>>& operator[](int u) { return g[u]; }

  vector<T> dijkstra(const vector<int>& starts) {
    using state = pair<T, int>;
    priority_queue<state, vector<state>, greater<state>> pq;
    vector<T> dist(n + 1, numeric_limits<T>::max());
    auto update = [&](int u, T val) {
      if (dist[u] <= val) return;
      dist[u] = val; pq.emplace(dist[u], u);
    };
    for (int s : starts) update(s, 0);
    while (!pq.empty()) {
      auto [d, u] = pq.top(); pq.pop();
      if (dist[u] != d) continue;
      for (auto [v, w] : g[u]) update(v, dist[u] + w);
    }
    return dist;
  }

  pair<bool, vector<T>> SPFA(const vector<int> &start) {
    vector<T> dist(n + 1, numeric_limits<T>::max());
    vector<int> in_queue(n + 1), cnt(n + 1);
    queue<int> q;
    auto update = [&](int u, T val) {
      dist[u] = val;
      if (in_queue[u]) return;
      in_queue[u] = 1; q.push(u);
    };
    if (start.empty()) {
      for (int i = 0; i <= n; i++) update(i, 0);
    }
    else {
      for (auto s : start) update(s, 0);
    }
    while (!q.empty()) {
      int u = q.front(); q.pop();
      in_queue[u] = 0;
      for (auto [v, w] : g[u]) {
        if (dist[v] > dist[u] + w) {
          cnt[v] = cnt[u] + 1;
          if (cnt[v] >= n) return {true, dist};
          update(v, dist[u] + w);
        }
      }
    }
    return {false, dist};
  }

  pair<bool, vector<T>> johnson() {
    auto [cycle, h] = SPFA({});
    if (cycle) return {cycle, h};
    for (int u = 0; u <= n; u++) {
      for (auto &[v, w] : g[u]) w += h[u] - h[v];
    }
    return {cycle, h};
  }
};
