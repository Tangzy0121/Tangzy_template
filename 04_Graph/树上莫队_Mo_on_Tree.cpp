// 树上莫队 (Mo's Algorithm on Tree)
// 将树上路径查询转化为欧拉序上的区间查询
// 例题: SPOJ COT2 树上路径不同颜色数
// Category: 04_Graph

// 欧拉序: DFS 时 in[u] 记录进入, out[u] 记录离开
// 路径 u→v (in[u] < in[v]):
//   若 lca == u: 区间 [in[u], in[v]]   (每个点出现1次=在路径上)
//   否则: 区间 [out[u], in[v]] + 额外处理 lca
//          区间内出现0次的点不在路径, 出现2次的点也不在路径
//          出现1次的点在路径上
// 在 add/remove 中 toggle 点的状态 (用 used[u] = !used[u])

struct MoOnTree {
  int n, block;
  vector<int> col, in, out, ord, dep, used;
  vector<vector<int>> g;

  MoOnTree(int n_, const vector<int> &c, const vector<vector<int>> &g_)
    : n(n_), col(c), g(g_), in(n + 1), out(n + 1), dep(n + 1), used(n + 1) {
    int timer = 0;
    auto dfs = [&](auto &self, int u, int fa) -> void {
      in[u] = ++timer; ord.push_back(u);
      for (int v : g[u]) if (v != fa) { dep[v] = dep[u] + 1; self(self, v, u); }
      out[u] = ++timer; ord.push_back(u);
    };
    dfs(dfs, 1, 0); block = sqrt(timer) + 1; // timer ≈ 2*n
  }

  // 查询路径 u-v 的统计, k 为询问编号, lca 预先算好
  // 将 path 转化为 Euler 序上的区间
  pair<int, int> to_range(int u, int v, int lca) {
    if (in[u] > in[v]) swap(u, v);
    if (lca == u) return {in[u], in[v]};
    return {out[u], in[v]}; // 额外标记: lca 需要单独处理
  }

  // toggle 顶点 u: 如果 used[u] 从 0→1 则 add(col[u]), 否则 remove
  void toggle(int u, vector<int> &cnt, int &cur) {
    if (used[u]) { if (--cnt[col[u]] == 0) cur--; }
    else { if (cnt[col[u]]++ == 0) cur++; }
    used[u] = !used[u];
  }
};
// 实际莫队: 在欧拉序 ord 上用普通莫队, add/remove = toggle(ord[pos])
