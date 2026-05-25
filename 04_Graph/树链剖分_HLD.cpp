// 树链剖分 (HLD)
// Category: 图论 (Graph Theory)

struct HLD {
  int n; vector<vector<int>> g;
  vector<int> sz, dep, fa, son, top, in, out; int timer = 0;
  HLD(const vector<vector<int>> &g_, int root = 1) : n(g_.size() - 1), g(g_) {
    sz.assign(n + 1, 1); dep.resize(n + 1); fa.resize(n + 1);
    son.assign(n + 1, 0); top.resize(n + 1); in.resize(n + 1); out.resize(n + 1);
    dfs1(root, 0); dfs2(root, root);
  }
  void dfs1(int u, int p) {
    fa[u] = p; dep[u] = dep[p] + 1;
    for (int v : g[u]) if (v != p) {
      dfs1(v, u); sz[u] += sz[v];
      if (sz[v] > sz[son[u]]) son[u] = v;
    }
  }
  void dfs2(int u, int tp) {
    in[u] = ++timer; top[u] = tp;
    if (son[u]) dfs2(son[u], tp);
    for (int v : g[u]) if (v != fa[u] && v != son[u]) dfs2(v, v);
    out[u] = timer;
  }
  int lca(int u, int v) {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      u = fa[top[u]];
    }
    return dep[u] < dep[v] ? u : v;
  }
  template<typename F>
  void path(int u, int v, F &&f) {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      f(in[top[u]], in[u]); u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    f(in[u], in[v]);
  }
};
