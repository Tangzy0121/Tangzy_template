// 线段树合并 / 分裂
// 区间约定: [l, r) 左闭右开
// Category: 数据结构 (Data Structures)

int merge(int u, int v, int l, int r) {
  if (!u || !v) return u | v;
  if (r - l == 1) {
    nodes[u].cnt += nodes[v].cnt;
    return u;
  }
  int mid = (l + r) >> 1;
  nodes[u].lc = merge(nodes[u].lc, nodes[v].lc, l, mid);
  nodes[u].rc = merge(nodes[u].rc, nodes[v].rc, mid, r);
  push_up(u); return u;
}
// split: 将 u 中 [L, R) 的元素分裂到 v (新建节点)
void split(int &u, int &v, int l, int r, int L, int R) {
  if (!u) return;
  if (L <= l && r <= R) {
    v = u;
    u = 0;
    return;
  }
  v = new_node(); int mid = (l + r) >> 1;
  if (L < mid) split(nodes[u].lc, nodes[v].lc, l, mid, L, R);
  if (R > mid) split(nodes[u].rc, nodes[v].rc, mid, r, L, R);
  push_up(u); push_up(v);
}
