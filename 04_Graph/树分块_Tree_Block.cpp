// 树分块 (Tree Block Decomposition)
// 将树分成若干大小为 B 的块, 每个块有一个"关键点"
// 应用: 树上莫队, 路径查询的根号算法
// 方法1: 贪心 DFS, 当子树大小 ≥ B 时切成一块
// 方法2: 按 in 序分块 (适用于树上莫队)
// Category: 04_Graph

const int B = 400;

// 方法1: 贪心分块 (每个块是一棵子树或子树的一部分)
// 适用于: 树分块维护 / top-tree 替代
void tree_block_dfs(int u, int fa, vector<int> &block_id,
                    vector<int> &stk, int &tot,
                    const vector<vector<int>> &g) {
  int stk_sz = stk.size();
  for (int v : g[u]) if (v != fa) {
    tree_block_dfs(v, u, block_id, stk, tot, g);
    if ((int)stk.size() - stk_sz >= B) {
      tot++;
      while ((int)stk.size() > stk_sz)
        block_id[stk.back()] = tot, stk.pop_back();
    }
  }
  stk.push_back(u);
}

// 方法2: 树上莫队用 — 按 in 序分块
// 莫队关键: 欧拉序 (in/out) → 路径查询转化为区间查询
// query_path(u,v): 若 in[u] > in[v] 交换
// 若 lca == u: 区间 [in[u], in[v]]
// 否则: 区间 [out[u], in[v]] + 额外处理 lca
