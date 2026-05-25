// 全局最小割 (Stoer-Wagner)
// Category: 图论 (Graph Theory)

template<typename T>
struct StoerWagner {
  int n;
  vector<vector<T>> g;

  StoerWagner(int n) : n(n), g(n, vector<T>(n, 0)) {}

  void addEdge(int u, int v, T w) {
    g[u][v] += w;
    g[v][u] += w;
  }

  T minCut() {
    vector<int> used(n, 0);
    vector<T> w(n);
    T ans = numeric_limits<T>::max();

    for (int phase = n; phase > 1; phase--) {
      fill(w.begin(), w.end(), 0);
      int prev = -1, last = -1;
      for (int i = 0; i < phase; i++) {
        int sel = -1;
        for (int j = 0; j < n; j++) {
          if (!used[j] && (sel == -1 || w[j] > w[sel])) sel = j;
        }
        prev = last; last = sel;
        if (i == phase - 1) {
          ans = min(ans, w[last]);
          used[last] = 1;
          for (int j = 0; j < n; j++) {
            g[prev][j] += g[last][j];
            g[j][prev] = g[prev][j];
          }
        } else {
          used[sel] = 1;
          for (int j = 0; j < n; j++) w[j] += g[sel][j];
        }
      }
    }
    return ans;
  }
};
