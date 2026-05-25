// ============================================================
// Category: 图论 (Graph Theory)
// Template: DSU on Tree (树上启发式合并)
// Description: 维护每个子树的统计信息, 保留重儿子的贡献, 轻儿子暴力合并。O(n log n)。 
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


// 框架: dfs1 求重儿子 → dfs2 保留重儿子 + 轻儿子 add/remove
void dfs1(int u, int fa) { sz[u] = 1;
  for (int v : g[u]) if (v != fa) { dfs1(v, u); sz[u] += sz[v];
  if (sz[v] > sz[son[u]]) son[u] = v; }
}
void add(int u, int fa, int skip) {
  // 加入 u 的贡献到全局统计
  for (int v : g[u]) if (v != fa && v != skip) add(v, u, skip);
}
void dfs2(int u, int fa, bool keep) {
  for (int v : g[u]) if (v != fa && v != son[u]) dfs2(v, u, false);
  if (son[u]) dfs2(son[u], u, true);
  add(u, fa, son[u]); // 把轻儿子和自己加进去
  ans[u] = current_query(); // 回答关于 u 子树的询问
  if (!keep) remove(u, fa); // 清空贡献
}
