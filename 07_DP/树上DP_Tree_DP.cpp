// 树上动态规划 (Tree DP)
// Category: 07_DP

// 树上背包: 树形依赖背包 O(n*m)
// dp[u][j] = 以 u 为根的子树, 选 j 个节点的最大价值
void tree_knap(int n, int m) {
  // dfs(u): 初始 dp[u][1] = val[u]
  // 合并子树 v: for j = sz[u]..0, for k = 0..sz[v], dp[u][j+k] = max(dp[u][j+k], dp[u][j] + dp[v][k])
  // 利用子树大小限制优化 O(n*m)
}

// 换根 DP (Rerooting DP)
// down[u]: u 子树内的贡献, up[u]: u 子树外的贡献
// dp[u] = f(down[u], up[u])
void reroot(int n) {
  // 1. dfs1: 自底向上计算 down[u]
  // 2. dfs2: 自顶向下计算 up[v] = f(up[u], down[u] 排除 v 的贡献)
  // 常用技巧: 维护前缀/后缀最大值来排除某个子树
}

// 树的直径 (DP方法)
// dp[u] = 从 u 出发的最长链, diam = max(dp[u] + dp[v] + w(u,v))
// 参考 04_Graph/树的直径_Tree_Diameter.cpp
