// 动态 DP (Dynamic DP)
// 带修改的树上 DP, 使用 HLD + 线段树 (矩阵乘法) 维护
// 经典问题: 树上最大独立集, 支持点权修改
// 依赖: 树链剖分_HLD + 线段树 + 矩阵_Matrix
// Category: 07_DP

// 框架:
// 1. 将 DP 转移写成矩阵形式 (max-plus semiring)
//    dp[u][0] = sum_{v} max(dp[v][0], dp[v][1])
//    dp[u][1] = val[u] + sum_{v} dp[v][0]
// 2. 区分轻/重儿子: 轻儿子贡献归入初始矩阵, 重儿子在线段树上倍增
// 3. 线段树叶节点 = 该点的转移矩阵, 修改时更新叶节点 + 向上跳重链

// 转移矩阵 (max-plus):
// [ dp[u][0] ]   [ g[u][0]  g[u][0] ] [ dp[son][0] ]
// [ dp[u][1] ] = [ g[u][1]   -inf  ] [ dp[son][1] ]
// 其中 g[u][0] = sum_{v≠son} max(dp[v][0], dp[v][1])
//      g[u][1] = val[u] + sum_{v≠son} dp[v][0]

// TODO: 需要结合 HLD 和线段树实现完整框架
// 参考: Hourai/templates/01-dp/dp-ddp1.cpp
