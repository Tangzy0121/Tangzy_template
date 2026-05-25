// 次小生成树 (严格/非严格)
// 先求 MST, 再枚举非树边 (u,v,w), 替换路径上最大(严格则<w)边
// 复杂度 O(m log n) (Kruskal + LCA 倍增)
// 依赖: LCA, DSU
// Category: 04_Graph

using i64 = long long;

// 结合 LCA 倍增维护路径最大值和严格次大值
struct SecondMST {
  int n, logn;
  vector<vector<pair<int, i64>>> g; // MST
  vector<vector<int>> up;
  vector<vector<i64>> mx1, mx2; // 路径最大值, 严格次大值
  vector<int> dep;

  SecondMST(int n_) : n(n_), logn(__lg(n) + 1),
    g(n + 1), up(logn + 1, vector<int>(n + 1)),
    mx1(logn + 1, vector<i64>(n + 1)),
    mx2(logn + 1, vector<i64>(n + 1)),
    dep(n + 1) {}

  void add_edge(int u, int v, i64 w) { g[u].push_back({v, w}); g[v].push_back({u, w}); }

  void dfs(int u, int fa) {
    for (auto [v, w] : g[u]) if (v != fa) {
      dep[v] = dep[u] + 1;
      up[0][v] = u; mx1[0][v] = w; mx2[0][v] = -1;
      dfs(v, u);
    }
  }
  void update(i64 &a, i64 &b, i64 c) {
    if (c > a) b = a, a = c;
    else if (c < a && c > b) b = c;
  }
  void merge(i64 &ma1, i64 &ma2, i64 mb1, i64 mb2) {
    update(ma1, ma2, mb1); update(ma1, ma2, mb2);
  }
  void build() {
    dfs(1, 0);
    for (int k = 1; k <= logn; k++) for (int u = 1; u <= n; u++) {
      up[k][u] = up[k - 1][up[k - 1][u]];
      mx1[k][u] = mx1[k - 1][u]; mx2[k][u] = mx2[k - 1][u];
      if (up[k - 1][u]) merge(mx1[k][u], mx2[k][u],
        mx1[k - 1][up[k - 1][u]], mx2[k - 1][up[k - 1][u]]);
    }
  }
  // 返回 u->v 路径上的严格小于 w 的最大边权 (用于替换)
  i64 query_max_less(int u, int v, i64 w) {
    if (dep[u] < dep[v]) swap(u, v);
    i64 res = -1;
    for (int k = logn; k >= 0; k--)
      if (dep[u] - (1 << k) >= dep[v]) {
        if (mx1[k][u] < w) res = max(res, mx1[k][u]);
        if (mx2[k][u] < w) res = max(res, mx2[k][u]);
        u = up[k][u];
      }
    if (u == v) return res;
    for (int k = logn; k >= 0; k--)
      if (up[k][u] != up[k][v]) {
        if (mx1[k][u] < w) res = max(res, mx1[k][u]);
        if (mx2[k][u] < w) res = max(res, mx2[k][u]);
        if (mx1[k][v] < w) res = max(res, mx1[k][v]);
        if (mx2[k][v] < w) res = max(res, mx2[k][v]);
        u = up[k][u]; v = up[k][v];
      }
    if (mx1[0][u] < w) res = max(res, mx1[0][u]);
    if (mx1[0][v] < w) res = max(res, mx1[0][v]);
    return res;
  }
};
