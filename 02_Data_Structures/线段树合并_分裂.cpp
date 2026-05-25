// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 线段树合并 / 分裂
// Description: 动态开点线段树的 merge O(两树公共节点数) 和 split O(log n)。用于树上问题(如差分统计)。 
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


int merge(int u, int v, int l, int r) {
  if (!u || !v) return u | v;
  if (l == r) {
    nodes[u].cnt += nodes[v].cnt;
    return u;
  }
  int mid = (l + r) >> 1;
  nodes[u].lc = merge(nodes[u].lc, nodes[v].lc, l, mid);
  nodes[u].rc = merge(nodes[u].rc, nodes[v].rc, mid + 1, r);
  push_up(u); return u;
}
// split: 将 u 中 [L,R] 的元素分裂到 v (新建节点)
void split(int &u, int &v, int l, int r, int L, int R) {
  if (!u) return;
  if (L <= l && r <= R) {
    v = u;
    u = 0;
    return;
  }
  v = new_node(); int mid = (l + r) >> 1;
  if (L <= mid) split(nodes[u].lc, nodes[v].lc, l, mid, L, R);
  if (R > mid) split(nodes[u].rc, nodes[v].rc, mid + 1, r, L, R);
  push_up(u); push_up(v);
}
