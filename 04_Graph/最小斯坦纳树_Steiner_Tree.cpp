// 最小斯坦纳树 (Steiner Tree)
// Category: 图论 (Graph Theory)

template<typename T>
struct SteinerTree {
  int n;
  vector<vector<pair<int, T>>> g;

  SteinerTree(int n) : n(n), g(n) {}

  void addEdge(int u, int v, T w) {
    g[u].emplace_back(v, w);
    g[v].emplace_back(u, w);
  }

  T solve(const vector<int>& terminals) {
    int k = terminals.size(), full = 1 << k;
    T inf = numeric_limits<T>::max() / 2;
    vector dp(full, vector<T>(n, inf));

    for (int i = 0; i < k; i++) {
      dp[1 << i][terminals[i]] = 0;
    }

    for (int mask = 1; mask < full; mask++) {
      for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
        if (sub < (mask ^ sub)) break;
        for (int v = 0; v < n; v++) {
          dp[mask][v] = min(dp[mask][v], dp[sub][v] + dp[mask ^ sub][v]);
        }
      }
      using State = pair<T, int>;
      priority_queue<State, vector<State>, greater<State>> pq;
      for (int v = 0; v < n; v++) {
        if (dp[mask][v] < inf) pq.emplace(dp[mask][v], v);
      }
      while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d != dp[mask][v]) continue;
        for (auto [to, w] : g[v]) {
          if (dp[mask][to] > d + w) {
            dp[mask][to] = d + w;
            pq.emplace(dp[mask][to], to);
          }
        }
      }
    }

    T ans = inf;
    for (int v = 0; v < n; v++) ans = min(ans, dp[full - 1][v]);
    return ans;
  }
};
