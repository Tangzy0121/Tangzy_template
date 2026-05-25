// 长链剖分 (Long Chain Decomposition) + O(1) K-th Ancestor
// 与重链剖分类似, 但按最长链 (深度) 而非子树大小剖分
// 应用: O(1) 求 k 级祖先, O(n) 贪心优化以深度为下标的 DP
// Category: 04_Graph

struct LongChain {
  int n, logn;
  vector<vector<int>> g, up;
  vector<int> dep, len, son, top, dfn, id; // id: dfn->node
  vector<vector<int>> chain; // 每条长链存 上段(向上跳) + 下段

  LongChain(int n_, const vector<vector<int>> &g_, int root = 1)
    : n(n_), logn(__lg(n) + 1), g(g_), up(logn + 1, vector<int>(n + 1)),
      dep(n + 1), len(n + 1), son(n + 1), top(n + 1), dfn(n + 1), id(n + 1) {
    dfs1(root, 0); dfs2(root, root);
    build_chains();
  }
  void dfs1(int u, int fa) {
    up[0][u] = fa;
    for (int k = 1; k <= logn; k++) up[k][u] = up[k - 1][up[k - 1][u]];
    for (int v : g[u]) if (v != fa) {
      dep[v] = dep[u] + 1; dfs1(v, u);
      if (len[v] > len[son[u]]) son[u] = v;
    }
    len[u] = len[son[u]] + 1;
  }
  int timer = 0;
  void dfs2(int u, int tp) {
    top[u] = tp; dfn[u] = ++timer; id[timer] = u;
    if (son[u]) dfs2(son[u], tp);
    for (int v : g[u]) if (v != up[0][u] && v != son[u]) dfs2(v, v);
  }
  void build_chains() {
    chain.resize(n + 1);
    for (int u = 1; u <= n; u++) if (top[u] == u) {
      int v = u;
      for (int i = 0; i < len[u] && v; i++, v = up[0][v])
        chain[u].push_back(v); // 向上走 (ancestors)
    }
  }
  // O(1) 求 u 的第 k 级祖先 (0: 自身, 1: 父亲, ...)
  int kth_ancestor(int u, int k) {
    if (k == 0) return u;
    if (dep[u] < k) return 0;
    int lg = __lg(k);
    u = up[lg][u]; // 跳 2^lg
    k -= 1 << lg;
    // u 所在长链的链顶离 u 的深度 ≥ k
    return chain[top[u]][dfn[top[u]] - dfn[u] + k];
  }
  // 长链剖分优化 DP: 用指针复用长儿子的 DP 数组
  // dp[u][i] = u 子树中与 u 距离为 i 的节点数
  // 长儿子直接复用 dp[son[u]] = dp[u] + 1
};
