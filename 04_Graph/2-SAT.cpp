// 2-SAT
// Category: 图论 (Graph Theory)

struct TwoSat {
  int n; vector<vector<int>> g;
  TwoSat(int n_) : n(n_), g(2 * n_ + 2) {}
  // add clause: (x_a == val_a) || (x_b == val_b)
  void add_clause(int a, bool val_a, int b, bool val_b) {
    int u = a + (val_a ? n : 0), nu = a + (val_a ? 0 : n);
    int v = b + (val_b ? n : 0), nv = b + (val_b ? 0 : n);
    g[nu].push_back(v); // not a -> b
    g[nv].push_back(u); // not b -> a
  }
  bool solve() {
    SCC scc(g);
    auto [cnt, belong] = scc.work();
    for (int i = 1; i <= n; i++) {
      if (belong[i] == belong[i + n]) return false;
    }
    return true;
  }
  vector<bool> answer() {
    SCC scc(g);
    auto [cnt, belong] = scc.work();
    vector<bool> ans(n + 1);
    for (int i = 1; i <= n; i++) ans[i] = (belong[i] < belong[i + n]);
    return ans;
  }
};
